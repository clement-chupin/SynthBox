# 00 — Projets open source comparables

Liste établie le 2026-10-29 de mémoire (pas de recherche web dans cette session). Vérifier les liens
et l'état actuel de chaque projet avant de s'en inspirer, ainsi que la licence avant de reprendre
du code.

## Grooveboxes / instruments complets à firmware ouvert

| Projet | Matériel | Ce qu'il fait mieux / ce qu'on peut en tirer |
|---|---|---|
| **Synthstrom Deluge — Community Firmware** (`github.com/SynthstromAudible/DelugeFirmware`) | Grille 16×8 + OLED, MCU ARM | Référence absolue « séquenceur sur grille » : song mode, arrangement, automation par pas, sauvegarde XML des kits/synthés/songs sur SD. Modèle pour **03** (format de projet lisible) et **09** (song mode, p-locks). |
| **Plinky** (`github.com/plinkysynth/plinky_public`) | Synthé tactile 8×8, STM32 | Banques de presets + « patterns » sauvegardés en flash, enregistrement de motion (latch du geste). Idée pour **09** (motion recording) et **03**. |
| **MothOS / MothSynth** (`github.com/MothSynths/MothOS`) | ESP32, clavier 4×4 | Déjà porté en partie (MODE_CRUNCH). Workflow « enregistrement live sans pas-à-pas ». |
| **Zeptocore / Ectocore** (`github.com/schollz/_core`) | RP2040, carte SD | Sample-player de breaks avec effets de manipulation (retrig, tape stop, jump) et **pré-traitement des samples côté PC** (outil web). Idée pour **12** (outil de cuisson `.smp` côté PC). |
| **LMN-3** (`github.com/FundamentalFrequency/LMN-3-DAW`) | Raspberry Pi + Tracktion Engine | Inspiré de l'OP-1, montre une UX « tape/pistes » complète avec peu de contrôles. Inspiration pour **09**. |
| **Zynthian** (`github.com/zynthian`) | Raspberry Pi | Synthés multiples, chaînes d'effets, sauvegarde de « snapshots » complets, MIDI riche. Modèle pour **07** et pour les snapshots de **03**. |
| **monome norns** (`github.com/monome/norns`) | Pi CM, OLED 128×64, 3 boutons, 3 encodeurs | Contraintes d'UI très proches des nôtres (petit OLED, peu de contrôles). Une **API de script par mode** (`init/key/enc/redraw`) : exactement l'interface proposée en **05**. Système `params` unifié (sauvegarde, MIDI learn, PSET). |
| **Critter & Guitari Organelle** (`github.com/critterandguitari`) | OLED + 4 pots + clavier | Chaque patch est un dossier autonome (Pure Data) avec son UI : modèle de modularité pour **05**. |
| **MicroDexed / MicroDexed-touch** (Codeberg) | Teensy 4 | Moteur DX7 + séquenceur + gestion de banques `.syx` sur SD. Utile pour **08** (chargement de banques DX7 avec `T_DX7`). |
| **MiniDexed** (`github.com/probonopd/MiniDexed`) | Raspberry Pi bare-metal | 8 instances DX7, gestion MIDI par canal, config texte sur SD (`minidexed.ini`). Idée pour **07** et **03**. |
| **Sonic Potions LXR** (`github.com/SonicPotions/LXR`) | Drum machine à 2 MCU | Synthèse de batterie paramétrique + séquenceur avec p-locks, sauvegarde de kits/patterns. Pour **09** et pour les modes DRUMS2/3. |
| **Mutable Instruments** (`github.com/pichenettes/eurorack`) | Modules Eurorack STM32 | Déjà partiellement vendorisé (`engine/mi/` : Plaits, Braids). Reste à exploiter : **08**. Code de référence de qualité pour les filtres/oscillateurs anti-aliasés. |

## Frameworks / moteurs audio embarqués

| Projet | Intérêt pour nous |
|---|---|
| **AMY** (`github.com/shorepine/amy`) + **Tulip CC** (`github.com/shorepine/tulipcc`) | Notre moteur historique. Tulip montre une API Python/REPL au-dessus d'AMY. Garder un œil sur les correctifs amont tant qu'AMY n'est pas retiré (**02**). |
| **Electro-Smith Daisy** (`libDaisy`, `DaisySP`) | Bibliothèque DSP embarquée bien testée (filtres, effets, reverb). Source d'algorithmes de remplacement pour **11** (limiteur) et les FX. |
| **marcel-licence ML_SynthTools** (`github.com/marcel-licence`) | Synthés et effets pour **ESP32/ESP32-S3** (même puce) : optimisations I2S/PSRAM concrètes, utiles pour **06**. |
| **Mozzi** (`github.com/sensorium/Mozzi`) | Synthèse sur petits MCU. Moins puissant, mais bonne documentation sur le contrôle à taux réduit (« control rate »). |
| **Bela** (`github.com/BelaPlatform`) | Plateforme audio à faible latence. Leur outillage de test et de profilage CPU par bloc est un bon modèle pour **04**. |
| **logue SDK** (Korg, `github.com/korginc/logue-sdk`) | API ouverte d'oscillateurs/effets utilisateurs (NTS-1, minilogue xd) : modèle d'interface stable « oscillateur chargeable », pour **08**. |

## Ce qui ressort de la comparaison

1. **Tous les projets matures sauvegardent l'état sur support persistant** (SD/flash), dans un format
   simple et versionné. C'est notre plus gros manque fonctionnel → **03**.
2. **Tous ont une forme d'interface par mode/patch/script** (norns, Organelle, Deluge) plutôt qu'un
   fichier monolithique → **05**.
3. **MIDI clock in/out** est considéré comme indispensable sur une groovebox → **07**.
4. Les instruments à grille (Deluge, Plinky, LXR) ont tous **chaînage de patterns + automation par
   pas** → **09**.
5. Les projets ESP32/RP2040 mesurent et documentent leur budget RAM/CPU par fonctionnalité → **06**.
