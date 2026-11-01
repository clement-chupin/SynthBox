# 03 — Sauvegarder patterns, réglages et projets sur la SD

**Statut** : idée · **Priorité** : haute · **Effort** : M

## Constat

- Les patterns des séquenceurs (`drum2PatSave()`, `drumSPatSave()`, slots GEST, GROOVE, EUCLI,
  303S/303S2, CRUNCH, TRACKER…) sont des `memcpy` **en RAM**. Le seul code qui écrit sur la SD
  concerne le cache vidéo `.bvid` et le cache sampler `.smp` (`audio_engine.cpp`, `smp_import.cpp`).
- Conséquence : **tout le travail est perdu à l'extinction**, et aussi les réglages globaux (volume,
  BPM, FX actifs, mode courant, presets modifiés).
- Tous les projets comparables (Deluge, Plinky, Zynthian, MiniDexed) sauvegardent leur état. C'est
  le plus gros manque fonctionnel.

## Proposition

### Format
- Un dossier par projet : `/grvep/projects/<nom>/`.
  - `project.txt` : métadonnées et réglages globaux (BPM, swing, volume, FX + paramètres, mode
    courant). Format **clé=valeur texte**, lisible et diffable, simple à parser sans bibliothèque.
  - `<mode>.pat` : un fichier binaire par mode séquenceur, avec en-tête
    `{magic "GRVP", version u16, mode u8, taille}` suivi des structures brutes. Le numéro de
    version permet de migrer quand une structure change.
- Réglages machine (luminosité, calibration joystick/pots, dernier projet ouvert) dans la **NVS**
  (`Preferences`) plutôt que sur la SD : ils sont disponibles même sans carte.

### Implémentation
1. Interface commune par mode : `size_t serialize(uint8_t* buf, size_t cap)` /
   `bool deserialize(const uint8_t*, size_t, uint16_t version)`. Elle s'intègre naturellement à
   l'interface `Mode` de la proposition **05**. Sans **05**, il faut une table de pointeurs de
   fonction indexée par `AppMode`.
2. Écriture **atomique** : écrire dans `x.tmp`, `fflush`, puis renommer. Point important vu les
   erreurs d'écriture SD aléatoires mesurées pendant les conversions MP3 (voir CLAUDE.md,
   `flushBlock()`).
3. Toutes les E/S SD passent par la **tâche loader existante** (`smpLoaderTask`) ou une file dédiée,
   jamais depuis la tâche audio. Attention aussi au verrou interne de `fopen`, qui demande de la RAM
   interne (voir **06**).
4. UI : un mode utilitaire « PROJ » (ou une entrée dans le menu) avec Nouveau / Ouvrir / Sauver /
   Sauver sous. Nom par défaut horodaté, ou choisi sur la grille 4×8 en alphabet réduit.
5. Sauvegarde automatique optionnelle : debounce de 10 s après la dernière modification, plus une
   sauvegarde au changement de mode.
6. Simulateur, Android et Web : même code via la HAL SD existante. Sur le Web, vérifier la
   persistance (IDBFS d'Emscripten).

## Critère de « fait »

- Faire un pattern DRUM2, éteindre, rallumer, recharger : le pattern est identique (vérifié en
  simulateur, puis sur carte).
- Un fichier de version N-1 se charge encore après un changement de structure.

## Risques

- La RAM interne pour les buffers de sérialisation : utiliser la PSRAM.
- Une coupure d'alimentation pendant l'écriture : couverte par l'écriture atomique.
