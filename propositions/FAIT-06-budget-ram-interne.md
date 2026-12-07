# 06 — Budget RAM interne : mesurer, déplacer en PSRAM, surveiller

**Statut** : fait (2026-11-24, mesuré sur la carte) · **Priorité** : haute · **Effort** : M

## Avancement (2026-11-24) — détails dans `structure/RAM_BUDGET.md`

- **Trouvé** : `EXT_RAM_ATTR` ne fait rien dans ce framework (`CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY` désactivé). Les
  banques de patterns « en PSRAM » étaient en RAM interne.
- **Déplacé** : 13 tableaux de l'interface (patterns de GEST, DR2, GROOVE, FM1, chemins de SAMPS, image vidéo) en PSRAM, par
  `PSRAM_TABLE` (alloués au démarrage, utilisés comme avant). RAM statique : **135 700 → 107 692 octets (−28 Ko)**. Aucun n'est
  lu par le rendu audio ni par un DMA. L'arène PSRAM des moteurs perd autant, et celle du simulateur aussi (mêmes limites).
- **Mesuré** : le top 30 des symboles en RAM interne est dans `RAM_BUDGET.md`. Il ne reste que des tampons DMA USB, les tables
  du rendu audio et des bibliothèques.
- **Codes retour** : la création de chaque tâche et les échecs de `audioInit()` (moteurs, arène, pads) donnent
  `[BOOT] FAILED` sur le port série, un popup de 6 s au démarrage et la ligne `ERR:` de DIAG, au lieu d'un gel silencieux.
- **Surveillance** : DIAG affiche en continu la PSRAM (libre / total / minimum), la RAM interne (libre / minimum / plus grand
  bloc), la charge du rendu et la marge de pile de `loop`, `audioHdlr`, `led` et `disp`.
- **Garde-fou CI** : il existait déjà (`tools/check_ram_budget.py`) ; référence abaissée à 107 692.
- **Pas fait** : `ENGINE_CMD_RING` à 64. Les moteurs, et leur file de commandes, sont en PSRAM depuis le 2026-11-13 : la RAM
  interne n'y gagnerait rien, et la perte de commandes a été corrigée autrement (`commands_pending()`).

- **Sur la carte** : la première version allouait les tableaux pendant l'initialisation statique, avant que la PSRAM soit
  dans le tas (les bibliothèques `qio_qspi` de la carte n'ont pas `CONFIG_SPIRAM_BOOT_INIT`). Ils retombaient en RAM interne,
  sans gain (72,7 Ko libres). Ils sont maintenant alloués au début de `setup()` : **102 Ko libres après le démarrage**
  (plus grand bloc 94 Ko), 76 Ko en fonctionnement dans RACK après des accords FM et Strings (46,6 Ko avant). La ligne
  `[PSRAM] UI tables: … (0 of them in internal RAM)` le vérifie à chaque démarrage.
- **Piles** (sous charge mixte) : `loop` 14,8 Ko jamais utilisés sur 20, `audioHdlr` 7,1 sur 8, `led` 1,7 sur 3,
  `disp` 0,3 sur 2 : la pile de l'affichage passe à 3 Ko. Pas de réduction des autres : plus nécessaire, et des chemins
  (décodage PNG de MEDIA, chargement de dossier) n'étaient pas dans la mesure.

## Constat (CLAUDE.md, mesures sur carte)

- Heap interne après boot : **~11,6 Ko** seulement. On était à 2,6 Ko avant de déplacer trois
  `GraphDesc` de 6 Ko en PSRAM.
- Symptômes déjà rencontrés : échec de link (DRAM débordée) ; `Engine::load()` en `Err::NoMem`
  silencieux ; `xTaskCreatePinnedToCore()` qui échoue et **fige l'OLED** ; `fopen` qui abandonne
  faute du petit verrou en RAM interne.
- Les 3 appels `xTaskCreatePinnedToCore` de `setup()` (`audioHdlr` 8 Ko, `led` 3 Ko, `disp` 2 Ko)
  **ne vérifient pas leur code retour**.
- Seulement 8 usages de `heap_caps_malloc`/`ps_malloc`/`EXT_RAM_BSS_ATTR` dans `main.cpp`, alors que
  ce fichier déclare beaucoup de tableaux `static` de patterns (DRUM2, DR2 64 pas, GEST, GROOVE…)
  qui n'ont **aucun besoin d'être en RAM interne** : ils ne sont lus ni par DMA ni dans une ISR.

## Proposition

1. **Mesurer** : générer le linker map et classer les symboles `.bss`/`.data` par taille
   (`xtensa-esp32s3-elf-nm --size-sort -S`, ou `pio run -t size` +
   `idf.py size-components`-like). Écrire le top 30 dans `structure/RAM_BUDGET.md`.
2. **Déplacer** les gros tableaux de patterns et d'état UI en PSRAM avec `EXT_RAM_BSS_ATTR`
   (nécessite `CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY`, à vérifier dans le framework pioarduino
   utilisé) ou par allocation PSRAM au boot. Laisser en interne seulement ce qui est lu par le
   rendu audio temps réel (la PSRAM est plus lente) et ce qui sert au DMA (I2S, LEDs).
3. **Vérifier les codes retour** : `xTaskCreatePinnedToCore` → `!= pdPASS` donne un message à
   l'écran et dans le log série, au lieu d'un gel silencieux. Même chose pour `Engine::load()`.
4. **Surveiller** : dans MODE_SYSINFO, afficher en continu `heap_caps_get_free_size(MALLOC_CAP_INTERNAL)`,
   `heap_caps_get_largest_free_block`, le minimum historique (`heap_caps_get_minimum_free_size`), la
   PSRAM libre et le high-water-mark des piles de tâches (`uxTaskGetStackHighWaterMark`), qui
   permettra peut-être de réduire la pile de `audioHdlr` (8 Ko).
5. **Garde-fou CI** (voir **04**) sur le % RAM du link.
6. Objectif chiffré : **≥ 40 Ko de heap interne libre après `setup()`** et suffisamment de marge
   pour relever `ENGINE_CMD_RING` à 64 (la file pleine perd des commandes en silence).

## Critère de « fait »

- `RAM_BUDGET.md` écrit, heap interne libre mesuré sur carte ≥ objectif, aucune régression audio
  (le rendu ne lit pas de PSRAM dans sa boucle chaude, à profiler).

## Risques

- Déplacer en PSRAM une donnée lue dans la boucle audio : clics ou dépassements de budget CPU.
  À profiler avec un compteur de cycles autour du rendu.
