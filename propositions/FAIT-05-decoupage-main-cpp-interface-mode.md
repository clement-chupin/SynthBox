# 05 — Découper `main.cpp` en modes autonomes (interface `Mode`)

**Statut** : faite (close le 2026-12-16 : la structure actuelle est retenue) · **Priorité** : moyenne · **Effort** : L (incrémental)

## Clôture (2026-12-16)

Le propriétaire, le 2026-12-16 : « organise ton code comme tu le sens, je pense que ta structure est bonne actuellement ». La migration de
tous les modes n'est plus un objectif. La règle qui reste : **un mode nouveau ou réécrit a son propre fichier `src/modes/*.inc` et ses
hooks dans `kModes[]`** ; un ancien mode n'est déplacé que si on le retravaille.

- **Ce qui est en place** :
  - la table `kModes[]` (`src/modes/mode_table.inc`), avec ses `static_assert` d'ordre et de nombre ;
  - 19 modes sur 47 avec leurs hooks, dans leurs propres fichiers : BATT, DIAG, LANIM, SIREN, PARAM (+ ses pages EQ, `param_eq.inc`), INPUT, MICRO, LOOP, DUO, MOD, NOISE, SLICER, LOAD, GRANU, BEAT, DRUMS, POLY, HP, et le séquenceur de RACK (`rack_seq.inc`) ;
  - des fichiers partagés : `browser.inc` (le navigateur de fichiers), `inrec.inc` (l'enregistrement de l'entrée), `drum_voices.inc`, `project.inc`, `scale_menu.inc`, `beat_menu.inc`, `auto_rec.inc`.
- **Choix gardé** : des `.inc` inclus à la fin de `main.cpp`, pas des `.cpp`. Ils voient l'état partagé (potards, écran, popups), et l'état propre à chaque mode ne vit que dans son fichier.
- **La carte du code** pour s'y retrouver : `codemap/` (régénérée par `tools/codemap.py`).
- **Non fait, abandonné** :
  - les anciens modes encore éparpillés dans `main.cpp` (`MODE_ONLY` : FM1, RACK, MASTER, MIDI, SAMPS, EUCLI...) ;
  - la sortie des sous-systèmes transverses en `.cpp` ;
  - `btnMap()` et `fxTriggerBtn()` en drapeaux.
  
  `main.cpp` fait environ 20 100 lignes.


## Avancement (2026-11-24)

- **La table** `kModes[]` (`src/modes/mode_table.inc`) : une ligne par mode, avec son `AppMode`, son nom, ses drapeaux
  (`MF_SEQ`) et ses hooks (`enter`, `exit`, `play` = B1, `button`, `key`, `pots`, `tick`, `draw`, `leds`, `labels`).
  Un `static_assert` vérifie le nombre **et l'ordre** des lignes : `kIsSeq[]` et `kVizMode[]` ont disparu, et avec eux la
  classe de bugs positionnels.
- **Les points d'appel** dans `main.cpp` : chaque grand `switch(currentMode)` (labels, B1, boutons, écran, LEDs, touches,
  potards) appelle d'abord le hook du mode s'il en a un ; `switchMode()` appelle `exit` / `enter` ; `loop()` appelle `tick`.
  Un mode non migré garde son chemin actuel, sans changement.
- **Quatre modes migrés**, un fichier chacun, inclus à la fin de `main.cpp` : BATT et DIAG (`diag.inc`), LANIM
  (`lanim.inc`), LIFE (`life.inc`, avec tout son état). Code déplacé sans changement de comportement : le test
  `62_modes_fichiers` compare 10 écrans à des images faites **avant** le déplacement (0 pixel d'écart).
- `main.cpp` : 20 443 → environ 20 200 lignes.
- **Choix d'implémentation** : les fichiers de mode sont des `.inc` inclus dans `main.cpp`, pas des `.cpp` séparés. Ils voient
  ainsi les variables `static` de `main.cpp` (pots, oled, popups...) sans qu'il faille d'abord les exposer toutes ; l'état
  propre à chaque mode, lui, ne vit que dans son fichier. Passer à de vrais `.cpp` viendra quand les sous-systèmes transverses
  (étape 3 : overlay FX, menu, potards) auront leurs propres en-têtes.

**Suite** : EUCLI (le plus éparpillé, ~30 endroits, il écrit l'état de GROOVE et de DRUMS) pour éprouver l'interface sur un
séquenceur ; puis les modes génératifs (SWARM, GEN, NOOB), les animations (ANIM, LIGHT) ; `btnMap()` et `fxTriggerBtn()`
en drapeaux de `kModes[]`.

> HANDOFF §6.7 : « ne pas le faire sans accord ». Cette fiche sert à préparer la décision.

## Constat

- `src/main.cpp` ≈ **19 000 lignes** : UI, logique des 46 modes, FX, boutons, potards, écran, MIDI,
  tâches FreeRTOS.
- Chaque mode est éparpillé dans plusieurs grands `switch(currentMode)` : B1 au relâchement, B2-B4 à
  l'appui, dispatch des potards, `ctrlLabelsFor()`, `drawScreen()`, hooks d'entrée/sortie, tick.
  Ajouter un mode demande de toucher une dizaine d'endroits (voir `structure/NEW_MODE_CHECKLIST.md`).
- Plusieurs classes de bugs récurrentes viennent directement de cette forme :
  - tableaux positionnels `kIsSeq[MODE_COUNT]` / `kVizMode[MODE_COUNT]` (zéro-padding silencieux
    ou crash) ;
  - mode absent d'un `switch` : le bouton ne fait rien (`default: break;`) ;
  - état global partagé entre modes (`gModSlots[4]` partagé par AMBIENT/NOOB2/OMNI2) ;
  - nettoyage oublié à la sortie (le son d'OMNI qui continue dans le mode suivant).
- Les temps de compilation et la navigation (IDE, recherche) en souffrent aussi.

## Proposition

### Interface
```cpp
struct Mode {
    const char* name;
    uint8_t     flags;            // IS_SEQ, VIZ, HAS_FX, ...
    void (*enter)();
    void (*exit)();               // coupe ses voix, rend les ressources
    void (*onKey)(uint8_t row, uint8_t col, bool down);
    void (*onButton)(uint8_t btn, ButtonEvent ev);   // press / release / long / double
    void (*onPot)(uint8_t idx, float value, float delta);
    void (*tick10ms)();
    void (*draw)(U8G2&);
    const char* (*ctrlLabel)(uint8_t pot);
    // + serialize/deserialize (proposition 03)
};
extern const Mode* const kModes[MODE_COUNT];
```
- `kIsSeq` / `kVizMode` deviennent des `flags` sur chaque mode, ce qui fait disparaître le bug
  positionnel.
- `static_assert(sizeof(kModes)/sizeof(kModes[0]) == MODE_COUNT)`.
- Un `exit()` par défaut coupe toutes les voix du mode, ce qui supprime la classe de bugs « le son
  continue ».

### Migration incrémentale (sans big-bang)
1. Créer `src/modes/` et l'interface. Dans `main.cpp`, avant chaque `switch`, ajouter :
   `if (kModes[currentMode]) { kModes[currentMode]->onButton(...); return; }`. Les modes non migrés
   gardent leur chemin actuel.
2. Migrer d'abord les modes les plus simples et isolés (BATTERY, SYSINFO, LANIM, LIFE), puis un
   séquenceur (EUCLI) pour valider l'interface.
3. Sortir aussi les sous-systèmes transverses : `ui/overlay_fx.cpp`, `ui/menu.cpp`, `ui/pots.cpp`,
   `fx/mod_slots.cpp`.
4. À chaque étape : build des 4 cibles et scripts de test de la proposition **04**.

## Gains

- Ajouter un mode = un fichier + une ligne dans `kModes[]`.
- Plusieurs classes de bugs de CLAUDE.md deviennent impossibles par construction.
- Compilations incrémentales plus rapides, revues plus lisibles.

## Risques

- Gros diff : faire de petits commits, un mode par commit, et ne déplacer que du code (sans
  changement de comportement dans le même commit).
- Les variables `static` partagées entre modes doivent être explicitées (c'est aussi un gain).
