# GrvEP-fusion — le firmware du GRV-mini

**Le site : https://clement-chupin.github.io/SynthBox/** — présentation du GRV-mini, simulateur à essayer dans le
navigateur, vidéos, téléchargements (APK Android, Windows) et documentation.

GrvEP-fusion est le firmware d'une groovebox / synthétiseur portable sur **ESP32-S3**. Il garde l'interface de GrvEP
et tourne sur le moteur DSP à graphe de [SevenistSynth_RitualMachine](https://github.com/sevenist/SevenistSynth_RitualMachine)
(sevenist). La fusion est terminée : AMY, l'ancien moteur, a été retiré le 2026-11-01
([structure/MIGRATION_PLAN.md](structure/MIGRATION_PLAN.md)).

- **La carte principale est le GRV-mini (HWV2, depuis 2026-11-29)** : 4×4 touches + F1-F4, écran couleur 128×160,
  8 potards, 2 encodeurs, joystick, codec ES8388 (entrée et sortie audio), carte SD. Build : `pio run -e hwv2`.
- La première carte (HWV1 : 4×8 touches, OLED 128×128, 7 potards) compile toujours : `pio run -e esp32-s3-devkitc-1`.
- Les modes, par onglet : SYNTH (FM1, DX7, RACK), SAMPL (SAMPL, DJ, SLICER, BEAT, LOOP, DUO), GENER, SEQNC (DRUMS, SAMPS,
  SIREN, POLY, GEST avec son mode SONG, EUCLI, MASTER, MPC), AUTRE (PARAM, LOAD, utilitaires).
- Projets (audio, configuration, capture d'écran) sur la carte SD : B1 + B3, puis MODE_LOAD.

![GrvEP](./images/image.jpg)

**Utilisateur ?** [docs/GUIDE_UTILISATEUR.md](docs/GUIDE_UTILISATEUR.md) et le tutoriel rapide [docs/tuto/TUTO.pdf](docs/tuto/TUTO.pdf).

**Développeur, ou envie de contribuer via Claude Code ?** [CLAUDE.md](CLAUDE.md) (contexte condensé : cibles de build, moteur,
méthode de test), [structure/HANDOFF.md](structure/HANDOFF.md) (passation), [codemap/](codemap/) (la carte du code),
[structure/](structure/) (architecture), [propositions/](propositions/) (travail en cours et à venir). L'historique détaillé :
[structure/CHANGELOG.md](structure/CHANGELOG.md).

Le même code applicatif (`src/` + le moteur vendorisé dans `engine/`) tourne sur quatre cibles :

- **ESP32-S3** — le matériel réel, via [PlatformIO](https://platformio.org/).
- **Simulateur desktop Linux/Windows** — la carte reconstruite en SDL2, pour développer et tester sans le matériel ; il sert aussi
  aux tests automatiques (`tests/run_sim_tests.sh [--hwv2]`, lancés par la CI).
- **APK Android** — le même simulateur SDL2, compilé nativement en C++ pour Android.
- **Web (WebAssembly)** — le même simulateur compilé via Emscripten, essayable sur le site.

Les binaires (APK, `.exe` Windows, firmware) sont publiés sur la page
[Releases](https://github.com/clement-chupin/SynthBox/releases) du dépôt, pas dans le dépôt.

## Le simulateur du GRV-mini (HWV2), habillé comme les vidéos

Le même habillage que les vidéos de `tools/anim/grvanim.py` (planche, touches éclairées, potards, encodeurs, joystick), sous cinq formes :

| Forme | Construire | Lancer |
|---|---|---|
| Linux | `cd simulator && ./build.sh hwv2` | `simulator/build_hwv2/grvep_sim` |
| Python | `python3 -m venv ~/.venvs/grvsim && ~/.venvs/grvsim/bin/pip install pygame` | `~/.venvs/grvsim/bin/python tools/grvsim.py [--carte DOSSIER]` |
| Windows | `cd simulator && ./build_windows.sh hwv2` | `simulator/GRV-mini.exe` |
| Web | `web/grvmini/build.sh` (la carte : `web/grvmini/make_sd.py`, des samples joués par le synthé) | `python3 -m http.server 8080` à la racine, puis http://localhost:8080/docs/grvmini/ (glisser-déposer des .wav / .mp3 : ils vont dans /IMPORT) |
| Android | `./build_native_apk.sh` (première fois : `android-native/setup_android.sh`) | `adb install -r android-native/app/build/outputs/apk/debug/app-debug.apk` |

Souris / doigts : une touche tenue tant qu'on appuie ; un potard tiré vers le haut / le bas (ou la molette) ; un encodeur tiré (un cran
par 24 px) ou la molette, un appui sans tirer = son poussoir ; le joystick tiré, un appui sur son chapeau = son poussoir. Clavier : les
4 x 4 = `1234 / QWER / ASDF / ZXCV`, F1-F4, PLAY B1 B2 B3 = `7890`, le joystick = les flèches, son poussoir = Entrée, l'encodeur A = `[ ]`,
l'encodeur B = `; '`. Après une modification de `tools/anim/habillage/` : `python3 tools/anim/grvanim.py simpack`.
L'APK a son propre habillage en portrait (`tools/anim/habillage_telephone/`, planche 360 x 832, commandes agrandies) : après une
modification, `python3 tools/anim/grvanim.py simpack simulator/skin_tel --habillage tools/anim/habillage_telephone --scale 3
--sans-bandeau` puis `./build_native_apk.sh` (voir le LISEZMOI.txt du dossier).

## Build pour l'ESP32

Prérequis : [PlatformIO](https://platformio.org/install/cli) (`pip install platformio` ou l'extension VSCode).

```bash
# GRV-mini (HWV2) : compiler, puis compiler et flasher (le port du pont CH343)
pio run -e hwv2
pio run -e hwv2 -t upload --upload-port /dev/ttyACM0

# La première carte (HWV1)
pio run -e esp32-s3-devkitc-1
pio run -e esp32-s3-devkitc-1 -t upload

# Moniteur série
pio device monitor -b 115200
```

Un firmware déjà compilé (`GRV-mini-firmware.bin`, à flasher à l'adresse 0) est joint à chaque Release :
`esptool.py --chip esp32s3 write_flash 0x0 GRV-mini-firmware.bin`.

La configuration de build (partitions 16MB, PSRAM, USB MIDI...) est définie dans [platformio.ini](platformio.ini).

## Build et lancement du simulateur

Le simulateur reproduit le firmware sur Linux avec SDL2 (fenêtre, clavier, joystick, LEDs simulées).

Prérequis : `cmake`, un compilateur C++, `libsdl2-dev` (un `.deb` est fourni dans `simulator/` si besoin d'une install hors-ligne).



![GrvEP](./images/simulator.png)



```bash
cd simulator
./build.sh

# Lancer
./build/grvep_sim

# or in one line
./simulator/build.sh; ./simulator/build/grvep_sim

```

Le binaire est produit dans `simulator/build/grvep_sim`.

Deux fenêtres supplémentaires s'ouvrent automatiquement à côté (desktop uniquement,
absentes sur Android), toutes deux basées sur le même flux audio réellement envoyé à
la sortie (donc déjà passé par tous les FX actifs) :

- « GrvEP - Spectrogramme » : waterfall défilant (historique dans le temps).
- « GrvEP - EQ » : courbe unique en temps réel, des graves (gauche) aux aigus
  (droite), comme un analyseur de spectre/EQ classique — plus directe que le
  waterfall pour voir immédiatement l'effet d'un réglage.

Les deux sont pratiques pour régler un filtre/EQ/FX à l'œil, notamment avec les
instruments de bruit (catégorie NOISE : WHT/PINK/BRWN) dont le spectre plein-bande
rend immédiatement visible la réponse en fréquence de l'effet.

## Build d'un .exe Windows (cross-compilation depuis Linux)

Un exécutable Windows tout-en-un (statiquement lié : ni SDL2.dll, ni libstdc++/libwinpthread
à côté) peut être compilé depuis Linux via MinGW-w64 :

```bash
cd simulator
./build_windows.sh
```

Au premier lancement, le script télécharge et extrait (sans root/sudo) le compilateur croisé
et les fichiers de dev SDL2 dans `simulator/.winbuild-toolchain/` (~250 Mo, ignoré par git) ;
les lancements suivants réutilisent ce cache. Le résultat est `simulator/GrvEP.exe` — un seul
fichier à copier sur une machine Windows et à double-cliquer, sans installation.

Un exécutable déjà compilé est joint aux [Releases](https://github.com/clement-chupin/SynthBox/releases) (`GRV-mini.exe`).

La « carte SD » simulée pointe vers le vrai dossier Musique de l'utilisateur Windows (résolu
via l'API `SHGetKnownFolderPath`, donc correct même si OneDrive redirige ce dossier ailleurs)
— mêmes fichiers/sous-dossiers qu'on y placerait sur Linux/Android dans `~/Music`.

Une fenêtre console s'ouvre à côté de l'appli et affiche en direct tous les messages de debug
(chargement SD, conversion d'images, erreurs `IMG:`/`WAV:`/`CACHE:`/etc.) — pratique pour
diagnostiquer un souci de lecture de fichier ; fermer cette fenêtre ferme aussi l'appli.

La lecture de fichiers `.mp3` fonctionne aussi sous Windows (décodeur `minimp3` embarqué
directement dans l'exécutable, aucune installation requise) — voir
[simulator/sim_mp3dec.cpp](simulator/sim_mp3dec.cpp).

## Build et installation de l'APK Android

L'APK embarque directement le simulateur (SDL2 + C++, sans WebView) : `libmain.so` contient
le firmware complet (SDL2 + moteur audio + rendu U8g2), avec l'habillage du GRV-mini en portrait. Les touches, le
joystick, les potards et les encodeurs sont pilotés au tactile ; le micro et les musiques du téléphone servent d'entrée et
de carte SD.

Un APK déjà compilé est joint aux [Releases](https://github.com/clement-chupin/SynthBox/releases) (`GRV-mini.apk`) — le
copier sur le téléphone, autoriser les sources inconnues, puis l'ouvrir (ou `adb install -r GRV-mini.apk`).

Pour le (re)compiler soi-même :

```bash
# Première fois seulement : télécharge JDK 21, NDK 26.1 et les sources SDL2
cd android-native
./setup_android.sh
cd ..

# Build (debug, signé avec la clé de debug — installable directement)
./build_native_apk.sh

# Build + installation directe via adb (téléphone branché en USB)
./build_native_apk.sh --install

# Build release (non signé)
./build_native_apk.sh --release
```

L'APK compilé se trouve dans `android-native/app/build/outputs/apk/debug/app-debug.apk`
(ou `release/app-release-unsigned.apk`). Voir [android-native/README.md](android-native/README.md)
pour le détail de l'architecture.

## Licence

[CC BY-NC-SA 4.0](LICENSES/CC-BY-NC-SA-4.0.txt) avec deux permissions en plus, voir [LICENSE](LICENSE) : jouer,
enseigner, animer des ateliers et se produire avec l'instrument, même rémunéré ; vendre un produit qui reprend le
projet si tout ce produit est ouvert (code complet et plans publiés sous une licence libre). Les éléments de tiers
gardent leur licence : [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
