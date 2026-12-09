---
title: "GrvEP — Guide d'utilisation"
subtitle: "Boîte à rythmes / synthétiseur portable"
author: "GrvEP"
date: \today
geometry: margin=2.2cm
toc: true
toc-depth: 2
colorlinks: true
---

<!--
  Ce document est écrit pour être lu tel quel en Markdown, mais aussi converti en PDF
  proprement, par exemple avec pandoc :

      pandoc docs/GUIDE_UTILISATEUR.md -o GrvEP-guide.pdf \
             --toc --number-sections -V geometry:margin=2.2cm

  Le bloc YAML ci-dessus fournit déjà titre/sous-titre/page de garde/table des matières
  à pandoc ; les options en ligne de commande ne sont utiles que si vous préférez ne pas
  toucher au fichier.
-->

# Bienvenue

GrvEP est une boîte à rythmes / synthétiseur portable construite autour d'un ESP32-S3 :
séquenceurs, synthés (soustractif, FM, wavetable, TB-303, granulaire…), lecteur de
samples SD, écran OLED, clavier de 32 touches, joystick, 7 potentiomètres et LEDs
adressables pour le retour visuel en temps réel.

Le même firmware tourne sur trois cibles : la carte ESP32-S3 réelle, un simulateur
desktop (Linux/Windows) et une application Android — tout ce que ce guide décrit
s'applique aux trois de la même façon, seule l'interaction physique change (vraies
touches/pots vs. clavier+souris vs. tactile).

Ce guide couvre les contrôles physiques, la navigation dans les menus, les concepts
communs à tous les modes (gammes, enveloppes, effets), un panorama des familles de
modes, puis un zoom détaillé sur les **modes expérimentaux génératifs**.

\newpage

# Le nouveau synthé : 20 touches (depuis le 29/11/2026)

Le logiciel tourne désormais sur le second prototype : 16 touches (4×4) et une rangée de 4 touches de fonction, un écran couleur de
128 × 160, 8 potentiomètres à butée avec une LED chacun, 2 encodeurs à crans et 4 boutons. L'ancienne version à 32 touches est
conservée à part (SynthBox_32). Ce qui change :

| Contrôle | Rôle |
|---|---|
| **F1, F2, F3, F4** | Les quatre boutons d'avant (B1-B4), dans cet ordre : **F1** = lecture / pause (tenu : le menu), **F2** = enregistrement (ou la 2e action du mode), **F3** = effets, **F4** = motif / octave / réglage spécial. Leur LED a la couleur de leur rôle. |
| **PLAY** | **L'enregistrement d'automation** (depuis le 3/12/2026, plus bas) ; la lecture est F1, le menu le poussoir de l'encodeur A (ou F1 tenu). |
| **B1, B2, B3** | Les boutons du mode en cours ; la bande du bas de l'écran dit ce que chacun fait. Dans les séquenceurs (DRUMS, TRIG, ALEA, SAMPS, SIREN) : **B1** = les pas 1-8 / 9-16, **B2** = les 2 rangées du bas : les drums (ou pads, parties) ou leur 2e fonction (altérations, mutes, dés, pads 9-16), **B3** (DRUMS) = la page de 16 pas d'un long motif. Dans les autres modes à touches : **B1** = l'autre moitié des 32 touches de l'ancien synthé. |
| **Encodeurs** | **A** tourné = **le tempo** (1 BPM par cran, même en tournant vite) ; **poussé = le menu** (l'ouvre ; dedans : retour aux onglets, puis le referme). **B** tourné = **le pattern** du mode (DRUMS, TRIG, ALEA, SIREN, 303S, SAMPS ; en lecture, il change à la fin de la mesure), dans les autres modes sa page / sa sélection (l'ancien P2) ; **poussé = « SUPPRIMER PAT X »** : poussé une 2e fois, le pattern est effacé ; n'importe quelle autre touche, un bouton, l'encodeur A ou tourner B retire le message sans rien effacer. Dans un mode sans pattern, B poussé = l'action du mode (l'ancien clic du joystick). **FM1 / FM2** : B tourné = **l'instrument**, poussé = la catégorie suivante ; **B1 / B2** = le pattern précédent / suivant (en lecture, à la fin de la mesure), **B3** = « SUPPRIMER PAT X » (B3 encore : effacé ; une autre touche : annulé). Dans le menu : B tourné se déplace, poussé valide. |
| **Les 16 touches** | Dans les séquenceurs : en haut 8 pas du drum choisi, en bas les 8 drums (les toucher les joue et les choisit). Dans les autres modes, la moitié de l'ancienne grille (B1 : l'autre). |
| **Les modes mélodiques** (FM1, FM2, LPLY, I303, RACK, SYNS) | Les touches sont en quartes, comme les cordes d'une basse : en bas à gauche la note la plus grave, un demi-ton vers la droite, une quarte (5 demi-tons) une rangée plus haut. 19 notes. |
| **INPUT** (onglet AUTRE) | Un mode de vérification : chaque contrôle par son nom et son état, en direct (touches, F1-F4, PLAY / B1-B3, encodeurs, joystick, potentiomètres). Le poussoir de l'encodeur A pour en sortir. |
| **Les couleurs des potentiomètres** | Chaque potentiomètre a sa couleur, la même sur sa LED et à l'écran pour ce qu'il règle : **K1 rouge, K2 jaune, K3 vert, K4 bleu**, R1 cyan, R2 violet, R3 rose, VOLUME blanc. Dans FM1, la ligne rouge est celle de K1, la jaune celle de K2... L'écran les nomme K1-K4 (P4-P7 sur l'ancien synthé). |
| **VOLUME** | Le volume général, là où est le bouton. |
| **K1-K4** (= P4-P7) | Les paramètres du mode. Le potentiomètre n'agit qu'une fois **passé par la valeur actuelle** (rien ne saute) : tant qu'il ne l'a pas rattrapée, sa LED est faible ; ensuite elle brille selon la valeur. Changer de pad, de partie ou de mode peut le « lâcher » : il suffit de le ramener sur la nouvelle valeur. |
| **R1** (LED cyan) | Le filtre DJ, dans tous les modes : à gauche un passe-bas, au centre rien, à droite un passe-haut. |
| **R2** (LED violette) | La réverbe, dans tous les modes : à 0 elle est coupée. |
| **R3** (LED rose) | Le delay, dans tous les modes : à 0 il est coupé. |
| **Encodeurs A / B** | A : le tempo et le menu ; B : le pattern (ou la page) et sa suppression. |
| **VU-mètre** | Le niveau de sortie. |
| **DUO** (onglet SAMPL) | Une table de mixage pour deux appareils branchés : voir « DUO » plus bas. |
| **LOOP** (onglet SAMPL) | Un looper : on branche une guitare, on joue, on boucle ce qu'on vient de jouer et on ajoute des couches : voir « LOOP » plus bas. |
| **MACHINE** (onglet SEQNC, « MACHN ») | Des percussions synthétisées (analogiques, FM, physiques) : voir « MACHINE » plus bas. |
| **MOD** (onglet GENER) | Des effets modulés sur tout ce qui joue : voir « MOD » plus bas. |
| **METAL** (onglet SEQNC) | Des percussions métalliques FM sur 16 pads : voir « METAL » plus bas. |
| **MICRO** (onglet SAMPL) | L'entrée audio du synthé (micro / entrée ligne) et **16 samples, un par touche**. **F1** : écouter l'entrée ; **F3** : les effets (menu FX, punch), sur l'écoute comme sur les samples ; **F4** : l'entrée 1 ou 2. **Enregistrer** : **F2** arme REC, puis la touche choisie enregistre tant qu'elle est tenue (tapée brièvement : l'enregistrement continue jusqu'à F2 ou cette touche). Chaque prise est un fichier REC/MICnnn.wav de la carte SD ; les touches et leurs réglages sont retrouvés au retour dans le mode. **Jouer** : une touche tenue joue son sample. Une prise est **jouable dès la fin de l'enregistrement**, comme sur un sampler. **Manipuler** (page SAMPLE, la touche touchée en dernier) : **l'encodeur A** règle le début, **l'encodeur B** la fin, finement (tourné vite : 8 fois plus) ; l'écran **zoome** sur la portion jouée (plus elle est courte, plus le zoom est fort ; « x4 » = le zoom, la ligne du haut = où l'on est dans le sample). **B1** : le mode de lecture (normal, reverse, loop, loop reverse) ; **B2** : REC ; **B3** : supprimer le sample (une 2e fois B3 pour confirmer, n'importe quelle autre touche pour annuler ; le fichier est effacé de la carte). Les potentiomètres : **K1** le début, **K2** la longueur, **K3** la hauteur (±12 demi-tons), **K4** le mode. **Le poussoir de l'encodeur B** passe à la page ENTRÉE : **K1** le gain du micro, **K2** le volume d'écoute, **K3** le canal (gauche, droite, les deux), **K4** l'**anti-larsen** : un filtre qui coupe les aigus de l'écoute seulement (4 kHz au départ, de 800 Hz à OFF ; l'enregistrement n'est pas filtré). Une prise faible sonne aussi fort qu'une forte (remontée à -1 dB à la lecture). La barre en haut de l'écran montre le niveau d'entrée ; sur la page ENTRÉE et pendant un enregistrement, un **oscilloscope** montre le son qui arrive à l'entrée (la forme d'onde, calée pour rester immobile sur un son tenu). Le volume master règle aussi l'écoute. **Zoom défilant** : le joystick en haut / en bas zoome plus près (x2 à x16) ; la vue suit alors la tête de lecture pendant que la touche joue, sinon elle reste sur le bord (début ou fin) réglé en dernier, où les encodeurs règlent plus finement. |
| **L'écran couleur** | Chaque mode a sa couleur (son titre, les cases du menu, les maisons du menu JEU) ; le menu JEU est dessiné en couleur : la mer, les îles, les villages, le personnage ; dans DRUMS / TRIG, chaque partie a la sienne et le pas joué est en blanc. La bande du bas montre le tempo, la lecture et ce que font B1-B3. |

Le reste de ce guide décrit les modes avec l'ancienne grille de 32 touches : sur le nouveau synthé, les 16 touches en montrent la
moitié gauche (ou les 16 pas).

\newpage

# Les contrôles physiques (le premier synthé, 32 touches)

```
   ┌───┬───┬───┬───┐
   │B1 │B2 │B3 │B4 │        ┌────────────────────────┐
   └───┴───┴───┴───┘        │        Écran OLED       │
   ↑ boutons (haut-gauche)  │        128 × 128        │
                            └────────────────────────┘

   ┌───┬───┬───┬───┬───┬───┬───┬───┐
   │   │   │   │   │   │   │   │   │  ← rangée 3 (aiguës)
   ├───┼───┼───┼───┼───┼───┼───┼───┤
   │   │   │   │   │   │   │   │   │  ← rangée 2
   ├───┼───┼───┼───┼───┼───┼───┼───┤        32 touches
   │   │   │   │   │   │   │   │   │  ← rangée 1        (clavier / séquenceur /
   ├───┼───┼───┼───┼───┼───┼───┼───┤         sélecteur selon le mode)
   │   │   │   │   │   │   │   │   │  ← rangée 0 (graves)
   └───┴───┴───┴───┴───┴───┴───┴───┘

     (P1)              (●)              (P3)   (P4)(P5)(P6)(P7)
    Volume          Joystick            BPM     paramètres du mode
```

| Contrôle | Rôle |
|---|---|
| **Grille 4×8** | 32 touches jouables. Selon le mode : clavier musical, grille de séquenceur, sélecteur de motifs (LIFE), points de spawn (SWARM)… |
| **4 boutons (B1-B4)** | Placés physiquement en haut à gauche, à côté de l'écran OLED (électriquement câblés sur la même matrice de touches, rangée 4 / colonnes 4-7 — transparent pour l'utilisateur). Même rôle dans tous les modes (depuis le 18/11/2026) : **B1** lecture, **B2** enregistrement (ou la 2e action du mode), **B3** effets, **B4** motif / octave / réglage spécial ; **B1 tenu** = le menu principal. Voir « Les boutons et le joystick ». |
| **Joystick + clic** | Seul, il joue sur le son (pitch bend, filtre, swing, position dans le sample selon le mode) ; avec un bouton tenu (B4 le plus souvent), il navigue (motifs, curseur...). Le clic valide / sélectionne. |
| **P1 (Volume)** | Dans le menu principal : le volume général. Dans un mode qui a sa piste dans MASTER (DRUMS, EUCLI, 303S, I303, FM1, FM2, SAMPS et les modes de samples, RACK, SIREN, NOOB) : le volume de cette piste, le même que la ligne de MASTER ; ce que les autres séquenceurs jouent derrière garde son niveau, et la piste garde le sien dans tous les modes. Dans les autres modes : le volume de ce mode. |
| **P3 (BPM)** | Toujours le tempo, quel que soit le mode. |
| **P2, P4, P5, P6, P7** | Contextuels — leur rôle change selon le mode actif ; le menu et l'écran OLED en rappellent l'usage courant. |
| **LEDs sous les touches** | Retour visuel synchronisé avec l'état du mode (touche active, séquenceur en cours, hauteur de note par teinte…). |

\newpage

# FM1 : 128 instruments des firmwares du FM-1, des kits de samples, et 4 motifs de 16 à 128 pas

Le mode **FM1** (onglet SYNTH, le premier) réunit les instruments de firmwares écrits pour le clavier M-VAVE FM-1 :
les 37 sons d'usine de [Felucca](https://github.com/hugelton/Felucca) (ses six moteurs, leur vrai code),
les 16 presets du pack Virtual Analog de [Baud Girl](https://baudgirl.com/) (dont ACID 303, sur le moteur VA
de GrvEP écrit d'après son manuel) et 75 sons de GrvEP sur ces mêmes moteurs : 128 instruments en 8
catégories de 16 — BASS, LEAD, KEYS, PAD, ORGUE, PLUCK, ENSEMBLE (cordes, cuivres, vents, chœurs) et FX. Tous
sont réglés au même volume (un accord ne sature pas). Les sons de SYNTH, PRSET et PKMN (retirés) s'y retrouvent.

Les instruments jouent des accords, sauf ceux marqués **GLIDE** à droite de leur nom (ACID, ACID 303, REESE,
SYNC BASS et les leads SAW LEAD, RAVE, SYNC LEAD, SQUARE LEAD, PULSE LD, WAVE LEAD, STEP LEAD) : une seule
note à la fois, qui **glisse** vers la suivante, qu'on tienne la précédente ou qu'elle sonne encore ; dans le
motif, une note qui déborde sur la suivante glisse aussi (comme une 303). Une glissade ne vaut que pour une note :
en jouant A, B puis C, A glisse sur B et C repart comme une nouvelle note (son attaque), puis D glisse à nouveau
depuis C.

Après les 128 vient une 9e catégorie, **KITS** : chaque touche joue un son différent.
- **DRUM KIT**, **PERC KIT**, **FX KIT** : générés à partir des batteries du synthé (grosses caisses, caisses
  claires, charleys, toms, congas, claves, cloches, et pour le kit FX des sons poussés à l'extrême : chutes
  graves, bips, bruits, gongs). **P4** les accorde (TUNE), **P5** allonge ou raccourcit (DECAY).
- **Un kit par dossier de la carte SD** (sous `/sample`, ou la racine sans lui) : ses fichiers, par ordre
  alphabétique, sur les touches de gauche à droite en partant du haut (32 au plus). Les sons de SAMPL sont
  remis en place en quittant FM1.
- **Choisir sa banque** : sur un kit, **B4** (l'octave des synthés) ouvre les dossiers de la carte SD. Le
  joystick haut / bas choisit un dossier, **droite** l'ouvre, **gauche** remonte, **B4** prend le dossier surligné
  comme banque (sur « .. » : le dossier affiché), **B2** annule. Le dossier choisi rejoint les kits.

| Contrôle | Rôle |
|---|---|
| **P2** | L'instrument (tous à la suite) |
| **Clic du joystick** | Quitte FM1 (retour au menu) |
| **Joystick seul, une note tenue** | Gauche / droite : pitch bend (±2 demi-tons) ; haut / bas : ouvre / ferme le filtre (les moteurs qui en ont un) |
| **Joystick seul, aucune touche tenue** | **Navigation** : gauche / droite = le **curseur** d'un pas (tenu : il défile), la page affichée suit le curseur ; haut / bas = le motif suivant / précédent (en lecture : à la fin de la mesure) |
| **B4 tenu + joystick gauche / droite** | Le motif précédent / suivant (1 à 4) ; en lecture, il part à la fin de la mesure |
| **B2 tenu + joystick haut / bas** | Longueur du motif **x2** / **/2** (16, 32, 64, 128 pas) |
| **B2 tenu + joystick gauche / droite** | La page de 16 pas affichée (voir « Les motifs longs ») |
| **B4 tenu + joystick bas** | Efface le motif (après confirmation) |
| **P3** | Le tempo (BPM) |
| **P4-P7** | Les quatre réglages du moteur, comme sur le FM-1 (un kit : TUNE, DECAY) |
| **B1** | Lecture / arrêt du motif (tenu : le menu) |
| **B2** | Enregistrement on / off |
| **B3** | Effets (tenu : les effets « punch ») |
| **B4** | Octave (elle transpose aussi les motifs déjà enregistrés) ; sur un kit : choisir la banque (un dossier de la carte SD) |

**Effacer** demande confirmation : « Effacer PAT ? OK / ANNULER ». ANNULER est sélectionné ; le joystick à gauche
choisit OK, à droite ANNULER, le **clic** (ou B4) valide, un autre bouton annule.

**Le curseur, comme un piano roll** (depuis le 26/11/2026) : à l'arrêt, un cadre marque le pas du curseur (creux sur un
pas qui a des notes) ; le joystick seul à gauche / droite le déplace d'un pas, en boucle sur la longueur du motif, et
la ligne du bas de l'écran donne le pas et ses notes (« PAS 17: A3 C4 »). En lecture, le pousser montre le curseur
(partant du pas qui joue) ; le pas qui joue est alors souligné. **B2 tenu + joystick** saute d'une page à l'autre.

**Enregistrer à l'arrêt** : avec REC activé et la lecture arrêtée, chaque note jouée s'enregistre sur le pas du
curseur et le curseur passe au pas suivant (les touches tenues ensemble font un accord sur le même pas). Une note
que ce pas a déjà est **enlevée** (le curseur reste) : on revient sur une erreur avec le joystick et on rejoue la
même note. REC garde la place du curseur.

**Les motifs** : 4 motifs de 16 pas (doubles croches), jusqu'à 4 notes par pas. Le 1er est vide, les 2 à 4
commencent remplis (un arpège, les accords Am F G E, une basse, en la mineur comme ceux des autres séquenceurs) ;
ce qu'on enregistre ou efface reste quand on passe à un autre. Active l'enregistrement (B2), lance la
lecture (B1) et joue : chaque note se place sur le pas le plus proche, avec sa durée (le temps où la touche
est tenue). Le motif tourne en boucle ; tu peux continuer à jouer par-dessus. L'écran montre 16 pas (une page) et le
numéro du motif. Changer d'instrument garde les motifs : ils se rejouent avec le nouveau son (un kit les
rejoue touche par touche). En quittant le mode, le motif s'arrête.

**FM2** (depuis le 27/11/2026, onglet SEQNC, à côté de FM1) : le même mode sur une **2e piste**, avec son instrument,
ses motifs (8, comme FM1), ses longueurs, son curseur et son **octave** à lui. FM1 et FM2 jouent ensemble sur l'horloge
commune : une basse sur l'un, une mélodie sur l'autre. Le titre dit FM1 ou FM2. FM2 a d'usine l'E.PIANO et, sur son
motif 2, une mélodie qui va avec l'arpège du motif 2 de FM1. Les kits restent à FM1 (ils prennent les pads de
batterie et les touches de samples) : FM2 propose les 128 instruments. FM2 a sa ligne dans MASTER (volume, mute,
motif) ; GEST n'a que FM1.

## Les motifs longs (FM1 et DRUMS, depuis le 25/11/2026)

Une batterie de 16 pas sous une mélodie de 64 ou 128 : chaque motif a **sa propre longueur** et boucle dessus, sur
l'horloge commune. Le geste vient des machines qui le font bien (le « duplicate » d'Ableton, les pages des Elektron
et de l'Electribe), et il est le même dans les deux modes : **B2 tenu + le joystick**.

| Geste (B2 tenu) | Effet |
|---|---|
| **Joystick en haut** | **x2** : le motif double, sa 2e moitié est une **copie** de la 1re. On part d'une boucle de 16 pas, on double, puis on change la 2e moitié : la variation sans tout réécrire. |
| **Joystick en bas** | **/2** : le motif est deux fois plus court. Rien n'est perdu : la partie cachée revient au x2 suivant (au lieu d'une nouvelle copie). |
| **Joystick à droite** | La **page** suivante (16 pas chacune). En **SUIVI** (au départ, et à chaque changement de motif), l'écran et les touches montrent la page qui joue ; depuis SUIVI, le joystick va à la page voisine de celle affichée, et après la dernière il revient en SUIVI. FM1 : à gauche, la page précédente (dans DRUMS, à gauche reste l'annulation). |

- **FM1** : 16, 32, 64 ou 128 pas. Le **joystick seul**, sans aucune touche tenue, déplace le curseur pas à pas et la page suit (haut / bas : le motif) ; une note tenue, le joystick revient au son (bend, filtre). Sous les 16 pas de l'écran, une case par page : pleine, la page affichée ; un
  trait dessous, celle qui joue. En REC à l'arrêt, choisir une page y met le cadre d'enregistrement (la prochaine
  note va sur son 1er pas).
- **DRUMS** : jusqu'à 64 pas. Les cases des pages sont en haut à droite de l'écran (une de plus que le motif n'en
  utilise : pour aller plus loin). Le x2 et le /2 valent pour toutes les parties, en gardant leurs rapports (un
  charley sur 12 pas contre une caisse sur 16 devient 24 contre 32). **B4 tenu + un pas** d'une autre page donne
  un dernier pas au-delà de 16 (par exemple 17, sur la page 2). L'annulation (B2 + joystick à gauche) défait un
  x2 ou un /2.
- **Changer de motif en lecture** (B4, B4 + joystick, MASTER) attend **la fin de la mesure**, et le nouveau motif
  part de **son pas 1** : une phrase de 64 pas démarre toujours au début.

Les effets propres aux presets d'origine (réverbe, delay, distorsion) ne sont pas repris : on ajoute ceux de
GrvEP avec B3.

# RACK : construire son synthé module par module

RACK reprend le rack modulaire de la Ritual Machine. Un son est une suite de modules sur trois
lignes : **1** et **2** sont deux branches jouées par les mêmes notes, **M** traite leur somme
(delay, reverb...). Sur une ligne, une source (OC, l'oscillateur) s'ajoute au signal, un
traitement (FL le filtre, SA la saturation...) agit sur tout ce qui est à sa gauche. Un
modulateur (LF, EN, EG, VL, marqué `~`) agit sur un paramètre d'un autre module.

- **B4 tenu + joystick** : déplace le curseur (gauche / droite sur la ligne, haut / bas pour changer de
  ligne). La dernière case d'une ligne, **+**, sert à ajouter un module.
- **P4 à P7** : les paramètres du module sélectionné, 4 par page ; **B1** passe à la page suivante.
- **P2** : la cible d'un modulateur (le paramètre qu'il fait bouger).
- **B4** (appui court) : le menu des modules, rangés par famille (SOURCE, FILTRE, MODUL, EFFET) : le joystick
  gauche / droite change de famille, haut / bas choisit le module, B4 l'ajoute, B2 annule.
  La dernière famille, **PRESET** (aussi ouverte directement par un **clic du joystick**), remplace tout
  le rack par un rack d'usine, pour essayer
  vite une autre chaîne : DEMO, 4 MOTEURS, ACID (scie, filtre ladder résonant, saturation),
  SUPERSAW, PLUCK KARP, FM CLOCHE (un oscillateur qui module l'autre), 2 BRANCHES, PAD LFO,
  MODAL RES, RING PHASER, VOYELLES, CRUSH CAB. Les réglages généraux (voix, volume) restent
  les tiens. Un gros rack qui ne tient pas à côté du précédent passe une fraction de seconde par un rack vide
  avant de se charger ; s'il ne tient pas du tout, « PLEIN » s'affiche.
- **FM et STRINGS** (depuis le 24/11/2026) : les deux premiers choix de la famille PRESET changent de type de synthé.
  - **FM** : un synthé FM à 6 opérateurs façon DX7, avec ses 128 sons d'usine.
  - **STRINGS** : des voix fines pour les nappes et les grands accords.
  
  Les lignes 1 et 2 deviennent une seule case, le synthé ; la ligne M (les effets) joue toujours après lui. Avec la case
  synthé sélectionnée, **P4 à P7** la règlent, page par page avec **B1** :
  - **FM** : le son (P4 parcourt les 128), l'algorithme, le feedback, le nombre de voix ; puis le glide et le legato.
    Le bas de l'écran dessine l'algorithme.
  - **STRINGS** : l'onde, l'oscillateur, le désaccord, le mélange ; la largeur d'impulsion, le niveau, les voix (24 au plus) ;
    le passe-bas de chaque voix ; le filtre commun ; l'enveloppe. Le bas de l'écran dessine l'enveloppe.
  
  Choisir un rack d'usine ramène le rack modulaire, tel que tu l'avais laissé.
- **B2** : supprime le module sélectionné.
- **B3** : les FX, comme partout. Dans RACK, pendant que la grille FX est ouverte, le **joystick haut / bas**
  change l'octave du clavier.
- Le bas de l'écran dessine le module sélectionné (forme d'onde, courbe du filtre, enveloppe,
  écho du delay...) et sa modulation : `-> FL1 Cutoff` pour ce qu'un modulateur fait bouger,
  `<- LF1:Cut` pour ce qui module le module affiché.

Au départ : un oscillateur, un filtre, une saturation et un LFO sur la coupure du filtre. Pour
l'écho et la réverbération, les FX (B3) suffisent ; un delay ou une reverb dans le rack prennent
beaucoup de mémoire. Si la mémoire manque pour un module, il n'est pas ajouté (« PLEIN »).

# Jouer avec un ordinateur (FL Studio...) en MIDI

La groovebox branchée en USB est un périphérique MIDI (« GrvEP MIDI 1 »), dans les deux sens :

- **Notes** : les notes envoyées par l'ordinateur jouent le son du mode affiché (FM1, RACK, I303,
  OMNI...), à leur hauteur et leur vélocité. Dans FL Studio : Options > MIDI settings, activer
  « GrvEP MIDI 1 » en sortie, puis un MIDI Out sur ce port.
- **Synchronisation** : si l'ordinateur envoie son horloge MIDI (FL Studio : « Send master sync » sur ce
  port), la groovebox prend son tempo, et Play / Stop lancent et arrêtent le séquenceur du mode affiché
  (DRUMS, GROOVE...), calé sur l'ordinateur. Sans horloge de l'ordinateur, c'est la groovebox qui
  envoie la sienne (au tempo de P3) : FL Studio peut la suivre (MIDI settings : synchronisation sur
  l'entrée « GrvEP MIDI 1 »).
- Les touches s'allument sous les notes reçues, avec une couleur selon la vélocité : un arc-en-ciel, du rouge
  (jouée doucement) au violet (jouée fort). Une note absente de la grille (gamme, octave) n'allume rien.
- **FM1 / FM2** (depuis le 04/12/2026) : les notes reçues jouent l'instrument affiché (un kit aussi : la note 36 = sa 1re touche) ;
  dans l'autre sens, FM1 **envoie** ses touches (notes), ses potards K1-K4 (les CC des P4-P7 du mode MIDI : 74, 71, 91, 93 par
  défaut) et son joystick quand une touche est tenue (X = pitch bend, Y = CC 1, 64 au repos), sur le canal réglé dans le mode MIDI.
  Les notes reçues ne sont pas renvoyées (une boucle avec l'ordinateur).
- **Les prises jack MIDI** (HWV2) : l'entrée reçoit les notes, les CC et le pitch bend comme l'USB ; l'horloge et Start / Stop qui y
  arrivent ne sont pas suivis (l'appareil branché peut envoyer son horloge en permanence). La sortie jack n'envoie rien tant que
  sa broche n'est pas connue (l'USB envoie tout).
- Le mode MIDI garde son rôle propre (clavier MIDI) ; les notes reçues (USB ou jack) **allument la touche qui envoie cette note**,
  en couleur selon la vélocité (depuis le 04/12/2026 ; avant, une grille façon LaunchPad) ; **B0** y lance et arrête la
  lecture de l'ordinateur (commande MMC : FL Studio, Options > MIDI settings, entrée de la groovebox en
  « generic controller »). Le canal de sortie se règle dans sa configuration (B0 long).

# Naviguer dans les menus

Le menu principal est organisé en **6 onglets** :

- **RECNT** : les derniers modes ouverts, le plus récent en premier. La liste est gardée
  même après extinction. C'est le moyen le plus rapide de revenir à ses modes habituels.
- **SYNTH** : les synthés joués au clavier (FM1, OMNI, I303, RACK). SYNTH, PRSET et PKMN sont dans FM1 ;
  SERUM, MOD2, FELU et AMBNT se construisent dans RACK (retirés le 2026-11-13).
- **SAMPL** : tout ce qui joue des fichiers de la carte SD (SAMPL, STONE, GRANU, DJ, SLICER, BEAT ; BREAK est dans SLICER, B3).
- **GENER** : les modes génératifs et expérimentaux (NOOB, LIFE, SWRM, GEN, EXP, EXP2,
  EXP3).
- **SEQNC** : les séquenceurs pas-à-pas (DRUMS, GEST2, 303S, FM1, FM2, SAMPS, ALEA, TRIG, SIREN, METAL, GEST, EUCLI). FM1 y remplace SYNS ; depuis le 25 novembre, DRUMS est l'ancien TRIBE (la boîte à rythmes à la Electribe), qui a pris la place et le nom de la précédente.
- **AUTRE** : les **PARAMETRES** (en premier, voir plus bas), utilitaires et extras (LIGHT, animations, import SD, MIDI…).

**La batterie** (synthé à 20 touches, depuis le 08/12/2026) : dans tous les menus, en bas à droite de l'écran, une icône et son
pourcentage (vert, jaune sous 50 %, rouge sous 20 %, clignotante sous 10 %). Elle n'apparaît pas dans les modes. Le détail (tension) :
AUTRE > BATT.

Certains modes regroupent deux variantes sous une seule entrée :

- **NOOB** : le potard **P2** fait défiler tous les instruments du synthé, puis
  continue sur les sons « ambient » (nappes évolutives). Les réglages en cours (densité,
  gamme…) sont conservés quand on passe de l'un à l'autre.
- **OMNI**, en omnicorde : ses accords jouent les **instruments de FM1**, **en continu** tant qu'ils sont
  tenus (même un piano ne s'éteint pas), et la **bande de strum** (joystick haut / bas) joue **le même
  instrument**. **P2** choisit l'instrument (E.PIANO au départ), **P4** la durée des notes du strum (60 ms à
  1,2 s), **P6 / P7** les deux premiers réglages de l'instrument (souvent CUT / RES). La boîte à rythme continue
  quand on change d'instrument.
- **EUCLI** (anneaux euclidiens, à la place de GROOV) : 4 anneaux de batterie, chacun son nombre de pas (une
  colonne de touches par valeur), ses coups (P4-P7), sa rotation (B4 tenu + joystick) et son mode (50 %, doublé). Les
  anneaux par défaut sonnent dès Play (B1).

Le joystick navigue : axe X pour changer d'onglet (sur la barre d'onglets) ou de colonne
(dans la grille), axe Y pour descendre dans la grille ou remonter à la barre d'onglets ;
un clic sur un élément l'ouvre. Depuis un mode, **B1 tenu** (0,6 s) revient au menu principal, dans tous les
modes ; dans la plupart, le **clic du joystick** aussi.

Le menu se parcourt aussi sans joystick, avec les boutons :

- **B1** : remonte à la barre d'onglets (il ne referme pas le menu). Appui long depuis un mode :
  ouvre le menu.
- **B2** : entre dans l'onglet sélectionné, puis ouvre le mode sélectionné.
- **B3 / B4** : précédent / suivant — l'onglet sur la barre (on s'arrête au premier et au dernier,
  comme avec le joystick et P2), le mode dans la grille (en boucle).

Ou avec les touches de notes, allumées tant que le menu est ouvert : une **croix** à gauche
(haut / bas / gauche / droite, comme le joystick, et au centre une touche **bleue** pour entrer /
ouvrir), une touche **rouge** (retour, comme B1) et une **bleue** (entrer / ouvrir, comme B2) à droite.

Ou avec les potards : **P2** change d'onglet, **P3** parcourt les modes de l'onglet (dans le menu,
ils ne touchent ni au BPM ni au mode resté dessous).

On sort du menu en choisissant un mode.

## L'interface JEU : la carte du monde (depuis le 27/11/2026)

Dans **PARAMETRES**, la ligne **INTERFACE** passe de **CLASSIQUE** (le menu à onglets ci-dessus) à **JEU** : le menu
devient une **carte du monde**. Chaque onglet est une île avec son logo animé, reliée à la **MAISON** au centre par
des chemins :

| Île | Logo | Contenu |
|---|---|---|
| **MAISON** (au centre) | une maison | les derniers modes ouverts (l'onglet RECNT) |
| **SYNTHE** (en haut à gauche) | un clavier et sa sinusoïde | les synthés |
| **SAMPLES** (en haut à droite) | une forme d'onde qui respire | les modes de samples |
| **GENERATIF** (en bas à gauche) | un dé qui roule | les modes génératifs |
| **SEQUENCES** (en bas à droite) | des pas et leur tête de lecture | les séquenceurs |
| **ATELIER** (en bas) | un engrenage qui tourne | les paramètres et les utilitaires |

- **Le joystick** fait marcher le petit personnage vers l'île la plus proche dans cette direction ; le bandeau du
  haut donne son nom et son nombre de modes.
- **Le clic** (ou B2, ou le centre de la croix) **entre dans l'île** : un village dont chaque maison est un mode,
  avec son icône. Le personnage va de porte en porte au joystick, la cheminée de la maison choisie fume.
- **Le clic** ouvre le mode. **En haut** depuis la 1re rangée de maisons (ou **B1**) : retour à la carte.
- Un cercle s'ouvre à chaque changement de vue.
- P2, P3, B3 / B4 et la croix des touches marchent comme dans le menu classique.

## NOISE — tester l'écran (depuis le 3/12/2026)

Dans l'onglet AUTRE. Un bruit coloré sur **tout l'écran** (128 x 160, sans la bande du bas), pour voir ce que l'écran sait afficher ; il ne fait
aucun son. **Les touches et les potards s'allument aux couleurs de l'écran** : chaque touche celle de sa part de l'image (la grille 4 x 4 posée
sur l'écran), chaque potard celle d'une zone proche de sa place (plus faible tant qu'il n'a pas rattrapé sa valeur).

| Contrôle | Effet |
|---|---|
| **K1** | La taille du grain : 1, 2, 3, 4, 6, 8, 12, 16 pixels |
| **K2** | La palette : ARC-EN-CIEL, FEU, OCEAN, FORET, GRIS, RVB, NEON, NOIR/BLANC |
| **K3** | La forme : CARRES, DISQUES, LOSANGES, LIGNES H, LIGNES V (au hasard) ; PLASMA, NUAGE, ANNEAUX (des dégradés tramés dans la palette) |
| **K4** | La vitesse d'évolution (0 : arrêté) |
| **Rangées 1-2** | Les 8 formes ; **rangées 3-4** : les 8 palettes |
| **B1** | Les lignes d'info : en haut les réglages, en bas les **images par seconde** reçues par l'écran et la part de ses tuiles envoyées à chaque image |
| **B2 / B3** | Un nouveau tirage / figé |

L'écran a 16 couleurs à la fois (la palette du thème) : les dégradés passent par une trame entre deux couleurs voisines.

## PARAMETRES — les réglages généraux (depuis le 27/11/2026)

Dans l'onglet AUTRE (l'ATELIER de la carte). Huit cartes, chacune avec son icône animée (cinq à la fois : la liste défile) :

| Carte | Valeurs | Quand |
|---|---|---|
| **BPM PAR DEFAUT** | 40 à 300 (100 d'usine) | au démarrage ; **B2** l'applique tout de suite |
| **VOLUME PAR DEFAUT** | 0 à 200 %, par pas de 5 (100 % d'usine, le niveau habituel) | au démarrage ; **B2** l'applique tout de suite |
| **QUALITE AUDIO** | **ECO** / **NORMAL** / **HAUTE** | une seconde après (la fréquence change) |
| **THEME** | Tout l'aspect de l'interface, menus compris : **MINIMALISTE** (les menus en pages de cases, sobres, comme à l'origine), **STANDARD** (la carte du monde, façon jeu vidéo), **INDUSTRIEL** (un panneau de machine : écran LCD ambre, touches à LED, acier brossé, en-têtes en étiquette, tempo en 7 segments, messages sur des plaques rivetées), puis les thèmes de la carte SD (dossier `/THEMES` : leurs couleurs et leur fond sur le thème qu'ils indiquent comme base). Pour dessiner le sien : `docs/themes/README.md` | tout de suite |
| **LUM ECRAN** | 10 à 100 %, par pas de 10 (100 % d'usine) : l'écran | tout de suite |
| **LED TOUCHES** | 10 à 100 % : les LED des touches, de F1-F4 et du VU-mètre | tout de suite |
| **LED POTARDS** | 10 à 100 % : les LED des potentiomètres | tout de suite |
| **LANGUE** | **FR** / **EN** : tout ce que l'écran affiche, traduit au moment de l'affichage (expressions courantes, puis mot à mot : un anglais parfois télégraphique ; les noms des sons et des modes restent tels quels) | tout de suite |
| **SORTIES** (2e prototype) | **HP + JACK**, **JACK SEUL** (le haut-parleur éteint), **HP SEUL** (le jack coupé, sauf son canal gauche : le haut-parleur joue ce canal-là, c'est la carte qui le veut) | tout de suite |
| **BOOST JACK** (2e prototype) | 0 à +12 dB de plus (par 3 dB) : le jack plus fort, mais plus compressé à fond. Les sorties du codec sont déjà à leur maximum et le haut-parleur partage la sortie du casque : il monte aussi s'il est allumé (JACK SEUL pour ne monter que le jack) | tout de suite |

Les profils de qualité :

| Profil | Ce qui change |
|---|---|
| **ECO** | Tout le son calculé à 32 kHz au lieu de 44,1 : environ un quart de calcul en moins partout (plus de voix, plus d'effets en même temps), les aigus coupés au-dessus de ~15 kHz. Le changement se fait une seconde après avoir choisi, sans redémarrer : un court silence, les notes tenues s'arrêtent, les effets et les instruments FM1 / FM2 restent réglés ; le son propre d'un mode (303, synthé) est renvoyé quand on y entre. |
| **NORMAL** | Les réglages mesurés sur la carte : FX jusqu'à 85 % de charge, RACK 6 voix en FM, 24 en STRINGS. |
| **HAUTE** | Plus d'effets acceptés (jusqu'à 90 % de charge). Quelques blocs de son peuvent arriver en retard (pas de coupure mesurée jusque-là). |

- **Choisir une carte** : le joystick en haut / en bas, ou P2.
- **Changer sa valeur** : le joystick à gauche / à droite (tenu, ça défile, et plus vite après une seconde), ou P4.
- **B4** remet la valeur d'usine de la carte.
- Les réglages sont gardés dans la mémoire de la machine (même éteinte), un instant après le dernier changement et
  en quittant le mode.

## REC et LOAD : enregistrer et retrouver son travail (depuis le 4/12/2026)

Dans n'importe quel mode, **appuie sur B1 et B3 en même temps** : le panneau ENREGISTRER s'ouvre.

| Bouton | Ce qu'il enregistre |
|---|---|
| B1 AUDIO | Ce que tu entends en sortie, en WAV. L'enregistrement continue quand tu refermes le panneau (un « REC 0:12 » rouge en haut à droite) ; pour l'arrêter : B1 + B3, puis B1. |
| B2 CONFIG | Tout le projet : le mode où tu es, les instruments choisis et leurs potards (FM1 / FM2), tous les patterns de tous les séquenceurs, les réglages des pads (DRUMS, TRIG, ALEA, SIREN, METAL, MACHINE, SAMPS, 303), les FX allumés et leurs réglages, les LFO des FX, le mixeur, les automations, le RACK, le tempo. |
| B3 ECRAN | Une capture de l'écran (le panneau se ferme, l'écran est photographié juste après). |

Une touche, un bouton F ou l'encodeur A poussé referme le panneau sans rien faire d'autre. Tout ce que tu enregistres depuis un même
panneau va dans un même dossier de la carte : `/PROJETS/P001`, `P002`... (`projet.grv`, `ecran.bmp`, `audio.wav`, `nom.txt`).
À la première CONFIG, le preset reçoit **un nom de deux mots tiré au sort** (par exemple « TIGRE SOLAIRE »), affiché dans le panneau.

**LOAD**, le gestionnaire de presets (onglet AUTRE, juste après PARAM), liste tes presets par leur nom, le plus récent en haut, avec
la capture d'écran du preset choisi à droite, son dossier, son mode (« + AUDIO » s'il a un enregistrement). L'encodeur B, le joystick
(haut / bas) ou les touches choisissent.

| Bouton | Ce qu'il fait |
|---|---|
| B1 CHARGER (ou B poussé, ou la même touche une 2e fois) | Tout revient comme au moment de l'enregistrement et tu te retrouves dans le mode où tu étais. |
| B2 NOMMER | Renomme le preset en choisissant **deux mots** : un nom (encodeur A) et un adjectif (encodeur B), parmi 134 de chaque, dans l'ordre alphabétique (tourne vite pour avancer 4 par 4). Le joystick marche aussi : gauche / droite choisit la roue, haut / bas le mot. **B1 OK** (ou B poussé) garde le nom, **B2 HASARD** en tire deux au sort, **B3 ANNULER** revient sans rien changer. |
| B3 SUPPR | Demande « SUPPRIMER ? » : **B3 encore** efface le dossier du preset sur la carte (sa config, sa capture, son audio) ; n'importe quoi d'autre annule. |

Pas encore enregistré : les fichiers et fenêtres de DJ, STONE, SLICER et LOOP, et les modes EUCLI, GROOVE, DR2 et I303.

## L'automation : PLAY tenu + un potard (depuis le 3/12/2026)

Un « LFO manuel » : **tiens PLAY et tourne un potard** (K1-K4) : son mouvement est enregistré, puis rejoué **en boucle** dès que PLAY est
relâché. La boucle suit le tempo : **le nombre de temps où PLAY a été tenu**, arrondi au temps supérieur (8,1 temps donnent 9 temps ; 16 au plus). Plusieurs potards
peuvent être enregistrés en même temps (8 automations au plus).

- Elle **reste sur son paramètre** : celui du mode, du pad, de la page (ou de l'effet ouvert dans la grille FX, ou du pas tenu) où elle a été
  enregistrée ; elle continue en fond quand tu choisis un autre pad ou un autre mode. Exemples : la COULEUR d'un drum de METAL, le TUNE d'une
  partie de DRUMS, un réglage d'un effet, un bouton d'un instrument de FM1.
- **Dans METAL, le joystick aussi** : PLAY tenu + le joystick (seul) enregistre la hauteur (JX) et la durée (JY) des frappes ; rejouées
  tant que le joystick est au centre (le bouger reprend la main), en fond dans les autres modes aussi.
- Enregistrer à nouveau le même paramètre remplace son automation.
- **Double-clic sur PLAY** : efface la dernière automation enregistrée (puis la précédente, etc.).
- Où le mode affiche la valeur du paramètre, l'automation rejoue sa courbe exacte ; ailleurs (FM1…), elle rejoue les tours du potard et
  revient à son point de départ à chaque boucle.

## Le catch des potards sur un « type » (depuis le 3/12/2026)

Un réglage à quelques choix seulement (un modèle, un type de filtre, une forme d'onde, une palette…) suit **la position du potard** une fois
rattrapé : chaque choix a sa part de la course, et le potard prend celui qu'il montre, dans les deux sens. Avant, un choix changeait tous les
1/12 de tour alors que sa place sur le potard bougeait d'1/6, et le potard se « décrochait » après chaque pas.

## Les boutons et le joystick (depuis le 18/11/2026)

Tous les modes suivent le même schéma :

| Commande | Rôle |
|---|---|
| **B1** | Lecture / arrêt (ou l'action principale du mode : BEAT, ARP, PAUSE...) ; **tenu** : le menu principal |
| **B2** | Enregistrement (ou la 2e action du mode) |
| **B3** | Les effets ; tenu : les effets « punch » |
| **B4** | Motif suivant, octave, ou le réglage spécial du mode |
| **Joystick seul** | Le son : pitch bend et filtre (FM1 avec une note tenue ; sans note, les pages et les motifs ; I303, 303S), la drum choisie en rafale (DRUMS : X sa hauteur, Y sa cadence), swing et vélocité (EUCLI, GEST, SAMPS), position dans le sample (STONE, GRANU, DJ), le strum (OMNI) |
| **B4 tenu + joystick** | Gauche / droite : le motif précédent / suivant ; bas : l'effacer (après confirmation) — ou la navigation du mode (onde et octave de I303, rotation de EUCLI...) |

B1, B2 et B4 agissent au **relâchement** : un bouton tenu pendant qu'on bouge le joystick fait la navigation, pas
sa propre action. Par mode :

| Mode | B1 · B2 · B3 · B4 | Bouton tenu + joystick |
|---|---|---|
| FM1 | Lecture · Rec · FX · Octave (kit : banque) | B4 : motifs ; B2 : pages (gauche / droite), longueur x2 / /2 (haut / bas) |
| DRUMS | Lecture · REC · FX · Motif suivant | B4 tenu : motifs, dernier pas, solo ; B2 tenu : effacer, boucler, effets de séquence, annuler (joystick à gauche), page (à droite), longueur x2 / /2 (haut / bas) |
| 303S | Lecture · Patch · FX · Motif | B4 : motifs ; B2 : onde (gauche / droite), octave (haut / bas) |
| TRIG | Lecture · FILL (tenu) · FX · Motif suivant | B4 tenu : motifs (bas : effacer, haut : effacer les locks) |
| ALEA | Lecture · REC · FX · Motif suivant | B4 tenu : motifs (bas : effacer) ; 2e rangée tenue : sons d'avant |
| SAMPS | Lecture · REC / Auto 8 · FX · Pas / Fichiers | Vue FICHIERS : le joystick seul parcourt les fichiers ; vue PAS : B4 tenu, le pad |
| GEST, GEST2 | Lecture · Loop / Live · FX · Copie | GEST2 (303) : B2, onde et octave |
| EUCLI | Lecture · Banque · FX · Reset | B4 : rotation (gauche / droite), anneau (haut / bas) |
| OMNI | Beat · Banque · FX · Octave | — |
| I303 | Arp · Env · FX · Patch | B4 : onde, octave |
| RACK | Page · Suppr · FX · Module | le joystick seul : le curseur |
| SAMPL | Retour · Automap · FX · Options | Automap : les fichiers du dossier, par ordre alphabétique, sur les touches en partant du haut (les 16 touches sur le GRV-mini, 32 sur l'ancienne carte) ; un fichier qui ne se charge pas laisse sa touche au fichier suivant du dossier : aucune touche ne reste vide tant qu'il reste des fichiers |
| STONE | Loop · Arp · FX · Octave | — |
| GRANU | Maintien · REC · Alt (K1-K4) ; F1 drone, F2 fichiers, F3 FX, F4 options | voir la section GRANU |
| DJ | Boucle · Reverse · Stutter (la platine choisie) | — |
| BREAK | Lecture · Fichier · FX · Reseed / Sync | — |
| LIFE, GEN | Pause · — · FX · — | GEN : B4, générateur et voix |

\newpage

# Concepts communs à (presque) tous les modes

## Gammes

La plupart des modes proposent 4 gammes au choix : **Chromatique**, **Majeure**,
**Mineure**, **Pentatonique** — pratiques pour improviser sans fausse note, en particulier
dans les modes expérimentaux où l'on ne « pense » pas forcément en notes.

Sur le 2e prototype, **FX tapé deux fois** dans un mode où l'on joue des notes (FM1, FM2,
RACK, I303, 303S, STONE...) ouvre le choix de la **GAMME** (12) et de la **TONIQUE**. Hors
chromatique, les 16 touches jouent 16 notes différentes de la gamme, à la suite, de bas en
haut (chaque rangée continue la précédente, sur 2 à 3 octaves) : aucune note en double,
aucune touche allumée pour la gamme.

## Enveloppes

Plusieurs préréglages d'enveloppe (attaque/chute/maintien/relâchement) sont disponibles
dans la majorité des modes synthé : **Fast** (percussif), **Normal**, **Pad** (lent,
tenu), **Pluck** (attaque immédiate, chute rapide, pas de maintien).

## La grille d'effets (FX)

Un appui bref sur **B3** (dans tous les modes qui ont des effets) ouvre une grille de **16 effets** ; **tenu**, il
affiche la grille « punch » (l'effet de la case tenue ne s'applique que le temps de l'appui ; **plusieurs cases tenues se
combinent** : LOOP 1/8 + REVERSE = la boucle à l'envers, + HALFSPD = à demi-vitesse, + TAPESTOP = elle ralentit jusqu'à
s'arrêter, + BITCRUSH ou ALIAS = la boucle écrasée (depuis le 26/11/2026 ; avant, la boucle rejouait le son non écrasé) ; un STUTTER tenu par-dessus une boucle la raccourcit, le lâcher la rend ; deux filtres (LP / HP SWEEP, PHONE) :
le dernier pressé joue, l'autre revient quand on le lâche) — une grille de **16 effets**
(4×4, rangés par colonne : son, modulation et délai, lo-fi et mouvement, dynamique et rythme). Le nom d'un réglage
à choix (Typ, Div, Pat...) s'affiche en clair quand on tourne son potard. Les effets rythmiques suivent le tempo et
se calent sur les pas du séquenceur.

| Colonne 1 | Colonne 2 | Colonne 3 | Colonne 4 |
|---|---|---|---|
| **FILT** : LPF / HPF / BPF / LADDER (Cut, Res, Typ) | **FLANGER** : Lvl, Rate, Dep, FB (le « jet ») | **CRUSH** : un vrai bitcrusher, Bits (2-16), Down (fréquence divisée par 1 à 32), Mix | **COMPRESS** : Thresh, Ratio, Rel, Gain |
| **DRIVE** : OVRD / DIST / FUZZ / FOLD (le repli de l'ancien REP) ; **le volume ne change pas**, Drv règle le grain, Lvl le niveau | **DELAY** : Lvl, Div (1/16 à 1/2), FB, Typ **CLEAN** / **TAPE** (sombre, qui pleure) / **RESO** (l'ancien RESECHO, feedback près de l'auto-oscillation) | **TAPE** : bande usée, Wow (pleurage lent), Flut (scintillement), Age (plus sombre, saturé, souffle), Mix | **SLICER** : découpe rythmique sur 16 pas, Div (1/32 à 1/4), Pat (PLAIN, OFFBEAT, 3+1, CLAVE, SKIP, BREAK, TRIPLE, HALF), Dep, Len |
| **REVERB** : Lvl, Live, Damp, Xover | **EQ** : Low, Mid, Hi, MidF (fréquence du médium) | **TREMOLO** : Rate (1/32 à 1 mesure, sur le tempo), Dep, Shape SIN / TRI / SQR, Mode TREM / PAN | **DUCK** : la « pompe » sidechain sur le temps, Div (1/8, 1/4, 1/2), Dep, Rel |
| **CHORUS** : Lvl, Mode I / II / I+II | **PHASER** : Lvl, Rate, Dep, FB | **RINGMOD** : Freq, Mix, Mode RING / SHFT+ / SHFT- (décalage de fréquence) | **RESO** : résonateur accordé sur une note (Note, FB, Damp, Mix) : batterie et nappes « chantent » |

Retirés le 2026-11-16 : **RES** et **RESECHO** sont les types TAPE et RESO de DELAY, **REP** est le type FOLD de
DRIVE, **BITCRS** (qui n'était qu'un repli très fort, +10 dB) est remplacé par CRUSH. Dans **RACK**, l'octave se
règle avec le **joystick haut / bas** pendant que la grille FX est ouverte (les cases OCT- / OCT+ ont laissé la
place aux FX).

**Trop de FX à la fois** : le processeur a un budget par bloc de son, et chaque FX en prend une part (la réverbe,
le flanger, RESO et DRIVE le plus ; CRUSH, SLICER et DUCK presque rien). Quand un nouveau FX dépasserait ce budget,
il est refusé et « FX REFUSE CPU nn% » s'affiche : coupe un FX ou joue moins de notes.

- Une touche de la grille **active/désactive** l'effet correspondant (appui court).
- Une fois un effet actif, les pots **P4-P7** règlent ses paramètres (le nom de chaque
  paramètre s'affiche à l'écran au-dessus du pot correspondant).
- **Un appui long** sur un effet ouvre un éditeur d'**automatisation** : le joystick
  (axe X) choisit quel paramètre de l'effet moduler, puis les pots règlent profondeur
  (P4), vitesse (P5 — un seul potard continu, des subdivisions lentes synchronisées au
  BPM jusqu'au Hz libre rapide) et forme d'onde (P6 : sinus/triangle/carré/aléatoire
  échantillonné/**Déjà vu** : 8 valeurs au hasard rejouées en boucle, qui changent peu à peu ;
  **P7 / K4** choisit aussi le paramètre modulé, comme le joystick X, depuis le 3/12/2026 ;
  la modulation revient comme un motif, profils « Deja Vu 1/8 » et « Deja Vu Slow » au joystick Y). Un indicateur de phase en direct à l'écran montre la modulation
  tourner pendant qu'on la règle. N'importe quelle touche referme l'éditeur et revient
  à la grille FX normale. Appuyer long sur un effet **inactif** l'active directement et
  ouvre l'éditeur, en un seul geste.

\newpage

# Panorama des familles de modes

## Synthés « classiques »

**FM1**, **OMNI**, **I303** — clavier polyphonique classique (FM1 : voir plus haut), gammes/octave,
accès à la grille FX complète.

Dans **I303** :
- **B4** passe au **patch** suivant (24dB, 12dB, BPF, Acid, Soft, DISTO), comme le B2 de 303S ; **B4 tenu** + le
  joystick gauche / droite change l'onde (haut / bas : l'octave). Le joystick seul fait un pitch bend (gauche /
  droite) et ouvre / ferme le filtre (haut / bas). Le patch s'affiche en haut de l'écran.
- **P6 (SUSTAIN)** règle la durée des notes : à 50 % (TENU), la note dure le temps de l'appui ; au-dessus, elle
  continue après le relâchement (jusqu'à 3 s de plus) ; en dessous, elle s'éteint d'elle-même pendant
  l'appui (de 1,5 s juste sous 50 % à 40 ms tout en bas). La fenêtre du potard affiche cette durée.

**P2 sur la 303 (I303, 303S)** : le joystick gauche / droite, avec B4 (I303) ou B2 (303S) tenu, choisit l'onde, et P2 règle sa texture. L'écran
affiche ce que fait P2 :

| Onde | P2 |
|---|---|
| TRI, SAW, SIN | **Fold** : repli de l'onde, plus de brillance |
| TRI2, SW3 | **AFold** : repli asymétrique (diode) |
| SQR | **Duty** : largeur de l'impulsion, de 50 % à 2 % |
| NAP | **Width** : impulsion étroite, de 2 % à 20 % |
| SQ2 | **PWM** : la largeur ondule (~1,5 Hz), P2 règle la profondeur |
| SWF, SQF, SNF | **Blend** : ajoute l'octave du dessous, puis la deuxième |
| PINK | sans effet (le filtre de la 303 façonne le bruit) |

Les plis (Fold, AFold) ajoutent des aigus : avec le filtre fermé (CUTOFF bas), ils s'entendent peu et le son
semble surtout baisser. Ouvre le filtre pour les entendre.

## Séquenceurs pas-à-pas

**Depuis le 3/12/2026, tous les séquenceurs démarrent à 8 pas** (METAL, MACHINE, SIREN, TRIG, ALEA, SAMPS, DRUM2, FM1 et DRUMS) : les 8
touches de pas montrent tout le motif, B1 (PAS 9-16) n'apparaît qu'au-delà. **F2 tenu + le joystick en haut** double le motif (16 pas ; la 2e
moitié est une copie de la 1re, ou ce qu'un /2 avait caché revient), **en bas** le ramène à 8 (la 2e moitié est gardée, muette). DRUMS va
jusqu'à 64 pas, FM1 jusqu'à 128. Un motif effacé revient à 8 pas. (303S n'a pas de grille de pas : il s'allonge avec les notes jouées.)

**DRUM2** (boîte à rythmes 8 pads), **DR2** (séquenceur batterie hiérarchique 64 pas),
**SYSEQ** (séquenceur synthé polyphonique 16 pas), **303S** (séquenceur TB-303 avec
accent/glissando), **SS2** (séquenceur d'échantillons 16 pas), **GEST** (gestionnaire de
motifs — copier/coller entre séquenceurs, mode LOOP/LIVE), **GROOVE** (séquenceur unifié
drums+synthé+303 ; retiré du menu le 2026-11-13, il ne reste que sa page **EUCLI**, des anneaux
euclidiens qui génèrent la batterie).

**Les sons de DRUMS** (et de TRIG, EUCLI) : 4 drums, **KK1** la grosse caisse, **SN1** la caisse claire, **CHH** le
charley fermé, **OHH** le charley ouvert (CHH coupe OHH), puis 4 **drums FX** : **ZAP** (un laser qui plonge), **SWP** (un
souffle qui descend), **BLP** (un bip qui monte), **RIS** (un souffle qui monte). Le clap et le tom sont partis de ces modes
le 25 novembre (FM1 et OMNI les gardent).

**Le joystick joue la drum** (DRUMS, aucun bouton tenu) : tant qu'il est poussé, la drum choisie joue en rafale,
au tempo. **À gauche / à droite** : plus grave / plus aiguë (jusqu'à une octave) ; **en haut / en bas** : plus vite / plus
lentement (au centre des doubles croches ; en haut des triolets puis des triples croches ; en bas des croches puis des
noires). Au centre, plus rien. Ces coups ne s'enregistrent pas.

**Les motifs de 303S et FM1** (DRUMS a les 8 siens, plus bas) : chaque séquenceur a **4 motifs** (**B4 tenu + joystick** : gauche / droite = motif
précédent / suivant, bas = l'effacer après « OK / ANNULER » ; dans 303S, **B4** court passe aussi au
suivant). Le **motif 1 est vide** partout : en arrivant dans 303S, ce que tu poses est
seul à jouer. Les motifs 2 à 4 sont remplis à l'allumage, et le motif N de 303S et de FM1 vont ensemble
(tous en la mineur) : lancés en même temps, ils forment un morceau. Une modification ou un effacement est gardé quand on change de motif. Les séquenceurs partagent
l'horloge (B1 dans chacun) : le motif choisi dans chacun joue en même temps, aussi quand on est
dans un autre mode. GEST donne accès à 8 motifs par séquenceur (le 5e est un 4e motif d'usine, 6 à 8 vides) ; sa
3e ligne est FM1 (elle était SYNS, retiré le 2026-11-13).

## SAMPS — le séquenceur de samples

SAMPS fonctionne comme DRUMS, avec **8 pads de samples** à la place des sons de batterie, sur un motif de 16 pas et
sur l'horloge commune (il continue quand on change de mode). Il a deux vues, B4 passe de l'une à l'autre.

**Vue FICHIERS** (au départ) : le joystick parcourt la carte SD, le clic ouvre un dossier. Les touches du **bas** sont
les 8 pads, une colonne chacun (celle de gauche = le pad 1 ; l'écran les montre avec le début du nom de leur fichier,
le pad choisi en inversé). Pour poser un fichier : le **clic** sur un fichier le met sur le pad choisi, puis passe au
pad suivant ; ou appuie sur la **touche du pad** voulu, le curseur sur un fichier. **B2 (AUTO 8)** pose d'un coup les
8 premiers fichiers du dossier.

**Vue PAS**, comme dans DRUMS :
- la **rangée du bas** choisit un pad et le fait entendre (avec ses réglages) ;
- la **2e rangée** choisit un pad et fait tourner l'**altération** que ses pas recevront : **REV** (à l'envers),
  **RND** (une hauteur au hasard à chaque coup), **50%** (un coup sur deux) ; sa couleur la montre, et la touche fait
  entendre le pad avec l'altération choisie. À l'envers, un sample part de la fin de son son (le silence qui termine
  souvent un fichier est sauté) ;
- les **deux rangées du haut** sont les 16 pas du pad choisi : une touche **pose** le pad sur le pas (normal s'il a
  été choisi sur la rangée du bas, avec son altération s'il l'a été sur la 2e), la même touche l'**enlève**.
- **P4** la hauteur (en demi-tons, ±24), **P5** la durée (de 30 ms à 3 s, ou TOUT : le sample entier), **P6** le
  volume du pad, **P7** l'étendue du RND (± demi-tons) ; tout cela pour le pad choisi, quel que soit le pas.
- **B2 (REC)** : pendant la lecture, les coups de la rangée du bas s'inscrivent sur le pas le plus proche.
- **B4 tenu + joystick** change de pad ; **B1** lance la lecture.

Les 8 motifs de SAMPS se choisissent dans GEST (4e ligne) ou dans MASTER (la piste SAMPL).

## ALEA — une batterie de samples tirés au hasard

ALEA (onglet SEQNC) est une batterie de **8 pads** dont les sons sont **tirés au hasard sur la carte SD**, parmi les
WAV et MP3 de **moins de 5 secondes** (la durée est lue dans le fichier : un long morceau n'est jamais tiré). À la
entrée dans le mode, chaque pad vide reçoit un son tout seul, sans jouer (même sur une carte faite surtout de longs
morceaux : le tirage insiste, et repasse par le dossier où il a trouvé un son court). Un fichier illisible est remplacé
par un autre. Chaque colonne de touches est un pad :

| Rangée | Rôle |
|---|---|
| **1re (en bas)** | **Joue** le pad et le choisit. Avec REC armé (B2) pendant la lecture, le coup s'écrit sur le pas le plus proche. |
| **2e** | **Tire un nouveau son au hasard** pour ce pad, au relâchement de la touche ; il se joue dès qu'il est prêt (la touche clignote en **rouge** pendant la recherche et le chargement). **Touche tenue + joystick à gauche** : le son d'avant du pad ; **à droite** : on revient vers le dernier tiré (8 gardés de chaque côté). Le relâchement ne tire alors rien. |
| **3e et 4e (en haut)** | **Le séquenceur** : les 16 pas du pad choisi, 1-8 sur la rangée du haut, 9-16 sur la 3e. Un pas vide s'allume dès qu'on le presse ; un pas allumé pressé puis relâché s'éteint. **Pas tenu + P4 / P5 / P6** : la hauteur, la durée et le volume **de ce pas seul** (le pad garde les siens) ; le pas reste alors allumé au relâchement. |

**B1** lance la lecture (sur l'horloge commune, avec les autres séquenceurs), **B2** arme REC, **B3** les effets,
**B4** passe au motif suivant.
**B4 tenu + joystick** : gauche / droite = les 4 motifs d'ALEA, bas = effacer le motif (après « OK / ANNULER »).
Le joystick seul : le swing et la vélocité, comme dans DRUMS. **P4-P7** : la hauteur, la durée et le volume du pad
choisi. Le volume d'ALEA (P1) est celui de la piste **SAMPL** de MASTER. Le kit d'ALEA est à part : SAMPL, SAMPS et
les kits de FM1 n'y touchent pas, et ses motifs jouent aussi quand on est dans un autre mode.

Le premier tirage d'un MP3 prend un moment (il est converti une fois, puis gardé dans le cache de la carte).
Les sons courts (jusqu'à ~0,75 s) sont gardés entiers en mémoire ; les plus longs sont lus sur la carte, qui n'en suit
que 3 à la fois : au-delà, une nouvelle frappe arrête le plus ancien de ces sons longs encore en train de sonner.

## DRUMS — une boîte à rythmes à la manière des Electribe

DRUMS (onglet SEQNC ; c'était TRIBE jusqu'au 25 novembre) joue ses **8 sons** (plus haut) comme 8 **parties**, sur **8 motifs** et l'horloge commune.
**Depuis le 3/12/2026, un motif fait 8 pas au départ** : les 8 touches de pas le montrent en entier (B1, PAS 9-16, n'apparaît qu'au-delà).
B2 / F2 tenu + le joystick en haut le double (**16, 32, 64 pas**), en bas le divise par deux (8 au minimum). L'écran montre tout le motif de
la partie choisie **en rangées de 8** (1, 2, 4 ou 8 rangées) ; un petit triangle à gauche marque la rangée qui est sur les touches, le pas
joué est inversé.
Il reprend des idées des Electribe de Korg, toutes jouables **pendant la lecture** :

| Geste | Effet |
|---|---|
| **1re rangée** | Joue la partie et la choisit. Avec REC (B2), le coup s'écrit sur le pas. |
| **Partie tenue** (en lecture) | **Roll** : la partie se répète, P7 règle 1 à 4 coups par pas ; avec REC, les coups s'écrivent. |
| **2e rangée** | Les **altérations** (depuis le 27/11/2026) : la touche d'une partie la choisit et arme **50%** (une fois sur deux), puis **RND** (hauteur au hasard), puis **DBL** (double frappe), affichée en grand et jouée. Les pas posés ensuite portent cette altération (allumés de sa couleur) ; la 1re rangée revient aux pas normaux. **Un pas tenu + une touche de cette rangée** fait tourner l'altération de ce pas (NRM, 50%, RND, DBL). **B4 tenu** + cette rangée : **muet** / son de la partie. |
| **3e-4e rangées** | Les **16 pas** de la page affichée, pour la partie choisie : un pas vide s'allume à l'appui ; un pas allumé s'éteint au relâché. |
| **Un pas tenu + P4 / P5 / P6** | La hauteur, la durée, le niveau **de ce pas seul** (comme un *p-lock* Elektron) ; le pas reste allumé. Un trait sous le pas le montre. **Plusieurs pas tenus ensemble** (depuis le 01/12/2026) : les potentiomètres et la 2e rangée les règlent **tous à la fois**, chacun à partir de sa propre valeur (« 2 PAS » en haut de l'aide). |
| **B4 tenu + une partie** | **Motif 1 à 8** (la 1re colonne = le motif 1). En lecture, le changement attend **la fin de la mesure** (« P1>P3 » en haut). |
| **B4 tenu + un pas** | Le **dernier pas** de la partie : chaque partie a sa longueur (polymétrie : un charleston sur 12 pas contre une grosse caisse sur 16). Les pas au-delà sont gardés, muets. |
| **B2 tenu + une partie tenue** | **Effacement en direct** : ses pas disparaissent au passage de la tête de lecture. |
| **B2 tenu + des pas tenus** | **Boucle** sur ces pas (un seul pas : il se répète) ; au relâché, la lecture reprend où elle en serait. |
| **B2 tenu + la 2e rangée** | Les **effets de séquence**, qui changent l'ordre de lecture des pas : **REV** (à l'envers), **PING** (aller-retour), **RND** (au hasard), **X2** (deux fois plus vite), **/2** (deux fois moins vite), **IMPR** / **PAIR** (les pas impairs / pairs seulement), **OFF** (tout couper). Un appui allume, un autre éteint ; un seul par famille (sens, vitesse, pas). Ceux qui sont allumés s'affichent à droite de REC. |
| **B2 tenu + joystick à gauche** | **Annuler** le dernier geste sur le motif (un pas, un dernier pas, un effacement, une prise REC, un x2...) ; encore une fois : le rétablir. |
| **B2 tenu + joystick à droite / haut / bas** | La page suivante ; la longueur x2 / /2 (jusqu'à 64 pas, voir « Les motifs longs »). |
| **B4** | Le motif suivant (à la fin de la mesure en lecture). |
| **B4 tenu + joystick** | Gauche / droite : motif précédent / suivant ; bas : effacer le motif (OK / ANNULER) ; haut : effacer la motion de la partie. |
| **P4 / P5 / P6** | Hauteur, durée (decay), niveau de la partie. **Avec REC armé en lecture**, ils sont **enregistrés pas par pas** (*motion sequence*) et rejoués à chaque coup ; un trait sous un pas montre qu'il a de la motion. |

**L'effet au joystick** : avec un FX allumé, **B3 tenu** + le joystick : X et Y pilotent deux réglages du dernier FX allumé (FILT : la coupure et la résonance ; DELAY : le retour et le niveau ; REVERB : la durée et le niveau…). Ils partent de leurs valeurs et reviennent au centre. B3 tenu, le clic fige l'effet là où il est (HOLD) ; un 2e clic le relâche. Le joystick seul joue la partie en rafale (plus haut).

**Le bas de l'écran dit ce que font les touches, selon ce qui est tenu** (rien, B2, B4, B1, une partie ou un pas) : en titre ce qui est tenu et ce que fait son relâché seul, puis des cases « touche → action » (BAS = rangée du bas, RG2 = 2e rangée, PAS = une touche de pas).

Le motif 1 est un rythme simple ; le motif 2 le même avec un charleston sur 12 pas, un BLP sur 7 et un charley ouvert sur 5,
pour entendre la polymétrie. Le volume de DRUMS (P1) est celui de la piste **DRUMS** de MASTER, qui choisit aussi son
motif (8 motifs).

## TRIG — les trigs à la Elektron

TRIG (onglet SEQNC) reprend les 8 sons de DRUMS, avec ce qui fait le jeu des séquenceurs Elektron et des firmwares
custom du Digitone II : chaque pas peut avoir **ses propres réglages** (*parameter locks*) et **une condition**, et le
motif peut avoir un **groove**.

| Touches | Rôle |
|---|---|
| **1re rangée (en bas)** | Joue la partie et la choisit. **B4 tenu** + une partie = le motif 1 à 8 (à la fin de la mesure en lecture). |
| **2e rangée** | Coupe / rend le son de la partie. |
| **3e et 4e (en haut)** | Les 16 pas de la partie (1-8 en haut). Un appui allume un pas ; un pas allumé, pressé puis relâché, s'éteint. |

**Un pas tenu** : **P4 / P5 / P6** donnent à ce pas seul sa hauteur, sa durée et son niveau (un trait sous le pas),
**P7** choisit sa **condition** (le pas se dessine creux, la LED est orange) :
- **12 % / 25 % / 50 % / 75 %** : la chance qu'il joue ;
- **1:2, 2:2, 1:3 … 4:4** : il joue au 1er tour sur 2, au 2e sur 2, etc. ;
- **FILL / !FILL** : seulement pendant / hors d'un fill (**B2 tenu**) ;
- **PRE / !PRE** : seulement si le dernier pas à condition de la même partie a joué / n'a pas joué ;
- **1ER / !1ER** : seulement au premier tour / après.

Sans pas tenu : **P4-P6** règlent la partie entière, **P2** le **groove** (STRT droit, SW54 à SW71 du swing de plus en
plus marqué, 8S58 / 8S66 un swing sur les croches, PUSH les doubles croches en avance, LAZY la caisse claire en retard,
SHFL), **P7** la **dérive** du groove (les durées des pas bougent un peu à chaque cycle : un jeu moins mécanique).
**B4 tenu + joystick** : gauche / droite = les motifs, bas = effacer le motif, haut = effacer les locks et conditions
de la partie. Le motif 1 d'usine montre les conditions : une grosse caisse 1:2, des charlestons à 75 %, une
charleston ouverte en FILL, une caisse claire fantôme (PRE, plus douce). Le volume de TRIG (P1) est celui de la piste
**DRUMS** de MASTER ; DRUMS n'en est pas changé.

## SIREN — une sirène dub (depuis le 27/11/2026)

La sirène des sound systems dub, jouée comme une boîte à rythmes. Comme les sirènes DIY (un oscillateur dont la
hauteur balaie au rythme d'un LFO lent, un bouton qu'on tient, un écho poussé jusqu'à l'auto-oscillation, une
réverbe à ressort), mais sur 16 pads, avec un séquenceur, et un **delay** et une **réverbe** à elle (le bus SIREN,
avant les effets de B3).

| Touches | Rôle |
|---|---|
| **Rangées 1-2** (les 16 pads) | **Tenu** : la sirène sonne ; **lâché** : elle s'éteint en **chutant** de hauteur, puis les échos continuent. Choisit aussi le pad dont les pas s'affichent |
| **Rangées 3-4** | Les 16 pas du pad choisi (la 4e = les pas 1-8, comme DRUMS) ; un pas déclenche le pad pour sa durée **LONG** |

Les 8 pads d'usine : **WHOOP** (la montée classique), **WAIL** (la plainte), **ALARME** (deux tons), **LASER**,
**MONTEE** (elle monte tant qu'on la tient), **BOMBE** (elle descend), **BULLES** (des notes au hasard), **ESPACE**
(lente, longue) ; sur la 2e rangée **POLICE** (deux tons lents), **SONAR** (un ping), **OVNI**, **ZAP**,
**RAFALE** (des notes au hasard, rapides), **SIFFLE** (un sifflet qui monte et retombe), **GRONDE** (grave), **CHUTE**
(elle tombe de très haut). Jusqu'à 4 sirènes à la fois.

| Contrôle | Rôle |
|---|---|
| **P2** | La page de réglages : **SON**, **LFO**, **ENV**, **DUB** |
| **P4-P7, page SON** | NOTE (la hauteur de base), ONDE (sinus, triangle, scie, carré), LONG (la durée d'un pas : 1 à 16), NIVEAU |
| **P4-P7, page LFO** | VITESSE, PROF (combien de demi-tons il monte), FORME (sinus, triangle, carré = deux tons, monte, descend, hasard), MONTEE (la hauteur monte ou descend tant qu'on tient) |
| **P4-P7, page ENV** | ATTAQUE, RELACHE, CHUTE (de combien de demi-tons elle tombe au relâchement), ENVOI (vers le delay) |
| **P4-P7, page DUB** | Le delay et la réverbe, pour tous les pads : TEMPS (20 ms à 1 s ; tourné pendant que ça résonne, les échos glissent comme sur une bande), FEEDBACK (au-delà de 100 % : l'auto-oscillation, sans saturer), TON (les échos plus sombres ou plus clairs), REVERB |
| **Joystick seul** | Gauche / droite : la hauteur de toutes les sirènes (±12 demi-tons) ; haut / bas : le LFO plus vite / plus lent (x4) |
| **B1** | Lecture / arrêt (l'horloge commune) |
| **B2** | REC : un pad joué en lecture s'écrit sur le pas le plus proche |
| **B3** | Effets (tenu : punch) |
| **B4** | Le motif suivant (8 ; en lecture, à la fin de la mesure) ; **B4 tenu + un pad de la 1re rangée** : ce motif ; **B4 tenu + joystick** : motifs (gauche / droite), effacer (bas) |

Le motif 1 est vide, les motifs 2 à 4 donnent des exemples. SIREN a sa ligne dans MASTER.

## DJ — deux platines A et B (depuis le 01/12/2026)

Pour **mixer deux morceaux** et faire des transitions : deux platines, **A** (orange) et **B** (cyan), chacune son morceau de la carte SD,
sa vitesse, son filtre, sa boucle. Les platines continuent de jouer quand on quitte le mode.

L'écran montre les deux morceaux **qui défilent** sous leur tête de lecture (au centre), avec leurs **temps** marqués en dessous (un trait
plus long à chaque mesure) et leurs repères. Le **tempo** de chaque morceau est détecté au chargement et affiché tel qu'il est joué (avec
la vitesse) : **SYNC** cale une platine sur l'autre (même tempo, même place dans le temps).

| Contrôle | Rôle |
|---|---|
| **Encodeur A / B tourné** | **Fait défiler** le morceau A / B d'**un temps par cran** (de son tempo détecté, sinon du tempo du synthé ; tourné vite : une mesure) : deux morceaux calés restent calés |
| **Encodeur A / B poussé** | Lecture / pause de A / de B (le menu : PLAY tenu) |
| **Joystick à gauche / à droite** | Le **crossfader** (il avance tant que le joystick est tenu) |
| **Joystick en haut / en bas** | Le **zoom** des formes d'onde : 2, 4, 8, 16 ou 32 secondes à l'écran |
| **K1 / K2** | La vitesse de A / de B (le tempo joué s'affiche) |
| **K3 / K4** | Le filtre DJ de A / de B (à gauche : passe-bas, au centre : coupé, à droite : passe-haut) |
| **B1** | BOUCLE de la platine choisie : un temps, une mesure, coupée |
| **B2** | REVERSE de la platine choisie |
| **B3** | STUTTER : la platine choisie bégaie sur une croche |
| **F1 / PLAY** | Lecture / pause de la platine choisie |
| **F2** | Les effets |
| **F3** | Les **fichiers** (encore : retour aux platines) |
| **F4** | Enregistrer le mix (après les effets) sur la carte : `/REC/MIXnnn.wav` |
| **Rangée 1** | Lecture A, lecture B, **SYNC A** (A se cale sur B), **SYNC B** (B se cale sur A) |
| **Rangée 2** | Les repères (A1 A2 B1 B2) : une pression pose le repère, puis y saute ; tenue 0,6 s : effacé |
| **Rangée 3** | Choisir la platine A, la platine B (pour B1-B3 et F1), A au début, B au début |
| **Rangée 4 (tenue)** | A coupée, B coupée, le crossfader tout à A, tout à B, le temps de tenir la touche |

L'écran du DJ dessine en bas les **16 touches** comme sur le synthé, chacune avec son rôle (orange : la platine A, cyan : la B), allumée
quand elle est active (la platine qui joue, le repère posé, la platine choisie, la touche tenue), et sous elles **F1 à F4**.

**Les fichiers** (F3) : la première ligne **..** remonte au dossier parent (sauf à la racine) ; l'**encodeur B** se déplace dans la liste (l'encodeur A : une page à la fois) ; **poussoir A** : le fichier dans la
platine A, **poussoir B** : dans la platine B (un dossier : il s'ouvre) ; le joystick : en haut / en bas se déplacer, à gauche le dossier
parent, à droite ouvrir le dossier.

La détection du tempo cherche entre 86 et 172 BPM : un morceau à 70 BPM est vu à 140 (le double), ce qui reste juste pour caler deux
morceaux. Elle se trompe sur un morceau sans rythme marqué (pas de SYNC alors : « TEMPO INCONNU » ou un tempo approximatif).

**Dans tous les navigateurs de fichiers** (SAMPL, SAMPS, STONE, GRANU, BREAK, MEDIA, les kits de FM1) : l'**encodeur B tourné** se
déplace dans la liste, **poussé** il ouvre le dossier ou choisit le fichier.

## SLICER — un sample coupé sur ses attaques (depuis le 04/12/2026)

Onglet SAMPL. On choisit un sample (ou on enregistre l'entrée) ; SLICER cherche ses **attaques** (les coups, les notes qui démarrent) et
le coupe en tranches, chacune commençant pile sur une attaque. (Ne pas confondre avec l'effet SLICER de la grille FX, qui hache le son
en rythme.)

- **B2 : la découpe** (depuis le 08/12/2026). **8+8** : les deux rangées du haut jouent les tranches 1 à 8 **à l'endroit**, les deux
  du bas les mêmes **à l'envers** ; **16** : 16 tranches à l'endroit, une par touche.
- **F2** : les fichiers (le navigateur de DJ : **..** pour remonter, l'encodeur B ou le joystick pour se déplacer, son poussoir pour
  ouvrir / charger ; la 1re ligne enregistre l'entrée). Juste après le chargement, les tranches sont égales et jouables ; « ANALYSE... »
  puis les coupes se posent sur les attaques.
- **F1** : tout le sample depuis la tranche 1 (encore : stop) ; un déroulé choisi (F4) : le lance / l'arrête. **F3** : FX.
- **F4 : les options** : **DEROULE** (MANUEL, SUITE, ENVERS, PING, ALEA : une tranche par pas, sur le tempo), les trois lignes de
  **BREAK** (ci-dessous : SYNC, RSD, BOUCLE), **CHOKE** (une tranche
  à la fois), **COUPES** détectées / égales, la **DIVISION** du déroulé (1/4 à 1/32), ses chances d'**INVERSER**, de **REPETER**, de
  **SILENCE**, le **NIVEAU**, **PORTIONS** (tout remettre sur les coupes). L'encodeur B ou le joystick haut / bas choisit la ligne,
  l'encodeur A ou le joystick gauche / droite change la valeur.
- **B1** : le jeu, **1 FOIS** (la tranche jusqu'au bout), **TENU** (tant que la touche est tenue), **BOUCLE** (en boucle tant qu'elle
  est tenue). **B3** : **BREAK** (ci-dessous). B1 à B3 tenus : leur explication.
- **K1 à K4** : le **début**, la **fin**, la **vitesse** (±12 demi-tons, la durée change) et le **pitch** (±12, la durée gardée) de la
  dernière tranche jouée. **On les règle pendant que la tranche joue** : elle suit sans repartir du début.
- **Encodeur B tourné** : le début de la dernière tranche jouée (1 ms par cran, 8 en tournant vite), lui aussi pendant qu'elle joue.
  L'encodeur A garde le tempo.
- **Le joystick** : **gauche / droite** plie la vitesse de ce qui sonne (±12 demi-tons, revient au centre) ; **haut / bas** fait
  rouler la dernière tranche jouée (vers le haut à l'endroit, vers le bas à l'envers ; plus il va loin, plus c'est rapide : 1/8, 1/16,
  1/32 de temps).

**BREAK dans SLICER** (depuis le 08/12/2026 : l'ancien mode BREAK a rejoint SLICER et quitté le menu). **B3** ouvre la vue BREAK :
un générateur de breakbeat joue les tranches tout seul, une par pas, en suivant des règles au hasard.

- **F1** le lance / l'arrête. Un pas dure un 1/8 de temps (F4 > DIVISION pour le changer). Une seule tranche sonne à la fois.
- **K1 COMPLEXITE** : la probabilité de sauter vers une autre tranche au lieu de jouer celle du temps. **K2 ANCRE** : à fond, les sauts
  préfèrent les temps forts d'un break (le 3e, le 7e...), à zéro toutes les tranches se valent. **K3 ROLL** : la tendance à rester sur
  la même tranche ou sa voisine. **K4 RETRIG** : la probabilité qu'un pas soit roulé (2, 3, 4 ou 8 coups dans le pas).
- **Une touche tenue** force sa tranche (et son sens) au pas suivant ; plusieurs : la dernière pressée.
- F4 > **INVERSER** et **SILENCE** s'appliquent aussi au générateur.
- F4 > **BREAK SYNC** : un pas = la longueur du sample divisée par les tranches (chaque tranche jouée en entier, quel que soit le tempo).
- F4 > **BREAK RSD** (pousser) : une nouvelle graine, donc un nouveau motif.
- F4 > **BREAK BOUCLE** : OFF (toujours nouveau, comme l'ancien BREAK), ou 1, 2, 4 mesures : le générateur repart de sa graine, le
  motif se répète ; RSD en tire un autre.
- **B3** encore : retour aux tranches (K1-K4 = début, fin, vitesse, pitch). Le générateur continue si un DEROULE est choisi, sinon il
  s'arrête.

L'analyse porte sur les 30 premières secondes du sample : sur un long morceau, les tranches sont dans ces 30 secondes. Moins
d'attaques que de tranches : les plus longues tranches sont coupées en deux.

## BEAT — jouer et enregistrer ses pads en direct (depuis le 08/12/2026)

Dans l'onglet SAMPL. Inspiré de l'Akai MPC Sample : on joue les 16 pads avec les doigts et la séquence s'enregistre **en temps réel**
(les autres séquenceurs de la machine sont des grilles de pas). Les sons sont **ceux de SAMPL** : chargez ou enregistrez vos samples sur
les touches de SAMPL, ils sont dans BEAT avec leur fenêtre, leur sens et leur hauteur. Dans BEAT, chaque pad se joue une fois en entier
(la boucle de SAMPL est ignorée).

- **Les 16 touches** : les pads (la touche en haut à gauche = la touche 1 de SAMPL).
- **F1** : PLAY / STOP (depuis le début de la séquence). **F2** : REC, en ajout (*overdub*). À l'arrêt, F2 lance aussi la séquence.
  Les coups sont **quantifiés** (F4 > QUANTIF : OFF, 1/8, 1/8T, 1/16, 1/16T, 1/32). **F3** : les FX. **F4** : les options.
- **B1** : **NOTE REPEAT**. Une touche tenue se répète sur la grille (F4 > REPEAT : de 1/4 à 1/32, avec les triolets), et s'enregistre
  en REC. Sans B1, le **joystick haut ou bas** fait la même chose tant qu'une touche est tenue : 1/8, 1/16 puis 1/32 selon la distance.
- **B2** : **RAPPEL**. Tout ce qui est joué sans REC est retenu. Joué à l'arrêt, B2 fait de la dernière phrase une séquence (le premier
  coup sur le 1, une à huit mesures selon la durée) et la lance. En lecture, B2 ajoute à la séquence ce qui a été joué pendant le
  dernier tour. On n'a plus besoin d'avoir appuyé sur REC avant de jouer.
- **B3** : **ANNULER** le dernier passage en REC, le dernier effacement ou le dernier rappel (B3 encore : refaire).
  **B3 tenu** : **EFFACER**. Chaque touche pressée pendant ce temps efface tous les coups de son pad.
  B1 ou B2 tenus : leur explication.
- **Encodeur B tourné** : la séquence, de A à D (en lecture, elle change à la fin de la séquence en cours). L'encodeur A garde le tempo.
- **Encodeur B poussé** : la page des touches.
  - **PADS** : les 16 pads.
  - **16 NIV** : le dernier pad joué, étalé sur les 16 touches. F4 > 16 NIVEAUX choisit ce qui change :
    - TUNE : de -3 à +12 demi-tons, la hauteur d'origine sur la 4e touche du bas ;
    - NIVEAU ;
    - LONGUEUR ;
    - DEBUT : l'attaque déplacée dans le son, comme un découpage.

    La touche en bas à gauche est la plus basse. Chaque coup s'enregistre avec sa variation.
  - **FLEX** : 16 motifs d'effets rythmiques sur une mesure (le punch : bégaiement, rouleau, envers, ralenti, frein, scratch, écho,
    lofi, glitch, chaos...). Ils partent sur le temps suivant si la séquence joue. F4 > FLEX : une mesure puis sec, ou en boucle.
    La touche OFF (ou la même touche) les arrête.
  - **MUTE** : une touche coupe ou rend son pad dans la séquence.
- **K1** : le niveau du dernier pad joué. **K2** : son accord, ±24 demi-tons. **K3** : sa longueur, de 5 à 100 % de sa fenêtre.
  **K4** : le **swing**, de 50 à 75 %, appliqué en direct aux doubles croches paires.
- **F4, les options** :
  - LONGUEUR SEQ : 1, 2, 4 ou 8 mesures (x2 copie la séquence) ;
  - QUANTIF, REPEAT, 16 NIVEAUX, FLEX ;
  - METRONOME : OFF, EN REC, TOUJOURS ;
  - GROUPE PAD : 1 à 4. Les pads d'un même groupe se coupent, par exemple une charley ouverte et une fermée ;
  - EFFACER SEQ.

  Le joystick ou l'encodeur B choisissent la ligne, le joystick gauche / droite ou l'encodeur A la valeur.

Les séquences, les réglages des pads et le rappel sont gardés dans les projets (REC : B1 + B3). La séquence s'arrête quand on quitte
BEAT, car les touches reviennent à SAMPL et aux autres modes.

## GRANU — un vrai sampler granulaire (refait le 08/12/2026)

Dans l'onglet SAMPL. Inspiré de l'Endorphin.es **Evil Pet** : **un seul son**, tout sur **une seule page**. Le son est découpé en
**grains** (de petits morceaux de 5 ms à 1 s, jusqu'à 24 à la fois) qu'on rejoue en nuage : figé, étiré, transposé, éparpillé.
Le son vient d'un **fichier** de la carte ou de **l'entrée** du synthé (micro, guitare, un autre appareil).

- **À l'entrée**, la liste des fichiers s'ouvre : l'encodeur B (ou le joystick) la parcourt, poussé il charge le fichier.
  **F2** ouvre ou ferme la liste. B2 dans la liste : enregistrer l'entrée à la place.
- **Le buffer** tient **environ 2,6 s** (la mémoire du synthé est petite). Un fichier plus long n'est chargé qu'en partie.
  F4 > BUFFER : **LONG** garde deux fois plus de temps (environ 5 s) en qualité réduite (22 kHz).
- **L'écran** : la forme d'onde du son, la zone où les grains sont pris (le **spray**), la position, chaque grain en train de jouer,
  puis les quatre potards avec leur valeur, les voix jouées, F1-F4.
- **Encodeur A** : la **POSITION** dans le son (tourné vite : 8 fois plus). **Encodeur B** : la **VITESSE** du défilement
  (0 = figé, négatif = à l'envers). **Encodeur B poussé** : **FREEZE** (figé ; encore : la vitesse revient).
- **K1-K4** : **TAILLE** des grains, **DENSITE** (grains par seconde), **PITCH** (±24 demi-tons), **SPRAY** (l'éparpillement autour de
  la position). Avec **B3 (ALT)** : **SPREAD** (la stéréo), **DETUNE** (un désaccord au hasard par grain), **FORME** (de la cloche douce
  à l'attaque sèche), **ENVERS** (la part de grains joués à l'envers).
- **Les 16 touches** jouent le nuage à leur note, en quartes comme les autres modes à notes (la touche en bas à gauche : la note
  d'origine), 6 voix. **F1** : le **DRONE**, une voix qui tient le nuage à la note d'origine.
- **B1** : **MAINTIEN** (les touches relâchées tiennent ; encore : relâchées). **B2** : **REC** de l'entrée. F4 > REC choisit :
  - **UNE FOIS** : l'entrée remplit le buffer depuis le début, jusqu'à B2 ou le buffer plein ;
  - **LIVE** : l'entrée passe en continu dans le buffer, les grains sont pris **juste derrière** (la POSITION règle le retard) ; l'ancien
    son reste mêlé au nouveau selon F4 > FEEDBACK LIVE.
- **Joystick** : X déplace la lecture de ±25 % autour de la position (le *scrub*), Y transpose de ±12 demi-tons (le *bend*).
- **F3** : les FX. **F4** : les options : REC, FEEDBACK LIVE, BUFFER, ATTAQUE et RELACHE des voix, OCTAVE des touches, NIVEAU, et
  **SAUVER LE BUFFER** (un WAV dans /REC, `GRAINnnn.wav`, qu'on peut recharger ici ou dans SAMPL).

En revenant dans GRANU, le dernier fichier est rechargé. Le fichier et les réglages sont gardés dans les projets (REC : B1 + B3).
L'ancien GRANU (plusieurs samples, une tranche par touche) a quitté le menu.

## DUO — une table de mixage pour deux appareils (depuis le 01/12/2026)

D'après la table de mixage EP-136 K.O. Sidekick de Teenage Engineering : deux appareils branchés sur les **entrées 1 et 2** du synthé
deviennent les voies **A** et **B** d'une table de mixage DJ (chacune en mono). Le mix passe par les effets du synthé (F2 ; tenu : le
punch). L'écran est celui de **DJ** : chaque voie y défile comme une platine (son niveau, en couleur, le plus récent à droite ; joystick
haut / bas : le zoom), puis F1-F4, le crossfader et la grille des 16 touches.

**La pause en différé** (depuis le 02/12/2026) : mettre une voie en **PAUSE** la fait taire, mais le synthé **enregistre** ce qui
arrive sur son entrée (sur la carte SD, dans deux fichiers tampons de 30 s par voie, REC/DUO_A.BUF et REC/DUO_B.BUF, écrits une fois à
la première entrée dans le mode : quelques secondes, « PREPARATION » s'affiche si on met en pause avant ; le retard va jusqu'à 30 s). **PLAY** la fait rejouer depuis le moment de la pause, en
**différé** (l'enregistrement continue derrière) : on peut alors la caler sur l'autre voie à l'encodeur (10 ms par cran, 100 ms en
tournant vite ; ±1 s par la 2e rangée), comme deux platines de DJ, et la mixer.

**DIRECT** (tapé) bascule entre le **temps réel** et le différé, **sans arrêter l'enregistrement** : on se cale en direct à l'oreille,
puis A -1 s repart 1 s derrière, ou DIRECT encore revient au différé avec le même retard. **DIRECT tenu** (0,6 s) arrête
l'enregistrement (le direct simple).

Les **punchs qui rejouent le son** (LOOP, STUTTER, REVERSE, TAPESTOP, HALFSPD) mettent les deux voies en pause tant qu'ils sont tenus :
relâchés, la lecture reprend là où on en était (en différé de la durée du punch).

| Contrôle | Rôle |
|---|---|
| **K1 / K2** | Le volume de A / de B |
| **K3 / K4** | Le filtre DJ de A / de B (à gauche : passe-bas, au centre : coupé, à droite : passe-haut) |
| **Encodeur A / B** | En direct : le gain d'entrée de A / de B (3 dB par cran, 0 à +24 dB) ; en pause ou en différé : sa position. **Poussé** : PAUSE / PLAY |
| **Joystick** | Gauche / droite tenu : le **crossfader** glisse (comme DJ) ; haut / bas : le zoom |
| **Rangée 1** | PAUSE / PLAY de A, de B ; DIRECT A, DIRECT B (tapé : direct / différé, tenu : l'enregistrement arrêté) |
| **Rangée 2** | A -1 s, A +1 s, B -1 s, B +1 s (en différé ; en direct qui enregistre, -1 s repart 1 s derrière) |
| **Rangée 3** | Le crossfader tout à A, au centre, tout à B ; la 4e touche : les deux filtres à zéro |
| **Rangée 4 (tenue)** | Comme DJ : A coupée, B coupée, le crossfader à A, à B, le temps de tenir la touche |
| **B1** | Les deux voies en PAUSE / en lecture ensemble |
| **B2** | Les deux voies en DIRECT (direct / différé) |
| **B3** | Le crossfader de l'autre côté (une transition franche) |
| **F1 / PLAY** | Le mix coupé / rétabli |
| **F2** | Les effets ; **tenu + une touche : le punch FX** |
| **F3** | Inverser les entrées (A = entrée 2 ; d'abord les deux voies en DIRECT) |
| **F4** | Enregistrer le mix sur la carte (REC/MIXnnn.wav, comme DJ) |

## MACHINE — des percussions synthétisées (depuis le 01/12/2026)

D'après l'idée de la machine MACHINEDRUM d'Overtone : une boîte à rythmes dont chaque son est **synthétisé** (aucun sample), en trois
familles. Jouée comme METAL : 16 pads, 16 pas, 8 motifs (le motif 2 : de la house analogique, le 3 : de l'électro FM, le 4 : un groove de
modèles physiques). Sur la piste DRUMS de MASTER.

| Famille | Modèles |
|---|---|
| **Analogique** | KICK, SNARE, CL.HAT, OP.HAT, CLAP, TOM, COWBELL, RIM (comme les boîtes à rythmes analogiques) |
| **FM** | FM KICK, FM SNARE, FM METAL, FM PERC (une porteuse et sa modulante, l'indice qui retombe) |
| **Physique** | PEAU, BARRE, CLOCHE, TUBE (des résonateurs frappés : une membrane, une barre, une cloche, un tube) |

| Contrôle | Rôle |
|---|---|
| **Page SON** (P2 / B3) | TUNE, DECAY, **NIVEAU** (le volume du pad), MODELE |
| **Page TIMBRE** | TON (la brillance), BRUIT (la part de bruit / de la frappe), PUNCH (la chute de hauteur, le clic), DRIVE (saturation) |
| **Joystick, B1-B4** | Comme METAL |

## MOD — des effets qui bougent sur ce qui joue (depuis le 01/12/2026)

D'après les modulations d'Overtone : **16 recettes** sur les touches, chacune un effet de la grille avec un LFO calé sur le tempo. Une
touche allume ou éteint sa recette (4 à la fois) ; l'effet s'allume avec elle. Elles agissent sur **tout ce qui joue** (les séquenceurs
en fond, MICRO, DUO...) et continuent quand on quitte le mode.

| Touches | WOBBLE, SWEEP, DEJA VU, HP SWP / HACHE, POMPE, TREMOLO, PAN / PHASER, FLANGER, CHORUS, DLY WARP / TAPE, CRUSH, RING, REVERB |
|---|---|
| **K1** | La profondeur de la recette touchée en dernier |
| **K2** | Sa vitesse (1/16 à 4 mesures) |
| **K3** | Sa forme (sinus, triangle, carré, hasard, déjà vu) |
| **K4** | Le centre (la valeur autour de laquelle elle bouge : la coupure du WOBBLE...) |
| **B1 / B2** | STOP (tout éteindre), PHASE (remettre les LFO en phase ; ils le sont aussi à chaque début de mesure) |
| **F1** | Lecture / arrêt (l'horloge commune) ; **F3** : les effets |

## METAL — des percussions métalliques FM (depuis le 01/12/2026)

Les percussions de **SOPHIE**, une machine du firmware Overtone (Digitone II), elle-même tirée de *Sophie for Schwung* de
Matt Estela (licence MIT) : des grosses caisses, des métaux, des tuyaux, des éclats et des impacts numériques, tout en
synthèse FM, sans sample. Joué comme SIREN : 16 pads, un séquenceur, 8 motifs. Sur la piste **DRUMS** de MASTER.

| Touches | Rôle |
|---|---|
| **Rangées 1-2** (les 16 pads) | Un pad joue son son et le choisit (KICK, RIM, SNARE, CLAP, SNARE2, 3 toms, charleston fermé, pédale, ouvert, 2 toms, CRASH, HITOM, RIDE) |
| **Rangées 3-4** | Les 16 pas du pad choisi (la 4e = les pas 1-8). **Un pas tenu + P4 / P5 / P6** (HWV2 : K1 / K2 / K3) : sa hauteur (±24), sa durée (x1/8 à x8), son niveau à lui (depuis le 02/12/2026, comme DRUMS ; plusieurs pas tenus : tous). Un pas allumé, appuyé et relâché sans réglage, s'éteint ; un pas avec ses propres réglages est marqué à l'écran et sa touche s'allume en blanc |

| Contrôle | Rôle |
|---|---|
| **P2** (HWV2 : **B3**) | La page : **SON**, **FM**, **GRAIN**, **FILTRE**, **RING** |
| **Page SON** | TUNE (±24 demi-tons), DECAY (la durée, 30 ms à 4 s), MODELE (FUSE, STACK, SPLIT, SHARD, PIPE, BOOM, KICK), COULEUR (les rapports de fréquences : du grave rond au métal) |
| **Page FM** | METAL (la profondeur de FM, la densité), FEEDBACK, SWEEP (une chute ou une montée de hauteur rapide), M.DECAY (combien de temps le métal brille ; AUTO = le contour d'origine) |
| **Page GRAIN** | CRUSH (bits et fréquence d'échantillonnage réduits), DRIVE (saturation), NIVEAU, FB MODE (RAW : l'original ; SMOOTH : un feedback plus fin, des oscillateurs désaccordés) |
| **Page FILTRE** | CUTOFF, RESO, TYPE (LPF, HPF, NOTCH, DJ, BPF), QUEUE (HIT : chaque coup garde ses réglages ; LIVE : les coups qui résonnent suivent les potards) |
| **Page RING** | Un écho très court par coup : TEMPS (0,5 à 30 ms : des résonances métalliques, plus long : des échos), FEEDBACK, MIX (0 = coupé), TON |
| **Joystick seul** | Gauche / droite : la hauteur des coups (±12) ; haut / bas : leur durée (x4 / /4) |
| **B1 / F1** | Lecture / arrêt (l'horloge commune) |
| **B2 / F2** | REC : un pad joué en lecture s'écrit sur le pas le plus proche |
| **B3 / F3** | Effets (tenu : punch) |
| **B4 / F4** | Le motif suivant ; **B4 tenu + un pad de la 1re rangée** : ce motif |

6 sons à la fois au plus ; un pad rejoué reprend son propre son (il coupe sa queue, comme une boîte à rythmes ; depuis le 02/12/2026 : quatre kicks longs de suite sous un gros DELAY grésillaient, le processeur débordé). Le motif 1 est vide, les motifs 2 à 4 donnent des exemples.

## DRUMS2 — DRUMS et METAL dans une seule boîte à rythmes (depuis le 08/12/2026)

Dans l'onglet SEQNC, après MACHN. **16 percussions** : les 8 premières de METAL (KICK, RIM, SNARE, CLAP, SNARE2, LOWTOM, CL.HH,
FL.TOM, en FM) et les 8 de DRUMS (KK1, SN1, CHH, OHH, ZAP, SWP, BLP, RIS). Elles forment deux **banques de 8** sur les touches du bas :
**F4** passe de l'une à l'autre. Les sons de DRUMS2 sont les siens : les régler ne change ni METAL ni DRUMS. Sur la piste **DRUMS** de MASTER.

| Touches / contrôles | Rôle |
|---|---|
| **Les deux rangées du bas** | Les 8 percussions de la banque : une touche joue la sienne (avec son altération) et la choisit |
| **Les deux rangées du haut** | 8 pas du motif de la percussion choisie (allumer / éteindre). **Un pas tenu + K1 / K2 / K3** : sa hauteur, sa durée, son niveau à lui (plusieurs pas tenus : tous) |
| **B1** | Les 8 pas suivants (caché quand le motif n'a que 8 pas) |
| **B2** | Les touches du bas passent aux **altérations** (comme DRUMS) : une touche fait tourner celle qu'arme sa percussion (NRM, 50% = une fois sur deux, RND = hauteur au hasard, DBL = un 2e coup un demi-pas plus tard), posée sur ses nouveaux pas ; **un pas tenu + une de ces touches** : l'altération de ce pas ; **F4 tenu + une de ces touches** : la percussion muette. B2 encore : retour aux percussions |
| **B3** | La page du son : pour une percussion METAL ses 5 pages (SON, FM, GRAIN, FILTRE, RING, comme dans METAL), pour une percussion DRUMS une page SON (PITCH, DECAY, NIVEAU). K1-K4 en règlent les valeurs |
| **F1** | Lecture / arrêt |
| **F2** | REC (une percussion jouée en lecture s'écrit sur le pas le plus proche) ; **F2 tenu + joystick haut / bas** : le motif x2 / /2 (8, 16, 32 ou 64 pas ; la nouvelle moitié est une copie) |
| **F3** | Effets (tenu : punch) |
| **F4** | L'autre banque (METAL ↔ DRUMS) ; **F4 tenu + une touche du bas** : ce motif ; F4 tenu + joystick gauche / droite : motif précédent / suivant, bas : l'effacer |
| **Encodeur B** | Le motif (8 ; en lecture, à la fin de la mesure) ; poussé : l'effacer (après confirmation) |
| **Joystick seul** | Gauche / droite : la hauteur des coups (±12) ; haut / bas : leur durée |

L'écran montre le motif entier de la percussion choisie, en rangées de 8 (1, 2, 4 ou 8 rangées selon sa longueur), la rangée que montrent
les touches marquée d'un triangle ; une altération est écrite dans son pas (5, R, 2). Le motif 1 est vide, les motifs 2 à 4 mélangent
les deux banques.

## POLY — chaque percussion à son propre rythme (depuis le 09/12/2026)

Dans l'onglet SEQNC, après DRUMS2. C'est DRUMS2 (les mêmes 16 percussions, touches, altérations, banques, motifs), mais **chaque
percussion a sa propre longueur et sa propre base de temps** : le kick sur 8 pas, le clap sur 7, le charleston sur 11... Chacune boucle
sur sa longueur : elles ne se retrouvent alignées qu'après de longs cycles (8, 7 et 11 : 616 pas), ce qui donne des rythmiques
impossibles à écrire sur une grille commune. **B3** ouvre d'abord la page **RYTHME** de la percussion choisie :

| Potard | Rôle |
|---|---|
| **K1** LONGUEUR | Son nombre de pas, de 1 à 16 |
| **K2** BASE | La durée d'un pas : 1/16 (double croche), 1/8, 1/4, 1/32, 1/8T, 1/16T (triolets) ; ou **1 MES, 2 MES, 4 MES** : ses pas remplissent exactement 1, 2 ou 4 mesures (4 pas sur 1 mesure contre 3 sur 1 mesure : un « 3 contre 4 ») |
| **K3** DECALAGE | Fait tourner ses pas (et leurs réglages) dans sa longueur |
| **K4** COUPS | Répartit ce nombre de coups le plus régulièrement possible sur ses pas (un rythme « euclidien ») ; ensuite les touches retouchent les pas un à un |

B3 encore : les pages du son, comme dans DRUMS2. L'écran montre les 8 percussions de la banque, une ligne chacune, sur toute la largeur
pour son propre cycle (le pas joué en inversé) ; la percussion choisie est en blanc, les pas montrés sur les touches soulignés. Le motif 2
est l'exemple « kick sur 8, clap sur 7, charleston sur 11, rim sur 5 », le motif 3 une polyrythmie sur une mesure (4, 3, 5 et 7 sur 2
mesures), le motif 4 des triolets contre des doubles croches. Un changement de motif repart du pas 1 pour toutes les percussions.

## LOOP — un looper pour une guitare (ou tout ce qu'on branche) (depuis le 02/12/2026)

On branche un instrument sur l'**entrée 1 ou 2**, on l'entend à travers les effets du synthé, on joue, et **F2** boucle ce qu'on vient
de jouer : **F2** démarre l'enregistrement, **F2** encore l'arrête et la boucle repart aussitôt, à la longueur jouée. Sur la boucle,
**F2** ajoute une **couche** : elle s'enregistre sur tout le tour suivant puis rejoue avec les autres (4 couches en tout). Ensuite on
règle la **taille** (encodeurs) et la **vitesse** (K1, comme une bande : la hauteur et le tempo ensemble). Chaque prise est un fichier
REC/LOOPnnn.wav de la carte SD (il faut une carte). La piste SAMPL de MASTER règle son volume ; la boucle s'arrête quand on quitte le mode.

| Touches / contrôles | Rôle |
|---|---|
| **F1 / PLAY** | Lecture / arrêt de la boucle (depuis le début) |
| **F2** | Vide : enregistrer, puis encore une fois : boucler. Sur la boucle : une nouvelle couche, au début du tour suivant (encore : annulée) |
| **F3** | Les effets (sur l'entrée et la boucle) |
| **F4** | La source : ENTREE 1, ENTREE 2, ou la SORTIE (tout ce qu'on entend : une prise par-dessus la boucle la ré-enregistre) |
| **Encodeur A / B** | Le début / la fin de la boucle (finement ; tourné vite : plus vite). **B poussé** : l'écoute de l'entrée |
| **K1** VITESSE | ±12 demi-tons (x0,5 à x2) |
| **K2** NIVEAU | Le volume de la boucle |
| **K3** ECOUTE | Le volume de l'entrée entendue |
| **K4** GAIN | Le gain de l'entrée (0 à 60 dB) |
| **B1** | La boucle à l'envers |
| **B2** | Retirer la dernière couche |
| **B3** | Tout effacer (B3 encore pour confirmer) |
| **Rangée 1** | Couper / rétablir chaque couche |
| **Rangée 2** | La longueur /2, x2, la vitesse x1, toute la prise |
| **Rangée 3** | Sauter à 0, 25, 50, 75 % du tour |
| **Rangée 4 (tenue)** | La boucle coupée, l'entrée coupée, la demi-vitesse, à l'envers, le temps de tenir la touche |

Sur le premier modèle (sans entrée), la source est la SORTIE : LOOP ré-enregistre ce que jouent les autres modes.

## MASTER — le mixeur

**MASTER** (onglet SEQNC) gère à la fois le **volume de chaque piste** et **son motif**, pour équilibrer et
arranger ce qui joue ensemble (une batterie trop forte sous le FM1, passer la 303 sur son motif 3...). Les volumes
valent dans **tous les modes** et sont gardés à l'extinction.

Les huit pistes : **SYNTH** (les synthés de GrvEP : LPLY, EXP, LIFE, NOOB...), **DRUMS** (les pads : DRUMS, EUCLI, la
boîte à rythmes d'OMNI, les kits générés de FM1), **SAMPL** (les samples de la carte SD ; son motif est celui de
SAMPS), **303** (303S, I303), **FM1** (aussi les accords et le strum d'OMNI), **FM2**, **RACK**, **SIREN** (depuis le
27/11/2026 ; les réglages gardés d'avant sont repris, FM2 et SIREN à 0 dB).

| Commande | Effet |
|---|---|
| **Joystick haut / bas** ou **P2** | Choisit la piste (encadrée à l'écran) |
| **Joystick gauche / droite** | Le motif précédent / suivant de la piste choisie (8 motifs : SAMPL, 303, FM1 comme GEST ; FM2, DRUMS et SIREN les leurs ; FM1, FM2, DRUMS et SIREN changent à la fin de la mesure en lecture) |
| **P1** | Le volume de la piste choisie |
| **P3** | Le tempo (BPM), comme partout |
| **P4 à P7** | Raccourcis : le volume des 4 premières pistes qui jouent (le nom du potard s'affiche devant chacune) |
| **Touches** | Une colonne par piste, dans le même ordre de gauche à droite : appuyer la coupe (MUTE, rouge) ou la rallume |
| **B1** | Lance / arrête les motifs des séquenceurs (l'horloge commune) |
| **B4** | Remet la piste choisie à 0 dB |

Chaque volume va de **-36 dB (OFF)** à **+12 dB**, 24 dB par tour. À l'écran, une piste qui joue en ce moment a son
nom en inversé, son motif (M1 à M8) à côté, et une barre montre son niveau ; sur les touches, chaque colonne est un
vu-mètre. Les raccourcis P4-P7 suivent les pistes qui jouent, mais ne changent pas pendant qu'on les tourne.

À savoir : DRUMS et SAMPL passent par le même lecteur. Leur réglage s'applique au coup suivant ; un long sample
déjà lancé (le morceau de DJ, une touche de SAMPL) le prend dès que son volume est renvoyé.

## Samples & granulaire

**SAMPLE** (lecture directe de fichiers SD sur le clavier), **STONE** (un seul sample SD
réparti/pitché sur tout le clavier), **GRANU** (un seul son en grains : voir la section GRANU ; l'ancien GRANULAR2 multi-échantillon a quitté le menu
le 08/12/2026).

**STONE sur le synthé à 20 touches** (depuis le 02/12/2026) : l'**encodeur A** déplace la portion jouée dans le sample (un pixel de
l'écran par cran : plus on zoome, plus c'est fin ; tourné vite, 8 fois plus), l'**encodeur B** est le **zoom** : tourné à droite, la
portion raccourcit autour de son centre et la vue zoome avec elle (à gauche : elle s'élargit). **Le poussoir B** ouvre la liste des
fichiers : B la parcourt, poussé encore il charge le fichier (et rend la position / le zoom aux encodeurs).
**Zoom défilant** : le joystick en haut / en bas zoome encore plus près (x2 à x16) ; la vue suit la tête de lecture tant qu'une note
joue, la tête est dessinée.

**Longs fichiers (un morceau MP3 entier) dans STONE et GRANU**, comme dans DJ :

- Le premier chargement d'un MP3 le convertit une fois (environ 1 minute pour un morceau
  de 3 minutes sur la carte) : l'écran affiche « Chargement... 12.3s » (secondes déjà
  converties) ou l'erreur. Les fois suivantes, il se charge en une seconde environ.
- La fenêtre jouée (STONE) ou la tranche touchée en dernier (GRANU) se règle en secondes :
  **P4** début, **P5** fin, **P6** position, **P7** taille (16 fois plus petite ou plus grande
  par tour, jusqu'à 10 ms). Les pas suivent la taille de la fenêtre : un grain de 50 ms se
  règle aussi finement qu'un sample court.
- Le **joystick gauche / droite** fait voyager la fenêtre dans le morceau, jusqu'à 12 s par
  seconde à fond.
- Quand la fenêtre est petite, la forme d'onde zoome dessus, et une bande dessous montre où
  elle est dans le morceau.
- Une fenêtre loin du début du fichier démarre avec un léger retard (le temps de lire la
  carte, quelques dizaines de ms).

## Modes expérimentaux / génératifs

**EXP**, **EXP2**, **EXP3**, **LIFE**, **SWARM** — voir le zoom dédié ci-dessous.

## Utilitaires

**LIGHT**/**LIGHTPLAY**/**LANIM**/**ANIM** (light shows et animations), **VID**
(lecteur MEDIA 1-bit — vidéos `.bvid`, photos, **`.gif` animés** convertis automatiquement,
aperçu audio `.wav`/`.mp3`), **MIDI** (périphérique MIDI USB), **PCMCLEAN** (nettoyage du cache SD), **IMPORT** (Android : import de
fichiers depuis le téléphone), **BATTERY**/**SYSINFO** (diagnostics). DIAG (menu SD) montre en continu :
- la mémoire libre (PSRAM et interne, avec son minimum depuis le démarrage) ;
- la charge du son ;
- la marge de pile des tâches ;
- la première erreur du démarrage, s'il y en a eu une. Une telle erreur s'affiche aussi 6 secondes au démarrage
  (« BOOT ERREUR »).

\newpage

# Zoom : les modes expérimentaux et génératifs

Philosophie commune à cette famille : produire des sons et des rythmes intéressants
**sans connaissance de théorie musicale** — on manipule un système (physique, cellulaire,
comportemental) et on écoute ce qu'il en ressort, plutôt que de « jouer » des notes au
sens classique. Ils s'opposent en cela à des modes comme SYNTH ou 303S, plus proches
d'un instrument traditionnel.

## EXP — Thérémine

Le joystick pilote une position continue : l'axe Y choisit la hauteur (quantifiée à la
gamme choisie), l'axe X la vitesse d'un arpège automatique. Les colonnes de la grille
choisissent forme d'onde, enveloppe, mode d'arpège, gamme, octave et un masque d'effets.

## EXP2 — PolyBounce

Jusqu'à 4 balles rebondissent dans un polygone tournant (3 à 8 côtés) avec une vraie
simulation physique (gravité pilotée au joystick, rebonds élastiques, collisions entre
balles). Chaque rebond sur un bord déclenche une note dont la hauteur dépend du bord
touché.

## EXP3 — Orbital

8 balles (une par colonne du clavier) orbitent autour d'un centre, chacune sur l'un des
4 rayons disponibles, à une vitesse angulaire liée au BPM. Franchir une zone de
déclenchement fixe joue une note — plus l'orbite est « rapide » (rayon intérieur), plus
elle déclenche souvent.

## LIFE — Jeu de la vie de Conway *(nouveau)*

La grille de touches devient un automate cellulaire : chaque case est vivante ou morte,
et évolue selon les règles classiques du Jeu de la vie (une cellule vivante avec 2 ou 3
voisines vivantes survit, une cellule morte avec exactement 3 voisines vivantes naît) —
avec une variante « HighLife » disponible en plus de la règle classique. La grille est
torique : les bords se rebouclent, pas de bordure morte sur un petit plateau 4×8.

- **Appuyer sur une touche** fait naître ou meurt une cellule (ensemencement manuel).
- Chaque **colonne** correspond à un degré de gamme, chaque **ligne** à une octave.
- Seules les **naissances/morts** déclenchent une note (pas chaque cellule vivante à
  chaque cycle), et une seule voix sonne par colonne à la fois — le résultat reste
  musical même quand la grille est très active.
- Pots : variante de règle, vitesse des cycles (calée sur le BPM), réensemencement
  aléatoire à une densité choisie, style d'enveloppe.

*Astuce* : ensemencez une petite zone dense au centre et laissez tourner — la plupart
des configurations aléatoires finissent par se stabiliser ou s'éteindre après quelques
dizaines de cycles ; réensemencez (pot dédié) pour relancer une texture différente.

## SWARM — Essaim de boids *(nouveau)*

Un essaim de jusqu'à 8 « boids » (agents autonomes) se déplace selon les trois règles
classiques du flocking : **cohésion** (se rapprocher du centre du groupe local),
**séparation** (éviter de se percuter), **alignement** (adopter la vitesse moyenne du
voisinage) — un comportement de groupe organique et imprévisible, différent du rebond
rigide d'EXP2.

- Le **joystick** pilote une zone d'attraction qui attire doucement l'essaim et sert de
  zone de déclenchement : chaque boid qui y entre joue une note.
- **Appuyer sur une touche** de colonne active/désactive le boid correspondant.
- Pots : équilibre cohésion/séparation (essaim compact ou dispersé), vitesse maximale,
  force d'attraction du joystick, taille de la zone de déclenchement.

*Astuce* : bougez le joystick lentement en cercle pour « rassembler » l'essaim et
obtenir des déclenchements de notes en rafale groupée, plutôt qu'éparpillés.

\newpage

# Pour aller plus loin

- `structure/SOFTWARE.md` — architecture logicielle détaillée, pour qui veut modifier
  le firmware.
- `README.md` — instructions de build pour les trois cibles (ESP32, simulateur
  desktop, Android).
- Le simulateur desktop ouvre en plus deux fenêtres d'analyse audio (spectrogramme et
  courbe EQ temps réel) très utiles pour régler un filtre ou un effet à l'oreille *et*
  à l'œil — voir le README pour les détails.

Bon jeu !
