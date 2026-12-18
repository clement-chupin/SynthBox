# 03 — Sauvegarder patterns, réglages et projets sur la SD

**Statut** : faite (close le 2026-12-16) · **Priorité** : haute · **Effort** : M

## Ce qui a été fait (2026-12-04 → 2026-12-16)

La sauvegarde existe, sous une forme un peu différente de la proposition ci-dessous, gardée pour l'historique.

- **Projets sur la carte** (`src/project.inc`). B1 + B3 ouvrent le panneau REC, qui propose quatre choix :
  - AUDIO, la sortie enregistrée en WAV ;
  - CONFIG, le projet entier ;
  - ECRAN, une capture BMP ;
  - la liste des projets, pour en charger un.
  
  Il y a un dossier par projet, `/PROJETS/Pnnn/`, qui contient `projet.grv`, `audio.wav`, `ecran.bmp` et `nom.txt`.
- **Le format.** C'est « GRVPROJ1 » suivi d'entrées `[nom][taille][octets]`, une par ligne de la table `kPj[]`.
  - Au chargement, une entrée est lue si son nom est connu et que sa taille correspond. Les autres sont ignorées.
  - Un projet écrit par une version plus ancienne se charge donc toujours : seule une structure dont la taille a changé garde sa valeur courante.
  - Ajouter l'état d'un mode aux projets se fait en une ligne dans `kPj[]`.
  - Ce format remplace la paire « texte clé=valeur + un `.pat` par mode » proposée plus bas.
- **Ce qu'un projet contient** :
  - le tempo, le groove de BEAT, la longueur des séquences ;
  - tous les motifs : DRUMS (`dxMem`), POLY, SIREN, SAMPS, FM1 et DX7 avec leurs instruments et leurs potards, RACK (le rack, ses paramètres, ses motifs), BEAT ;
  - les touches de SAMPL et leurs fichiers ;
  - SLICER entier ;
  - GRANU ;
  - les FX, leur ordre et leurs modulations ;
  - le mixeur ;
  - les automations ;
  - le mode courant, enregistré par son nom.
- **Le mode LOAD** gère les projets : charger, nommer avec deux mots tirés de listes, supprimer. Le chargement ramène dans le mode où l'on était.
- **Les réglages de la machine** sont dans la NVS (`g_set`) et non sur la carte, comme le proposait la fiche : PARAM, GAMME, EQ des sorties, éclairage des touches, mixeur, calibration du HP. Ils sont donc disponibles sans carte.
- **La robustesse de l'écriture.** L'écriture atomique (`.tmp` puis renommage) n'a pas été retenue. À la place :
  - chaque écriture du projet est relue en entier et vérifiée par une somme FNV-1a, avec 3 essais (`pjSaveConfig()`) ;
  - en cas d'échec, l'écran affiche « CARTE: ECRITURE PERDUE » ;
  - une réserve de 4 Ko de RAM interne est rendue au tas pendant les écritures (`include/sd_reserve.h`), parce qu'une écriture pouvait se perdre sans erreur quand la RAM interne manquait ;
  - la carte peut être retirée et remise pendant le fonctionnement (`sdCardLost()` / `sdCardBack()`) ;
  - aucun travail sur la carte ne se fait sur la tâche des touches : seules des requêtes y sont posées, traitées ensuite par les ticks.
- **Les tests** (simulateur) : `sim_hwv2/28_rec_load`, `48_presets`, `58_rack_motifs_projet`, `60_sampl_projet_touches`, `62_slicer_projet`. Sur la carte, le 2026-12-10, un projet a été sauvé, relu et rechargé.

### Pas fait, et pourquoi on s'arrête là

- **Pas encore dans les projets** : DJ (les fichiers et fenêtres des platines), LOOP, DUO, EUCLI / GROOVE, et 303S, qui est retiré du menu (ses motifs `g_303sPats` restent sauvés). Pour les ajouter, une ligne `kPj[]` par mode.
- **Pas de sauvegarde automatique** : le propriétaire sauve avec B1 + B3 → CONFIG.
- **La version web** : la persistance (IDBFS) n'a pas été vérifiée.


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
