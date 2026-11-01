# 04 — Tests automatisés headless et CI

**Statut** : faite (2026-11-01) · **Priorité** : haute · **Effort** : M

## Réalisé

- Banc headless `grvep_sim --test` (`simulator/sim_test.cpp`) : vrai code du firmware, sans
  fenêtre ni carte son, horloge virtuelle, rendu hors temps réel via `grv_render_mixed_block()`
  (le point de mixage final, partagé avec le callback audio). Langage de script, `.wav`,
  images de référence OLED (`oled check`). Mode d'emploi : `tests/sim/README.md`.
- 7 scripts (environ 240 vérifications, quelques secondes) : modes, 35 formes, ordre FX,
  stabilité FX, modes fusionnés, silence au changement de mode, barre d'onglets (images de
  référence). Stables sur 15 exécutions.
- `tests/run_sim_tests.sh` lance toute la suite.
- CI GitHub Actions (`.github/workflows/ci.yml`) : simulateur et tests, build ESP32, garde-fou
  RAM (`tools/check_ram_budget.py`, référence `tools/ram_budget.txt` = 155 228 octets),
  absence de `TEMP_DBG`. **Pas encore vue tourner sur GitHub** (rien de poussé).
- Sonde de migration `GRVEP_MUTE_AMY=1` : coupe la sortie d'AMY dans le mixage pour voir ce
  qui dépend encore d'AMY (sert la 02).
- `CLAUDE.md` : le banc devient la méthode de test par défaut, et tout scénario destiné à la
  carte passe d'abord dans le simulateur.

Bugs trouvés par le banc dès sa mise en place :
- la reverb cachée de NOOB/GEN/SWARM/EXP restait active dans les modes suivants, et LIFE
  coupait la REVERB de la grille FX en sortant (corrigé dans `switchMode()`) ;
- une note pouvait se perdre quand deux threads consommaient la file clavier dans le
  simulateur (contourné dans le banc, voir `simtKey()`) ;
- BRWN et PINK sont 4 à 10 fois plus faibles que SAW (non corrigé, simple constat).

Reporté ailleurs :
- tests unitaires du moteur, à écrire avec le DSP maison : voir la proposition 02 ;
- builds Web/Windows/APK en CI, avec les releases : voir la proposition 16.

---
*Fiche d'origine ci-dessous.*

## Constat

- Aucun test automatisé (`test/` ne contient que le README PlatformIO par défaut et un
  `kbd_led_test`).
- La méthode actuelle (CLAUDE.md, HANDOFF §7) : **modifier `setup()` à la main** sous
  `#ifdef TEMP_DBG_*`, insérer un tap RMS dans le callback audio, lire les logs, puis tout retirer.
  Elle marche et a trouvé de vrais bugs (volumes de shapes, presets ambiants qui écrêtent, kick
  KK3 en retard), mais chaque mesure est refaite de zéro puis jetée.
- Les régressions de builds non testés sont courantes : HANDOFF signale que Android, Windows et Web
  n'ont « pas été revérifiés » après des refontes.
- Pas de CI : rien ne vérifie que les 4 cibles compilent, ni le budget RAM ESP32.

## Proposition

### A. Banc de test headless permanent (simulateur)
- Ajouter une cible `grvep_test`, ou un drapeau `--headless --script test.txt` à `grvep_sim` :
  - pas de fenêtre SDL et pas de périphérique audio ; le rendu se fait **hors temps réel**
    (on appelle `audioEngineRenderBlock()` + AMY en boucle, aussi vite que possible) ;
  - un petit langage de script :
    `mode DRUM2`, `key 2 3 down`, `pot 4 0.7`, `wait 500ms`, `tick`, `expect rms 0.05..0.2`,
    `expect peak <0.99`, `expect clip 0`, `snapshot oled out.png` ;
  - les ticks de 10 ms (LFO, séquenceurs) sont appelés de façon déterministe, ce qui règle le
    problème « `setup()` bloque `loop()` » décrit dans CLAUDE.md.
- Transformer en scripts permanents les mesures déjà faites une fois (`tests/audio/*.txt`) :
  - `shapeGain[]` : les 35 shapes, RMS dans ±3 dB du SAW ;
  - `kAmbientPresets[]` : `clip 0` sur un accord à 3 notes ;
  - accords NOOB/HOVR : pas d'écrêtage ;
  - silence après changement de mode (le bug « OMNI continue de sonner ») ;
  - chaque FX actif × NOISE : pas de NaN, pas d'explosion du feedback.
- Golden images OLED (comparaison pixel à pixel) pour les écrans de chaque mode, afin d'attraper les
  bugs de type « contenu de la couleur du fond » (HANDOFF §5).

### B. Tests unitaires du moteur
- `engine/` est du C++17 portable : tests `pio test -e native` ou CTest sur `GraphDesc`/`Engine::load`,
  la file de commandes (comportement à plein : `ENGINE_CMD_RING=32` perd des commandes en silence) et
  le format `.smp` (aller-retour d'import).

### C. CI (GitHub Actions)
- Jobs : `pio run -e esp32-s3-devkitc-1`, `simulator/build.sh`, build Windows croisé, build Web
  (emsdk), APK (optionnel, lent), puis exécution des scripts de A.
- **Garde-fou RAM** : parser la ligne `RAM: [...] X% (used N bytes from 327680 bytes)` de `pio run`
  et échouer au-delà d'un seuil (par exemple +2 Ko par rapport à la valeur de référence enregistrée
  dans le dépôt). Le DRAM a déjà cassé deux fois (CLAUDE.md, section RAM).
- Vérifier aussi l'absence de `TEMP_DBG` dans le diff.

## Critère de « fait »

- `ctest` (ou `./simulator/run_tests.sh`) passe en local et en CI.
- Un PR qui casse le build Web ou dépasse le budget RAM est rouge.

## Risques

- Rendu hors temps réel : la tâche `audioHandlerTask` n'existe pas en simulateur (xTaskCreate y est
  un no-op), il faut donc reproduire la même séquence d'appels que `loop()`.
- Le temps CI de l'APK : le mettre en job manuel ou nocturne.
