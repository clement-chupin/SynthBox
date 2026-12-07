# Les thèmes graphiques (écran couleur de la carte à 20 touches)

Un **thème**, c'est toute l'interface :
- ses couleurs ;
- son fond ;
- **l'organisation des menus**, c'est-à-dire les onglets et les modes rangés dedans ;
- **le nombre de colonnes** de la grille ;
- **la façon de naviguer** ;
- **ses propres sprites**.

On le choisit dans **PARAMETRES > THEME** (JX ou K1 ; B4 : MINIMALISTE).

Neuf navigations sont intégrées :

| Navigation | À l'écran | Pour se déplacer |
|---|---|---|
| **MINIMALISTE** | les menus en pages de cases | joystick / encodeur B dans la grille |
| **STANDARD** | la carte du monde : îles, village, petit héros | le joystick vers une île ; dans l'île, les maisons |
| **INDUSTRIEL** | un panneau de machine : écran LCD, touches à LED | comme MINIMALISTE |
| **LISTE** | une colonne de grandes lignes (icône, nom) | haut / bas ; droite entre, gauche revient |
| **CARROUSEL** | le mode choisi en grand, ses voisins de chaque côté | gauche / droite tournent (en boucle) ; bas entre, haut revient |
| **DONJON** | des salles reliées par des couloirs ; dans une salle, les modes sont des coffres | la direction choisit la salle ; dans la salle, la grille des coffres |
| **PLATEFORME** | des niveaux sur une route ; dans un niveau qui défile, un tuyau et un bloc « ? » par mode | droite / bas : niveau suivant ; dans le niveau, gauche / droite |
| **ESPACE** | des planètes autour d'une station, un vaisseau ; sur une planète, les modes sont des lunes en orbite | la direction choisit la planète ; gauche / droite font tourner les lunes |
| **PLATEAU** | un jeu de l'oie, un pion ; dans une case, une ligne de métro dont les stations sont les modes | droite / bas : case suivante ; dans la ligne, gauche / droite |

Dans toutes les navigations, **l'encodeur B poussé** (ou le clic) entre et ouvre. **B1** revient. L'encodeur B tourné passe au mode suivant.

Un thème de la carte SD (`/THEMES/NOM/`) choisit l'une de ces navigations et peut tout changer par-dessus. L'exemple complet est
`chateau/` : le donjon, quatre onglets à soi, une grille de quatre colonnes, un chevalier, des coffres et un blason.


## Dessiner son propre thème

1. **Copier le dossier `modele/`** (ou `chateau/`, plus complet) et le renommer, par exemple `docs/themes/montheme/`.

2. **`theme.txt`** contient une ligne `CLE=valeur` par réglage. Une ligne qui commence par `#` est un commentaire.
   - `NAME=MONTHEME` : le nom du thème, 12 caractères au plus.
   - `NAV=` : la navigation. C'est un des noms du tableau ci-dessus : `DONJON`, `PLATEFORME`, `ESPACE`, `PLATEAU`, `LISTE`,
     `CARROUSEL`, `STANDARD`, `INDUSTRIEL` ou `MINIMALISTE`. Sans cette ligne, c'est MINIMALISTE.
   - `COLONNES=2`, `3` ou `4` : le nombre de cases par rangée. Il compte dans MINIMALISTE, STANDARD, INDUSTRIEL et DONJON. La valeur
     par défaut est 3.
   - `ONGLET=NOM:MODE,MODE,...` : une ligne par onglet, 8 au plus, dans l'ordre. Le premier `ONGLET` remplace tous les onglets
     d'usine. L'onglet des modes récents reste toujours le premier.
     - Le nom de l'onglet fait 9 caractères au plus.
     - Les modes s'écrivent comme à l'écran : `FM1 FM2 303S I303 RACK OMNI DRUMS METAL MACHN TRIG ALEA SIREN EUCLI GEST2 SAMPS MASTR
       SAMPL STONE GRANU SLICER DJ MICRO LOOP DUO BREAK NOOB LIFE SWRM GEN EXP EXP2 EXP3 MOD PARAM LOAD INPUT NOISE LIGHT LPLY BATT
       DIAG ANIM MEDIA LANIM PURGE USB IMPRT MIDI`.
     - Un même mode peut être dans plusieurs onglets.
     - Un nom inconnu est ignoré.
     - Un mode qui n'est dans aucun onglet n'est plus dans le menu. Le garder dans un onglet `ATELIER` ou `AUTRE` évite d'en perdre un.
   - **Les couleurs** : les 16 couleurs, en `RRGGBB` (`BLACK=000000`, `RED=FF3355`...). Chaque nom correspond à un rôle utilisé
     partout :
     - `BLACK` : le fond des écrans ;
     - `WHITE` : le texte ;
     - `ORANGE`, `CYAN`... : les couleurs des modes, des onglets et des cases ;
     - `RED`, `YELLOW`, `GREEN`, `BLUE` : les potards K1-K4 à l'écran.

     `palette.png` montre les couleurs standard avec leur nom. Une couleur absente garde sa valeur standard.

3. **Le fond** (facultatif) : `fond.png`, 128 x 160 pixels, l'écran entier.
   - Les lignes 0-7 sont l'en-tête (le nom du mode), en orange dans le modèle.
   - Les lignes 8-127 sont l'écran du mode, en cyan.
   - Les lignes 128-159 sont le bandeau du bas (BPM, boutons B1-B3), en violet.
   - La grille grise marque les tuiles de 8 x 8 pixels. Chaque tuile n'a que deux couleurs de texte : un détail plus fin que 8 pixels
     ne se voit que sur le fond.

   Un pixel **transparent**, ou magenta `FF00FF`, veut dire pas de fond (le noir de l'écran). Chaque autre pixel prend la plus proche
   des 16 couleurs du thème. Le fond se voit sous les écrans des modes. Les menus des jeux dessinent leur propre décor par-dessus.

4. **Les sprites** (facultatif) : un dossier `sprites/` avec **un PNG par sprite**.
   - Le nom du fichier est le rôle du sprite (tableau ci-dessous), en minuscules, 15 caractères au plus : `heros.png`,
     `mode_fm1.png`, `coffre.png`...
   - Un sprite fait 64 x 64 pixels au plus.
   - La transparence s'obtient avec un alpha < 128 ou le magenta `FF00FF`.
   - Chaque pixel prend la plus proche des 16 couleurs du thème : dessiner avec ces couleurs donne exactement ce qu'on voit.
   - Tous les sprites ensemble font 48 Ko au plus. Un sprite de 16 x 16 pèse 128 octets : il y a de la place pour des centaines.

   **Un sprite absent est dessiné comme d'habitude.** On peut donc n'en remplacer que quelques-uns.

5. **Construire** : `python3 tools/theme_build.py docs/themes/montheme`. Il faut Pillow : `sudo apt install python3-pil` ou
   `pip install pillow`. Le résultat est dans `build/themes/MONTHEME/` : `theme.txt`, `fond.bin` (10 Ko) et `sprites.bin`. L'outil
   donne la liste des sprites trouvés.

6. **Sur la carte SD** : copier ce dossier dans `/THEMES/` de la carte, par exemple `/THEMES/MONTHEME/theme.txt`. Deux façons de faire :
   - à la main, avec un lecteur de carte ;
   - le synthé branché en USB (le port série), avec
     `~/.platformio/penv/bin/python tools/sd_push.py build/themes/MONTHEME /THEMES/MONTHEME`, qui relit et vérifie chaque fichier.

   Le thème apparaît dans PARAMETRES > THEME à l'entrée suivante dans PARAMETRES (16 thèmes au plus). Déjà installés : NEON,
   PHOSPHORE, MODELE. Les sources sont dans ce dossier.


## Les noms des sprites

| Nom | Où | Taille conseillée |
|---|---|---|
| `heros`, `heros_pas` | le personnage debout / en train de marcher. Il regarde à droite et est retourné pour la gauche, sauf si `heros_gauche` / `heros_pas_gauche` existent. Ses pieds sont en bas au centre. | 7-12 x 11-16 |
| `mode_<nom>` | l'icône d'un mode partout : `mode_fm1`, `mode_drums`, `mode_metal`... (le nom à l'écran, en minuscules) | 11-16 x 9-16 |
| `onglet_<nom>` ou `onglet_<numéro>` | le logo d'un onglet : `onglet_synth`, `onglet_rythmes`... (son nom en minuscules), ou `onglet_0` pour les récents, `onglet_1`... | 16-18 x 16-18 |
| `ile` | STANDARD : une île de la carte (centrée) | 32 x 32 |
| `maison`, `maison_ouverte` | STANDARD : une maison (ses pieds = le bas de la maison) ; `_ouverte` = la maison choisie | 30 x 22 |
| `salle`, `salle_ouverte` | DONJON : une salle de la carte (centrée) | selon le nombre d'onglets |
| `coffre`, `coffre_ouvert` | DONJON : un coffre (son bas au sol) ; `_ouvert` = le coffre choisi | 22 x 14-18 |
| `niveau`, `niveau_ouvert` | PLATEFORME : un niveau sur la route (son bas sur la route) | 12-16 |
| `tuyau`, `tuyau_ouvert` | PLATEFORME : le tuyau d'un mode (son bas au sol) | 20 x 20 |
| `bloc`, `bloc_ouvert` | PLATEFORME : le bloc au-dessus du tuyau (coin en haut à gauche) | 18 x 18 |
| `sol` | PLATEFORME : une brique du sol, répétée | 16 x 24 |
| `nuage` | PLATEFORME : un nuage (centré) | 14-24 |
| `vaisseau` (`vaisseau_pas`, `vaisseau_gauche`) | ESPACE : le vaisseau, à la place du héros | 10-14 |
| `station` | ESPACE : la station au centre (l'onglet des récents) | 24 x 24 |
| `planete`, `planete_ouverte` | ESPACE : une planète de la carte | 16-24 |
| `planete_grande` | ESPACE : la planète vue de près, au centre | 36 x 36 |
| `lune`, `lune_ouverte` | ESPACE : la lune d'un mode | 10-18 |
| `pion` (`pion_pas`) | PLATEAU : le pion, à la place du héros | 9 x 14 |
| `case`, `case_ouverte` | PLATEAU : une case du jeu de l'oie (centrée) | 36 x 28 |
| `arret`, `station_ouverte` | PLATEAU : une station de la ligne de métro / la station choisie | 12-16 |
| `train` | PLATEAU : la rame (centrée sur la ligne) | 26 x 11 |

Un sprite « `_ouvert` / `_ouverte` » absent : c'est le sprite simple qui sert, l'élément choisi étant alors marqué autrement.

## Un thème dans la mémoire du synthé (sans carte SD)

Un thème léger (10 Ko avec son fond) peut être intégré au firmware :
1. `python3 tools/theme_build.py docs/themes/montheme --flash` écrit `include/themes/MONTHEME.h`.
2. L'ajouter à `kBuiltinThemes[]`, dans le bloc « THEMES » de `src/main.cpp`, comme INDUSTRIEL.
3. Recompiler.

Ce thème intégré ne garde que ses couleurs et son fond. Ses onglets, sa navigation et ses sprites ont besoin de la carte SD.

## Format (pour les curieux)

**`fond.bin`**
- 128 x 160 pixels, 4 bits par pixel, deux pixels par octet (x pair : les 4 bits bas).
- 0 = pas de fond.
- 1..15 = les couleurs, dans l'ordre BLACK WHITE GREY DARK RED ORANGE YELLOW LIME GREEN TEAL CYAN BLUE VIOLET PINK SAND.

**`sprites.bin`**
- En-tête : `GSP1`, le nombre de sprites (16 bits), puis 2 octets à 0.
- Pour chaque sprite, une entrée : son nom sur 16 octets, sa largeur, sa hauteur, 2 octets à 0, puis la position de ses pixels (32 bits).
- Ensuite les pixels : 4 bits chacun, ligne par ligne, 0 = transparent, 1..15 = les couleurs ci-dessus.
