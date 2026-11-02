# Tests automatiques du simulateur

`grvep_sim --test script.txt` exécute le **vrai code du firmware** (`setup()`/`loop()`) sans
fenêtre ni carte son, avec une **horloge virtuelle** : `wait 500` rend 500 ms d'audio, et tous
les ticks basés sur `millis()` (séquenceurs, modulations 10 ms, écran) tombent de façon
déterministe, bien plus vite qu'en temps réel (la suite complète prend quelques secondes).

Le son est rendu par `audioEngineRenderBlock()`, **la fonction même que la sortie audio appelle
pour chaque bloc** (`src/audio_out_esp32.cpp` sur la carte, `simulator/audio_out_miniaudio.c`
ailleurs). Les tests vérifient donc le résultat sonore réel ; ils ont accompagné tout le retrait
d'AMY (propositions 02/04) et serviront de filet pour le DSP maison.

## Lancer

```bash
tests/run_sim_tests.sh              # compile le simulateur puis lance tous les scripts
tests/run_sim_tests.sh --no-build   # sans recompiler
tests/run_sim_tests.sh 03           # seulement les scripts dont le nom contient « 03 »
./simulator/build/grvep_sim --test tests/sim/03_fx_ordre.txt   # un script, sortie complète
```

Code de sortie : 0 si tout passe, 1 si au moins un `expect` échoue, 2 en cas d'erreur de
script. La CI (`.github/workflows/ci.yml`) lance la même chose à chaque push. Chaque lancement
utilise une carte SD temporaire, qui contient les fichiers de `tests/sim/assets/` (`GRVEP_SD_ROOT`) : ton `~/Music` n'est jamais touché.

## Écrire un script

Une commande par ligne, `#` pour les commentaires.

| Commande | Effet |
|---|---|
| `mode NOM` | Ouvre un mode, par son nom à l'écran (`SYNTH`, `NOOB`, `GRV`, `SERUM`...) ou `X0X`, `303S2`. Ferme le menu. |
| `shape NOM` | Forme de SYNTH (`SAW`, `J:PNO`, `WHT`...) |
| `bpm N` | Tempo |
| `key L C down\|up` | Touche ligne `L` (0-3), colonne `C` (0-7), comme sur le clavier : jouée, et donnée au menu ouvert (FX...) comme le fait `loop()` |
| `tap L C [ms]` | Appui, attente (200 ms par défaut), relâchement |
| `pot N V` | Potard 1-7 à la valeur `V` (0-1), injecté comme une vraie rotation d'encodeur |
| `btn N press\|down\|up` | Bouton B1-B4 |
| `click` | Clic du joystick (appui de 80 ms) |
| `joy X Y` | Position du joystick, -1..1 (Y : -1 = bas) ; reste en place jusqu'au prochain `joy` |
| `fx NOM on\|off` | Active ou désactive un FX comme dans la grille (FILT, DELAY, REVERB...) |
| `fxparam NOM I V` | Paramètre `I` (0-3) d'un FX |
| `menu open\|close` / `menu tab N` | Menu principal (ouvert sur l'onglet `N`, 0 = RECNT) |
| `wait MS` | Rend `MS` ms d'audio en faisant tourner `loop()` |
| `sleep MS` | Laisse passer `MS` ms de temps réel sans rendre d'audio (conversion d'un sample par la tâche de chargement) |
| `realtime on\|off` | Cale le rendu sur le temps réel : nécessaire dès qu'un sample est lu en streaming depuis la SD |
| `keynote L C` | Affiche la note MIDI (et sa fréquence) que joue une touche |
| `measure` | Démarre une nouvelle fenêtre de mesure |
| `expect rms\|peak\|clip\|bright\|hz OP V` | Vérifie la fenêtre de mesure (canal gauche). `OP` : `> >= < <= == !=` |
| `expect mode == NOM` | Mode actif |
| `expect fxorder == A>B` | Ordre de la chaîne FX (`-` = vide) |
| `expect overlay == N` | Overlay affiché (0 = aucun) |
| `expect menu == 0\|1` | Menu principal fermé / ouvert |
| `show [texte]` | Affiche les mesures de la fenêtre, sans verdict (pour calibrer un seuil) |
| `print texte` | Affiche un texte |
| `midi S D1 D2` | Un message MIDI reçu de l'ordinateur (décimal ou `0x..`), ex. `midi 0x90 69 100` |
| `midiclock BPM N` | L'horloge MIDI de l'ordinateur : N noires de 24 tops, en temps virtuel |
| `expect bpm\|playing\|steps\|clkout ...` | Tempo suivi, transport du mode (1/0, -1 : aucun), pas accordés par `seqStepDue()`, tops d'horloge envoyés depuis `measure` |
| `wav start f.wav` / `wav stop` | Enregistre la sortie pour l'écouter |
| `oled save f.pbm` | Capture l'écran OLED (chemin relatif au script) |
| `oled check f.pbm` | Compare l'écran à une image de référence, créée au premier passage (en cas d'écart : `f.pbm.actual.pbm`) |
| `forshape` ... `endfor` | Répète le bloc pour chacune des 35 formes de SYNTH (`$shape` = son nom) |

Les mesures : `hz` est la fréquence fondamentale (passages par zéro, pour un son à une seule note) ; `rms` et `peak` en unités 16 bits (pleine échelle 32767) ; `clip` compte les
échantillons à ±32767 ; `bright` vaut RMS(dérivée)/RMS, un indicateur simple des aigus (plus
c'est haut, plus c'est brillant). En fin de script, le banc affiche aussi le **coût
rendu + `loop()` en % du temps réel** sur PC : un indicateur relatif pour suivre l'effet d'une
optimisation DSP, pas une mesure ESP32.

## Scripts actuels

| Script | Vérifie |
|---|---|
| `01_modes_entree` | Chaque mode du menu s'ouvre sans planter ; silence au repos |
| `02_synth_formes` | Les 35 formes sonnent, un accord ne sature pas, le relâchement ramène au silence |
| `03_fx_ordre` | La chaîne FX suit l'ordre d'activation (DELAY>FILT contre FILT>DELAY) |
| `04_fx_stabilite` | Chaque FX laisse passer le son sans saturer ni exploser |
| `05_modes_fusionnes` | Bascules NOOB/OMNI ↔ ambient et kit X0X 808/909 sans couper le son |
| `06_silence_changement_mode` | Quitter un mode coupe ce qu'il jouait (dont la reverb cachée de NOOB/GEN) |
| `08_choke_hihat` | Un hi-hat fermé coupe l'ouvert (X0X, DRUMS) |
| `09_omni_strum` | Strum d'OMNI au joystick (voix de la façade, ex-AMY) : présent, coupé au changement de mode |
| `10_omni_beat` | Les 4 kits de la boîte à rythme d'OMNI jouent de vrais hi-hats (régression des tables AMY) |
| `11_filtre_live` | Les macros de filtre (MOD2...) agissent, et la sortie du mode rend le filtre de la forme |
| `12_stone` | STONE : justesse (note 69 = hauteur du fichier), relâchement, boucle (fichier `assets/sine440.wav`) |
| `13_granu` | GRANU : hauteur de chaque tranche, sens de lecture, boucle LOP (fichier `assets/asteps.wav`) |
| `14_break` | BREAK : choix du fichier au joystick, le générateur joue puis s'arrête |
| `07_menu_onglets` | Barre d'onglets : 3 visibles, sélection centrée, calée aux bouts (images `golden/`) |

Pour calibrer un nouveau test : écrire le scénario avec `show`, lancer le script seul, puis
remplacer les `show` par des `expect` avec une marge raisonnable par rapport aux valeurs vues.

## Limites

- Tout tourne sur PC : la vitesse, la RAM et le comportement du DSP en virgule fixe sur ESP32
  ne sont pas couverts. Le budget RAM est vérifié à part (`tools/check_ram_budget.py`), et le
  test sur carte reste nécessaire.
- Pas de carte SD réelle : les modes à samples (SAMPL, STONE, DJ...) ne sont testés qu'à
  l'ouverture.
- Les tâches annexes (affichage, LEDs, chargement de samples) tournent dans de vrais threads :
  ce qui en dépend n'est pas strictement déterministe.
