# GrvEP-fusion — Dossier de passation

> Écrit pour une IA (ou un dev) qui reprend le projet sans historique de conversation. Ordre de lecture : `/CLAUDE.md` (chargé
> automatiquement : cibles, moteur, chaque mode et ses choix datés, méthode de test, classes de bugs) → **ce fichier** (règles de
> collaboration, état, pièges d'interface) → `codemap/README.md` (la carte du code) → `structure/TEMPLATES.md` avant d'ajouter un
> mode. L'historique (ère AMY, chronologie 2026-10/11) : `structure/CHANGELOG.md`. Les identifiants de code sont donnés par **nom
> de symbole** (les numéros de ligne de `main.cpp` bougent à chaque session : faire un `grep`).
> Réécrit le 2026-12-17 (proposition 14).

---

## 1. Le projet en dix lignes

- **GRV-mini** : groovebox / synthé portable sur **ESP32-S3**. Carte principale **HWV2** (depuis 2026-11-29) : 4×4 touches + F1-F4,
  écran couleur 128×160, 8 potards à butée (VOLUME, K1-K4, R1-R3) avec LED, 2 encodeurs à poussoir, PLAY + B1-B3, joystick, VU de
  6 LED, codec ES8388 (entrée et sortie audio), carte SD SDMMC 4 bits. La première carte (HWV1 : 4×8 touches, OLED 128×128,
  7 potards à encodeur) compile toujours (env `esp32-s3-devkitc-1`, CI) ; sa copie de travail est `~/projects/SynthBox_32`.
- **Un seul moteur** : le moteur à graphe vendorisé dans `engine/` (de `SevenistSynth_RitualMachine`, l'ami sevenist) et son rack
  (`ritual/`), plus les DSP de GrvEP (`src/audio_engine.cpp`, la façade ; Felucca pour FM1 ; METAL / MACHINE / SIREN / GRANU).
  AMY a été retiré le 2026-11-01. **Un seul point de rendu** : `audioEngineRenderBlock()`.
- **Le code** : `src/main.cpp` (~20 000 lignes : UI, boutons, menus, séquenceurs historiques) ; les modes récents dans
  `src/modes/*.inc` avec leur ligne dans `kModes[]` (`src/modes/mode_table.inc`) ; `codemap/` en donne la carte
  (`python3 tools/codemap.py` après un gros changement).
- **Quatre cibles** : ESP32 (PlatformIO), simulateur SDL2 Linux / Windows, APK Android, Web (Emscripten). Le simulateur sert aussi
  aux **tests headless** : `tests/run_sim_tests.sh` (HWV1) et `--hwv2`, ~150 scripts, lancés par la CI.
- **Sur la carte** : le pont de test `tools/hw_test.py` joue un script de test sur le vrai matériel par le port série, sortie coupée.
- Langue de travail avec le propriétaire : **français**. Code et `CLAUDE.md` en anglais.

## 2. Règles de collaboration

1. **Ne jamais commit/push sans demande explicite**, même après un gros chantier : rapporter, attendre. Messages de commit sans
   ligne `Co-Authored-By` ni attribution à Claude.
2. **« Fait » = compilé pour les cibles touchées (HWV2 et HWV1), tests du simulateur qui passent, et le changement lui-même
   vérifié** (un script de test nouveau ou mis à jour). Pour un changement limité à un mode : ses tests seulement, pas les deux
   suites complètes.
3. **Simulateur d'abord, carte ensuite** : tout scénario joué sur la carte passe d'abord tel quel dans le simulateur (niveaux,
   saturation). Les essais sur la carte passent par le pont, qui coupe la sortie. Dire clairement ce qui n'a été vérifié qu'au
   simulateur.
4. **Ne jamais écrire sur la carte SD ni dans les réglages du propriétaire** lors d'un test (le pont saute les verbes qui écrivent).
5. **Cause racine, pas rustine.** Le propriétaire signale des symptômes ; mesurer avant de corriger. Plus de trois rustines sur une
   même fonctionnalité : revoir la structure. Préférer le mécanisme général au cas particulier.
6. **Portée** : pas de fonctionnalité ni d'abstraction non demandée. Réponses finales courtes : ce qui a changé, ce qui reste.
7. **Code mort gardé** pendant le développement, listé dans `structure/CLEANUP.md` (sauf suppression « définitive » demandée).
8. Les changements dans le code vendorisé (`engine/`, `ritual/`) restent minimaux et marqués **GrvEP-fusion**.
9. Pas de travail sur la carte SD dans le hook de touches d'un mode (tâche `audioHdlr`) : une requête, traitée dans son tick.
10. Mémoire persistante de Claude Code (hors dépôt) : `~/.claude/projects/-home-a-projects-SynthBox/memory/`.

## 3. Où en est le projet

- **L'état** : `git log` et les sections datées de `CLAUDE.md` (chaque mode, chaque choix du propriétaire, avec sa date).
- **Le travail ouvert** : `propositions/README.md` (une fiche par chantier ; les fiches closes ont le préfixe `FAIT-`).
- **Le code mort à retirer au nettoyage final** : `structure/CLEANUP.md`.
- **La RAM** : `structure/RAM_BUDGET.md`, `tools/check_ram_budget.py` (CI) et la ligne de démarrage
  `[AUDIO] I2S running; internal free ...` sur la carte.
- **Un crash sur la carte** : son rapport au démarrage suivant (`[CRASH] ...` sur le port série, `/CRASH/CRASHnnn.txt`, une ligne
  dans DIAG ; `src/crash_log.inc`).

## 4. Pièges d'interface et classes de bugs

Les classes de bugs générales (moteur, RAM, potards relatifs, `constrain()`, tâche des touches...) sont dans `CLAUDE.md`
(« Recurring bug classes »). Les pièges ci-dessous datent de la première carte (HWV1) et restent valables dans `main.cpp`.

**UI / modes**
- `handleButton()` : `btn = 3 - rawBtn` ; **B1 (btn 0)** est traité au *relâchement* dans un
  premier `switch(currentMode)` (transport / FX pour les modes « template synthé »), **B2-B4
  (btn 1-3)** dans un second `switch` à l'appui ; `default: break;` → un mode absent d'un
  switch n'a simplement aucune action sur ce bouton. `btn>3` ne se produit jamais.
- **Colonne 0 = touche la plus à droite** (col7 la plus à gauche) ; **ligne 3 = ligne du haut**.
  Deux inversions (EUCLI lignes, CRUNCH colonnes) sont venues de là.
- **P1 et P3 (`pots[0]`, `pots[2]`) sont Volume/BPM pour tous les modes**, appliqués avant le
  switch par mode : ne jamais les relire pour un usage propre. Chaque mode a besoin d'une case
  dans `ctrlLabelsFor()`.
- `drawScreen()` teste `s_overlay` **avant** `menuOpen` : tout code qui ouvre le menu doit remettre
  `s_overlay = OVERLAY_NONE`.
- Menu : ajouter un mode = l'inscrire dans un onglet `kMenuCat*[]` (tailles automatiques,
  voir SOFTWARE.md « Menu »). Chaque mode a sa ligne dans `kModes[]`
  (`src/modes/mode_table.inc`, nom, drapeaux, hooks ; vérifiée à la compilation), qui a remplacé `kIsSeq[]` / `kVizMode[]`.
- Édition des paramètres FX au potard : **toujours relative** via `fxPotDeltaApply()` (rawDelta) — ne
  jamais remapper `pots[i].value` (intégrale démarrant à 0) directement sur un paramètre. Un nouveau
  mode qui édite les FX doit boucler `for p<4` sur ce helper puis appeler `applyFxEffect(fxSelected)`.
- Beaucoup d'anciens petits affichages FX par mode appellent encore `fxFiltTypName()` sans
  `fxDriveTypName()` (cosmétique : DRIVE y apparaît comme « DRIVE » + nombre brut).
- **`u8g2_DrawTriangle()`/le remplisseur de polygones d'u8g2 ignore `setClipWindow()`** —
  clippe contre les dimensions PHYSIQUES de l'écran (`u8g2_GetDisplayWidth/Height`),
  jamais contre la fenêtre posée par `setClipWindow()`, contrairement à `drawDisc`/
  `drawCircle`/`drawBox` qui eux la respectent. Tout remplissage à base de triangles doit
  être géométriquement autonome (ex. tous les sommets à une distance fixe d'un point —
  garantie de convexité) plutôt que de compter sur un clip qui n'opère pas sur ce type de
  primitive. Découvert sur la jauge circulaire du popup potards (SOFTWARE.md).
- **Couleur de contenu choisie sur une condition plus étroite que celle qui remplit
  réellement le fond → contenu invisible, pas juste petit.** Ex. : `setDrawColor(cur?0:1)`
  pour un point/texte alors que le fond de la case est rempli dès `cur||!isRest` (une
  condition plus large) — toute case qui satisfait la condition large mais pas l'étroite
  dessine un contenu de la même couleur que son propre fond. Trouvé sur le séquenceur
  303S2 ; probablement la vraie cause derrière plus d'un rapport « c'est illisible » qui
  semble à première vue être un problème de taille de police.

## 5. Comment vérifier

- `tests/run_sim_tests.sh` (HWV1) et `tests/run_sim_tests.sh --hwv2` ; un script seul :
  `simulator/build_hwv2/grvep_sim --test tests/sim_hwv2/X.txt`. Calibrer avec `show`, puis `expect`. `tests/sim/README.md`.
- Écran : `screen ppm FILE` (HWV2, en couleur), `oled f.pbm` ; images de référence `golden/`.
- Carte : `~/.platformio/penv/bin/python tools/hw_test.py SCRIPT --port /dev/ttyACM0` (sortie coupée ; `load`, `heap`, `prof`,
  `cpu`, `cmddrops`...). Lire les lignes `[AUDIO]` du port série quand le son se comporte mal.
- Tuer les simulateurs lancés : `pgrep -x grvep_sim | xargs -r kill`.

## 6. Carte de la documentation

| Fichier | Contenu |
|---------|---------|
| `/CLAUDE.md` | Entrée rapide : cibles, moteur, chaque mode et ses choix, méthode de test, classes de bugs, conventions |
| `structure/HANDOFF.md` | Ce fichier |
| `structure/CHANGELOG.md` | L'historique (ère AMY, chronologie 2026-10/11) |
| `codemap/` | La carte du code (générée par `tools/codemap.py`) |
| `structure/SOFTWARE.md` | Référence par sous-système (en partie de l'ère AMY) |
| `structure/TEMPLATES.md` | Conventions UI des modes, à lire avant d'en ajouter un |
| `structure/SIMULATOR.md`, `WEB_SIMULATOR.md` | Simulateur SDL2 et build WASM |
| `structure/HARDWARE.md`, `HWV2_PLAN.md` | Brochage et périphériques |
| `structure/CLEANUP.md`, `RAM_BUDGET.md`, `MIGRATION_PLAN.md` | Code mort, budget RAM, migration (faite) |
| `structure/archive/` | Notes brutes des débuts (`prompt.txt`, `prompt_claude.txt`) |
| `propositions/` | Les chantiers, ouverts et clos |
| `docs/GUIDE_UTILISATEUR.md`, `docs/tuto/` | Manuel et tutoriel utilisateur (français) |
