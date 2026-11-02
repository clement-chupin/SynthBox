# Plan de migration : retirer AMY, passer au DSP maison

> Source de vérité de la migration, versionnée. Elle remplace l'ancien
> `~/.claude/plans/mutable-nibbling-melody.md`, resté sur une autre machine et dépassé depuis que
> l'objectif a changé.
>
> **Objectif (propriétaire, 2026-11-01)** : supprimer AMY définitivement et se concentrer sur un DSP
> maison optimisé pour l'ESP32-S3, construit sur le moteur à graphe de `engine/`.

## Où on en est (2026-11-01)

**AMY est retiré** (phases A à D faites ; reste la phase E, continue) : le firmware et les quatre cibles n'ont plus
qu'un moteur, `engine/`, derrière la façade `audio_engine.cpp`, et une sortie audio propre au
projet (`src/audio_out_esp32.cpp`, `simulator/audio_out_miniaudio.c`). L'inventaire des
fonctions encore vides se régénère avec `python3 tools/amy_report.py`.

### État par mode

| Mode(s) | Son | Reste à faire |
|---|---|---|
| SYNTH, NOOB, LIFE, SWARM, GEN, EXP*, PKMN | nouveau moteur (graphe principal) | — (`audioSetFilter()` branché, B1) |
| OMNI / OMNI2 | nouveau moteur ; strum par les voix de la façade (`audioStrumPluck`) | — |
| SERUM, AMBIENT, NOOB2, OMNI2 | nouveau moteur (rôle « mod ») | — |
| 303S, 303S2, I303, piste 303 GEST/GROOVE | nouveau moteur (rôle T303) | — (SW2, B2) |
| DRUMS, GEST2, X0X, GROOVE, EUCLI | nouveau moteur (Pads, synthé de batterie), choke natif | — |
| SAMPL, SAMPS, aperçu du navigateur, DJ | nouveau moteur (SampleBank + streaming SD) | — |
| STONE | nouveau moteur (sampler en streaming, 6 pads dédiés) | — (B3) |
| GRANU, BREAK | nouveau moteur (sampler en streaming, pads 52 à 63 partagés avec STONE) | — (B4) |
| MOD2, FELU, PRESETS | nouveau moteur (approximation par forme) ; macros de filtre branchées (B1) | — |

Les lignes « à vérifier » le seront par un script `tests/sim` au moment d'y toucher.

## Règles pour toute la migration

1. **Le banc de test fait foi** (`tests/sim/README.md`). Chaque phase ajoute les scripts des modes
   qu'elle touche, puis `tests/run_sim_tests.sh` doit passer. (Pendant la migration, les sondes
   `GRVEP_MUTE_AMY` / `GRVEP_MUTE_ENGINE` isolaient chaque moteur ; elles sont parties avec AMY.)
2. **Simulateur d'abord, carte ensuite** (`CLAUDE.md`). Chaque phase finit par un passage sur la
   carte (charge CPU du rendu, heap interne libre, écoute), avec des scénarios déjà validés dans le
   simulateur.
3. **RAM** : `tools/check_ram_budget.py` à chaque build ESP32, et heap interne mesuré sur la carte
   en fin de phase.
4. Petites étapes, une par commit quand le propriétaire demande un commit.

## Phases

### A. Derniers sons et régressions liés à AMY — **faite le 2026-11-01**
- A1. Choke hi-hat : le moteur le faisait déjà nativement (groupes de choke des pads). Les
  6 « stops » envoyés à AMY étaient du code mort et sont supprimés. Test `08_choke_hihat`.
- A2. Strum d'OMNI : 8 voix pincées écrites dans la façade (`audioStrumPluck`, polyBLEP,
  enveloppe (1 − t/600 ms)²), calibrées sur AMY (niveaux par forme d'onde à ~10 %). Elles
  passent désormais par la chaîne FX. Test `09_omni_strum`.
- A3. Batteries d'OMNI : **régression trouvée et corrigée**. Les tables visaient l'ancienne
  banque AMY : les hi-hats jouaient des kicks, etc. Les 4 kits sont reconstruits sur les
  8 pads du moteur (choix de pad et accord), et l'arrêt à la sortie se fait par
  `audioDrumSynthAllOff()`. Test `10_omni_beat`.
- A4. `amy_sysclock()` remplacé par `audioClockMs()` (millisecondes d'audio rendu).
- A5. Code mort supprimé : `triggerDrumSound()` et sa table, `AMY_OSC_DRUM_BASE`,
  `AMY_OSC_STRUM`.
- Bilan : usages directs d'AMY dans `src/` passés de 39 à 17 lignes (init, `amy_update()`,
  includes, plus `wifi_audio.cpp`, compilé nulle part, à supprimer en phase D). RAM +344
  octets (voix de strum). Flashé sur la carte, démarrage OK ; **à écouter** : beat et strum
  d'OMNI.

### B. Fonctions vides encore appelées — **faite le 2026-11-01**
- B1. **Fait (2026-11-01)** : `audioSetFilter()` (39 appels) pilote le filtre du graphe
  principal ; `cutoff ≤ 0` restaure le filtre de la forme (`audioRestoreShapeFilter()`, ex-vide).
  `audioSetAllFilters*()` (hérités) y renvoient. Les macros de MOD2/FELU/PRESETS et les potards
  de filtre des modes EXP/GEN/POKEMON agissent de nouveau. Test `11_filtre_live`.
- B2. **Fait (2026-11-01)** : SW2, les sous-octaves du 303 (ondes SWF/SQF/SNF), sont deux
  oscillateurs de la voix du 303 (-12 et -24 demi-tons, `T3_SUB1`/`T3_SUB2`) : ils suivent ses
  notes, glissandos et bends ; P2 dose -12 (0 à 50 %) puis -24 (50 à 100 %). Au passage :
  - le `drive` du shaper du moteur est en **octaves** (gain 2^(drive/256)), pas en multiplicateur :
    le wavefold de P2, la disto du 303 et les FX REP/BITCRS lui envoyaient un gain qu'il lisait
    comme 2^gain (jusqu'à x64) ; SAW à P2 = 1 était quasi muet. Conversion unique
    `shaperDriveFromGain()` ; le pli du 303 s'arrête à 7x et 60 % de mélange ;
  - changer d'onde vers SWF/SQF/SNF gardait le pli de l'onde précédente : corrigé.
  - Test `15_t303_p2`.
- B3. **Fait (2026-11-01)** : STONE sur le sampler en streaming (même chargement que les touches
  de SAMPL), 6 pads dédiés (52 à 57) comme voix, note 69 = hauteur du fichier, fenêtre
  start/end, boucle sur la fenêtre, relâchement de 40 ms (fondu du pad). Justesse mesurée à
  ±0,1 demi-ton. Test `12_stone`, avec le fichier de test `tests/sim/assets/sine440.wav`.
- B4. **Fait (2026-11-01)** : GRANU et BREAK sur le sampler en streaming.
  - Une tranche est une fenêtre de pad. Les tranches inversées utilisent une **fenêtre inversée
    ajoutée au sampler** (`sampler_modules.cpp`, marquée GrvEP-fusion : `end < start` = lecture de
    `start` vers `end`, en boucle avec le flag de région).
  - LOP boucle la tranche, FUL boucle de la tranche jusqu'à la fin du fichier.
  - Les voix sont allouées dans les pads 52 à 63, partagés avec STONE.
  - Tous les ordres (jouer, arrêter, démarrer à une date `audioClockMs()`) passent par une file
    vidée par le thread audio en début de bloc : le séquenceur de GRANU enchaîne ses tranches au
    bloc près.
  - État en PSRAM : `tools/check_ram_budget.py` l'avait attrapé à +1,2 Ko en `.bss`.
  - Tests `13_granu` (hauteur de chaque tranche, sens de lecture, LOP) et `14_break`.
  - Au passage, le navigateur SD est maintenant **trié** (dossiers puis fichiers, ordre
    alphabétique) : même ordre sur la carte et sur PC, et des tests déterministes.
- B5/B6. **Supprimés (2026-11-01)** : les modes CRUNCH (venu d'un autre projet, jugé non
  nécessaire par le propriétaire) et TRACKER (absent du menu, muet). Récupérables dans le
  commit `3321d4e`. RAM statique -2,9 Ko.
- B7. **Fait (2026-11-01)** : les autres fonctions vides sont supprimées (appels compris) :
  `audioT303Feedback` (toujours appelée avec 0), `audioStoneFadeTick`, `audioKeyIsLarge`/
  `audioPlayKeyStreamed` (toutes les touches sont en streaming), `audioDJChunkTouches*`,
  l'ancienne API granulaire et le cache flash d'AMY. `tools/amy_report.py` ne liste plus que
  `usbAudioCardBegin`, vide seulement dans les builds sans USB.
- Outils de test ajoutés pour cette phase : `tests/sim/assets/` (copiés sur la carte SD du
  banc), `sleep`, `realtime on` (le streaming SD est temps réel), `keynote`, et la mesure de
  hauteur `hz` (passages par zéro, insensible au résidu aigu du rééchantillonnage).

### C. Sortie audio propre au projet — **faite le 2026-11-01**
- Interface `engine/hal/hal_audio_out.h` du moteur, démarrée en fin d'`audioInit()` avec
  `audioOutRender()` (rendu des moteurs, puis alimentation de la carte son USB).
- ESP32 : `src/audio_out_esp32.cpp`, **porté du `framework/boards/hwv1/audio_out_esp32.cpp` de
  l'ami** (même carte). On garde la tâche I2S sur le cœur 1 et les blocs de 64 trames ; on
  laisse de côté son pilotage du haut-parleur (brochage GPIO 5 incertain) et l'attente de fin
  de démarrage.
- Mesuré sur la carte : rendu moyen ~0,23 ms par bloc de 1,45 ms, 0 bloc en retard, 0
  décrochage. Les statistiques sont écrites sur le port série (`[AUDIO]`) au démarrage et à
  chaque problème.
- PC / Android / Web : `simulator/audio_out_miniaudio.c` (miniaudio sorti du dossier d'AMY vers
  `simulator/third_party/miniaudio/`). Il garde l'anneau `output_ring` des fenêtres spectrogramme
  et EQ.
- `loop()` n'est plus cadencé par `amy_update()` : sur la carte, `vTaskDelay(1)` par passage.

### D. Retrait d'AMY — **fait le 2026-11-01**
- `lib/AMY Synthesizer/` supprimé (52 Mo), ainsi que `AMY-Arduino.h` (simulateur, Web) et
  `web_amy_stubs.c` ; plus d'AMY dans les CMake (simulateur, Android, Web) ni dans
  `platformio.ini`.
- `src/amy_ids.h` garde les identifiants d'onde et de filtre que les tables de `main.cpp`
  utilisent encore.
- Mesuré : **RAM interne libre après démarrage ~10 Ko → ~78 Ko** ; flash 54,8 % → 38,2 % ; RAM
  statique −2,9 Ko.
- Régression trouvée et corrigée : sans la PSRAM qu'occupait AMY, Pads prenait 1 280 Ko et
  plus rien ne s'initialisait derrière lui. Une réserve de 448 Ko est maintenant gardée
  (`initPadsEngine()`).
- **Non vérifiés ici** (outils absents de ce PC) : builds Web (Emscripten), Windows (MinGW) et
  APK (NDK). Le build Android ne compilait d'ailleurs déjà plus les sources du moteur depuis le
  fork ; c'est corrigé, mais sans test.

### E. DSP maison optimisé ESP32-S3 — continu
- Profilage par module sur la carte (statistiques `audio_out`), optimisation des modules les plus
  coûteux (virgule fixe, instructions ESP32-S3 : `engine/dsp/fft_s3.S` en donne l'exemple).
- Tests unitaires des modules du moteur (venus de la proposition 04) : rendu d'un module seul,
  comparaison à une référence.
- Exploiter les modules inutilisés (proposition 08 : Plaits/Braids, DX7, Strings...).

## Journal

- 2026-11-01 : plan créé (proposition 01), inventaire `tools/amy_report.py`, sondes `GRVEP_MUTE_AMY` / `GRVEP_MUTE_ENGINE`.
- 2026-11-01 : phase A faite (voir ci-dessus). Phase B : B1, B3 et B4 faits. Fonctions vides encore appelées : 45 → 22. RAM interne +176 octets au total pour B. Flashé, démarrage OK.
- 2026-11-01 : phases C et D faites : **AMY est retiré**.
- 2026-11-01 : phase B finie : SW2 et le drive du shaper (B2), CRUNCH et TRACKER supprimés, plus aucune fonction vide. RAM statique 149 884 octets (-2,9 Ko). Reste la phase E.
