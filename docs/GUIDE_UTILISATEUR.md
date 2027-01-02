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
| **La barre F1-F4** | Dans la bande du bas, une ligne « 1 PLAY  2 REC  3 FX  4 … » résume ce que font F1-F4 dans le mode en cours (les modes qui les montraient déjà en haut, comme FM1, gardent leur ligne). |
| **B1, B2, B3** | Les boutons du mode en cours ; la bande du bas de l'écran dit ce que chacun fait. Dans les séquenceurs (DRUMS, POLY, SAMPS, SIREN) : **B1** = les pas 1-8 / 9-16, **B2** = les 2 rangées du bas : les drums (ou pads, parties) ou leur 2e fonction (altérations, mutes, pads 9-16), **B3** (DRUMS) = la page du son. Dans les autres modes à touches : **B1** = l'autre moitié des 32 touches de l'ancien synthé. |
| **Encodeurs** | **A** tourné = **le tempo** (1 BPM par cran, même en tournant vite) ; **poussé = le menu** (l'ouvre ; dedans : retour aux onglets, puis le referme). **B** tourné = **le pattern** du mode (DRUMS, POLY, SIREN, 303S, SAMPS ; en lecture, il change à la fin de la mesure), dans les autres modes sa page / sa sélection (l'ancien P2) ; **poussé = « SUPPRIMER PAT X »** : poussé une 2e fois, le pattern est effacé ; n'importe quelle autre touche, un bouton, l'encodeur A ou tourner B retire le message sans rien effacer. Dans un mode sans pattern, B poussé = l'action du mode (l'ancien clic du joystick). **FM1 / FM2** : B tourné = **l'instrument**, poussé = la catégorie suivante ; **B1 / B2** = le pattern précédent / suivant (en lecture, à la fin de la mesure), **B3** = « SUPPRIMER PAT X » (B3 encore : effacé ; une autre touche : annulé). Dans le menu : B tourné se déplace, poussé valide. |
| **Les 16 touches** | Dans les séquenceurs : en haut 8 pas du drum choisi, en bas les 8 drums (les toucher les joue et les choisit). Dans les autres modes, la moitié de l'ancienne grille (B1 : l'autre). |
| **Les modes mélodiques** (FM1, FM2, LPLY, I303, RACK, SYNS) | Les touches sont en quartes, comme les cordes d'une basse : en bas à gauche la note la plus grave, un demi-ton vers la droite, une quarte (5 demi-tons) une rangée plus haut. 19 notes. |
| **RESET** (onglet AUTRE, synthé à 20 touches) | Redémarre le synthé dès qu'on le choisit (« REDEMARRAGE ») : les réglages en attente sont d'abord enregistrés. Utile quand quelque chose est resté bloqué. |
| **INPUT** (onglet AUTRE) | Un mode de vérification : chaque contrôle par son nom et son état, en direct (touches, F1-F4, PLAY / B1-B3, encodeurs, joystick, potentiomètres). Le poussoir de l'encodeur A pour en sortir. |
| **Les couleurs des potentiomètres** | Chaque potentiomètre a sa couleur, la même sur sa LED et à l'écran pour ce qu'il règle : **K1 rouge, K2 jaune, K3 vert, K4 bleu**, R1 cyan, R2 violet, R3 rose, VOLUME blanc. Dans FM1, la ligne rouge est celle de K1, la jaune celle de K2... L'écran les nomme K1-K4 (P4-P7 sur l'ancien synthé). |
| **VOLUME** | Le volume général, là où est le bouton. |
| **K1-K4** (= P4-P7) | Les paramètres du mode. Le potentiomètre n'agit qu'une fois **passé par la valeur actuelle** (rien ne saute) : tant qu'il ne l'a pas rattrapée, sa LED est faible ; ensuite elle brille selon la valeur. Changer de pad, de partie ou de mode peut le « lâcher » : il suffit de le ramener sur la nouvelle valeur. Une fenêtre rappelle la valeur tournée, sauf dans les modes qui affichent déjà K1-K4 à l'écran (FM1, DX7, DRUMS, SIREN, MPC, RACK, SAMPL, SLICER...). |
| **R1** (LED cyan) | Le filtre DJ, dans tous les modes : à gauche un passe-bas, au centre rien, à droite un passe-haut. |
| **R2** (LED violette) | La réverbe, dans tous les modes : à 0 elle est coupée. |
| **R3** (LED rose) | Le delay, dans tous les modes : à 0 il est coupé. |
| **Encodeurs A / B** | A : le tempo et le menu ; B : le pattern (ou la page) et sa suppression. |
| **VU-mètre** | Le niveau de sortie. |
| **DUO** (onglet SAMPL) | Une table de mixage pour deux appareils branchés : voir « DUO » plus bas. |
| **LIGNES** (onglet SAMPL) | Les deux entrées audio en même temps, chacune son gain et sa propre chaîne d'effets : voir « LIGNES » plus bas. |
| **LOOP** (onglet SAMPL) | Un looper : on branche une guitare, on joue, on boucle ce qu'on vient de jouer et on ajoute des couches : voir « LOOP » plus bas. |
| **GENE** (onglet GENER) | Un générateur de musique génétique : voir « GENE » plus bas. |
| **MICRO** (onglet SAMPL) | L'entrée audio du synthé (micro / entrée ligne) et **16 samples, un par touche**. **F1** : PLAY du motif, **F2** : son REC (depuis le 22/12/2026, voir « SAMPL — jouer et enregistrer un motif » ; l'écoute de l'entrée est F4 > ECOUTE) ; **F3** : les effets (menu FX, punch), sur l'écoute comme sur les samples ; **F4** : l'entrée 1 ou 2. **Enregistrer** : F4 > **REC ENTREE** arme REC, puis la touche choisie enregistre tant qu'elle est tenue (tapée brièvement : l'enregistrement continue jusqu'à F2 ou cette touche). Chaque prise est un fichier REC/MICnnn.wav de la carte SD ; les touches et leurs réglages sont retrouvés au retour dans le mode. **Jouer** : une touche tenue joue son sample. Une prise est **jouable dès la fin de l'enregistrement**, comme sur un sampler. **Manipuler** (page SAMPLE, la touche touchée en dernier) : **l'encodeur A** règle le début, **l'encodeur B** la fin, finement (tourné vite : 8 fois plus) ; l'écran **zoome** sur la portion jouée (plus elle est courte, plus le zoom est fort ; « x4 » = le zoom, la ligne du haut = où l'on est dans le sample). **B1** : le mode de lecture (normal, reverse, loop, loop reverse) ; **B2** : REC ; **B3** : supprimer le sample (une 2e fois B3 pour confirmer, n'importe quelle autre touche pour annuler ; le fichier est effacé de la carte). Les potentiomètres : **K1** le début, **K2** la longueur, **K3** la hauteur (±12 demi-tons), **K4** le mode. **Le poussoir de l'encodeur B** passe à la page ENTRÉE : **K1** le gain du micro, **K2** le volume d'écoute, **K3** le canal (gauche, droite, les deux), **K4** l'**anti-larsen** : un filtre qui coupe les aigus de l'écoute seulement (4 kHz au départ, de 800 Hz à OFF ; l'enregistrement n'est pas filtré). Une prise faible sonne aussi fort qu'une forte (remontée à -1 dB à la lecture). La barre en haut de l'écran montre le niveau d'entrée ; sur la page ENTRÉE et pendant un enregistrement, un **oscilloscope** montre le son qui arrive à l'entrée (la forme d'onde, calée pour rester immobile sur un son tenu). Le volume master règle aussi l'écoute. **Zoom défilant** : le joystick en haut / en bas zoome plus près (x2 à x16) ; la vue suit alors la tête de lecture pendant que la touche joue, sinon elle reste sur le bord (début ou fin) réglé en dernier, où les encodeurs règlent plus finement. |
| **L'écran couleur** | Chaque mode a sa couleur (son titre, les cases du menu, les maisons du menu JEU) ; le menu JEU est dessiné en couleur : la mer, les îles, les villages, le personnage ; dans DRUMS, chaque partie a la sienne et le pas joué est en blanc. La bande du bas montre le tempo, la lecture et ce que font B1-B3. |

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
| **P1 (Volume)** | Dans le menu principal : le volume général. Dans un mode qui a sa piste dans MASTER (DRUMS, 303S, I303, FM1, FM2, SAMPS et les modes de samples, RACK, SIREN, NOOB) : le volume de cette piste, le même que la ligne de MASTER ; ce que les autres séquenceurs jouent derrière garde son niveau, et la piste garde le sien dans tous les modes. Dans les autres modes : le volume de ce mode. |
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

## Les motifs longs (FM1, depuis le 25/11/2026)

Une batterie de 16 pas sous une mélodie de 64 ou 128 : chaque motif a **sa propre longueur** et boucle dessus, sur
l'horloge commune. Le geste vient des machines qui le font bien (le « duplicate » d'Ableton, les pages des Elektron
et de l'Electribe), et dans FM1 c'est **B2 tenu + le joystick**.

| Geste (B2 tenu) | Effet |
|---|---|
| **Joystick en haut** | **x2** : le motif double, sa 2e moitié est une **copie** de la 1re. On part d'une boucle de 16 pas, on double, puis on change la 2e moitié : la variation sans tout réécrire. |
| **Joystick en bas** | **/2** : le motif est deux fois plus court. Rien n'est perdu : la partie cachée revient au x2 suivant (au lieu d'une nouvelle copie). |
| **Joystick à droite** | La **page** suivante (16 pas chacune). En **SUIVI** (au départ, et à chaque changement de motif), l'écran et les touches montrent la page qui joue ; depuis SUIVI, le joystick va à la page voisine de celle affichée, et après la dernière il revient en SUIVI. À gauche, la page précédente. |

- **FM1** : 16, 32, 64 ou 128 pas. Le **joystick seul**, sans aucune touche tenue, déplace le curseur pas à pas et la page suit (haut / bas : le motif) ; une note tenue, le joystick revient au son (bend, filtre). Sous les 16 pas de l'écran, une case par page : pleine, la page affichée ; un
  trait dessous, celle qui joue. En REC à l'arrêt, choisir une page y met le cadre d'enregistrement (la prochaine
  note va sur son 1er pas).
- **Plusieurs notes sur un même pas** (FM1, DX7, RACK, SERUM, depuis le 25/12/2026) : le pas retient **l'ordre dans lequel
  elles ont été jouées**, et la relecture les rejoue dans cet ordre. Sur un son à glisse (ACID 303, REESE...), la note jouée en
  premier glisse vers la suivante, comme au jeu. Rejouer une note déjà présente la fait passer en dernier.
- **DRUMS** : de 8 à 64 pas, par **F2 tenu + le joystick** en haut / en bas (voir « DRUMS »).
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
- **SAMPL** : tout ce qui joue des fichiers de la carte SD (SAMPL, STONE, GRANU, DJ, SLICER ; BREAK est dans SLICER, B3 ; BEAT est supprimé : ses séquences sont celles de SAMPL).
- **GENER** : les modes génératifs et expérimentaux (GENE, EXP ; NOOB, LIFE, SWRM, GEN, EXP2 et
  EXP3 n'y sont plus).
- **SEQNC** : les séquenceurs (DRUMS, DRUMS2, SAMPS, SIREN, GEST, sur le synthé à 20 touches MPC, et MASTR). Depuis le 18 décembre, POLY et EUCLI sont dans DRUMS (le mode POLY du menu F2, voir « DRUMS en POLY »). Depuis le 9 décembre, DRUMS réunit à lui seul les anciens DRUMS (à la Electribe), METAL, MACHINE, ALEA et TRIG ; FM1 et DX7 sont dans SYNTH ; 303S et GEST2 ne sont plus au menu.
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
- **EUCLI** a été supprimé le 18/12/2026 : ses rythmes euclidiens se font dans **DRUMS en POLY** (K3 REMPLISSAGE,
  K4 ALTERATION), percussion par percussion, chacune sa longueur.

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

Dans l'onglet AUTRE (l'ATELIER de la carte). Huit cartes sur le 1er prototype, quinze sur le 2e, chacune avec son icône animée (cinq à la fois : la liste défile) :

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
| **EQ SPK** (2e prototype) | L'égaliseur du haut-parleur, toujours actif : à droite (ou B1, ou B poussé) sa page s'ouvre, avec sa courbe : **ACTIF**, **COUPE-BAS** (OFF, 60 à 800 Hz : le petit haut-parleur ne rend pas le grave, le couper lui évite de saturer), **MEDIUM** (dB et sa fréquence), **AIGUS** (dB à partir de sa fréquence), **BRILLANCE** (au-dessus de 10 kHz), **CALIBRATION** (le mode HP). Dans la page : le joystick (haut / bas) ou l'encodeur B tourné choisit la ligne, le joystick (gauche / droite) ou K1 la valeur, **B2** compare sans égaliseur (A/B), **B3** les valeurs d'usine de la page, **F4** celle de la ligne, **B1** ou B poussé revient ; les touches jouent les drums de DRUMS pour écouter | tout de suite |
| **EQ JACK** (2e prototype) | L'égaliseur du casque, pareil (**ACTIF**, **COUPE-BAS** OFF / 20 à 200 Hz, **GRAVES**, **MEDIUM**, **AIGUS**). Un seul convertisseur sert les deux sorties : il ne s'entend qu'avec SORTIES sur **JACK SEUL** (sinon le casque entend celui du haut-parleur ; la page dit lequel joue) | tout de suite |
| **REC CANAUX** (2e prototype) | **MONO** / **STEREO** : les .wav enregistrés (SAMPL, LOOP, SLICER, ENREGISTRER L'ENTREE, DJ, REC). L'entrée est en stéréo quand son canal est sur les deux entrées, sinon le même son des deux côtés ; les pistes de REC restent en mono | à la prise suivante |
| **REC FREQUENCE** (2e prototype) | 44,1 / 32 / 22,05 / 16 / 11,025 / 8 kHz : plus bas, des fichiers plus petits et un son plus sourd, « lo-fi ». Jamais plus que le son lui-même : en ECO, on enregistre à 16 kHz | à la prise suivante |
| **CANAUX AUDIO** (2e prototype) | **STEREO** (d'usine) / **MONO** : en MONO, tout le son est mélangé sur un seul canal juste après le mix, et la suite (les effets de F3, l'égaliseur du haut-parleur, le limiteur) ne calcule plus qu'un côté : un peu moins de calcul, surtout avec DRIVE, TAPE, FILT, SAT ou RESO allumés (environ moitié moins pour ceux-là). Le haut-parleur, qui ne joue que le canal gauche, reçoit alors aussi ce qui était à droite (une charley de DRUMS2 panoramiquée, par exemple). Au casque, plus d'image stéréo : un chorus, un phaser ou un delay ping-pong se replient au milieu (le phaser y perd un peu de volume). Les .wav enregistrés gardent leur réglage (REC CANAUX), mais ils contiennent alors deux fois le même son | tout de suite |

Les profils de qualité :

| Profil | Ce qui change |
|---|---|
| **ECO** | Tout le son calculé à 16 kHz au lieu de 44,1 : bien moins de calcul partout (plus de voix, plus d'effets en même temps), les aigus coupés au-dessus de ~7 kHz (un son plus sourd, « lo-fi »). Les percussions Braids du RACK et quelques textures (DUST, TWIN) y résonnent un peu plus longtemps. Le changement se fait une seconde après avoir choisi, sans redémarrer : un court silence, les notes tenues s'arrêtent, les effets et les instruments FM1 / FM2 restent réglés ; le son propre d'un mode (303, synthé) est renvoyé quand on y entre. |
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
| B2 CONFIG | Tout le projet, **avec une capture de l'écran** (`ecran.bmp`, pour s'y retrouver sur l'ordinateur) : le mode où tu es, les instruments choisis et leurs potards, tous les patterns de tous les séquenceurs, les réglages des pads, les touches de SAMPL, les fichiers de SLICER, GRANU et LOOP, les FX allumés et leurs réglages, les LFO, le mixeur, les automations, le RACK, le tempo. |
| B3 NOUVEAU | Ferme le projet ouvert : la prochaine CONFIG (ou la prochaine prise) fait un nouveau dossier. Ce qui est chargé et ce qui joue ne change pas. |
| B (encodeur) ou F4 | La liste des projets, pour en charger un. |

Une touche, F1, F2, F3 ou l'encodeur A poussé referme le panneau sans rien faire d'autre.

**Un projet = un dossier** (depuis le 2/1/2027). La première CONFIG (ou la première prise du panneau) crée `/PROJETS/P001`, `P002`... avec
**un nom de deux mots tiré au sort** (par exemple « TIGRE SOLAIRE »), affiché en haut du panneau. Ce projet **reste ouvert** : B2 le met à
jour (la config d'avant est gardée dans `projet.bak`), et **tout ce que tu enregistres ensuite va dans son dossier**, quel que soit le mode :
les prises de SAMPL (`MIC001.wav`), de SLICER (`SLICE001.wav`), de LOOP, de GRANU, l'entrée enregistrée depuis un navigateur (`IN001.wav`), les
mix de DJ, DUO et LIGNES (`MIX001.wav`), les prises et les boucles du panneau (`PRISE001.wav`, `BOUCLE002.wav`). Sans projet ouvert (à
l'allumage par exemple), elles vont dans `/REC` comme avant. Charger un projet l'ouvre.

- **Les sons enregistrés avant la CONFIG** suivent : ceux que le projet utilise (dans `/REC` ou dans un autre projet) sont **copiés** dans le
  dossier (« COPIE SONS 2/5 » ; tu peux continuer à jouer). Les originaux restent. Les sons de ta bibliothèque ne sont pas copiés ;
  `infos.txt` en donne la liste.
- **Réutiliser les sons** : les navigateurs de SAMPL, SLICER, GRANU, DJ et SAMPS s'ouvrent d'abord sur le dossier du projet.

**Une seule boucle : B1 deux fois** (vite) dans le panneau. Au lieu d'une prise libre, le synthé enregistre **exactement une boucle** du
motif du mode (8, 16, 32 ou 64 pas) : en lecture, il attend le début du motif (« REC 0/16 ») puis enregistre jusqu'à « 16/16 » et
s'arrête seul ; à l'arrêt, PLAY joue un premier tour pour lancer les sons, et le deuxième est enregistré : la boucle se rejoue sans raccord audible. Si plusieurs pistes jouent (par exemple FM1 + DRUMS), tu obtiens `BOUCLE001.wav` et un
fichier par piste (`BOUCLE001_FM1.wav`, `BOUCLE001_DRUMS.wav`...). Chaque prise a son numéro : aucune n'en remplace une autre.

**Réutiliser la prise dans SLICER ou SAMPL** (depuis le 27/12/2026) : le navigateur de SLICER propose **la dernière prise en premier**
(une ligne jaune sous ENREGISTRER L'ENTREE, « EN COURS » tant qu'elle s'enregistre). Tu peux la choisir **pendant** l'enregistrement :
SLICER (ou la touche de SAMPL) affiche « PRISE EN COURS... CHARGE A LA FIN DE LA PRISE » et la charge entière dès qu'elle est finie,
sans conversion ; une boucle change de nom à la fin (`PRISE` devient `BOUCLE`), il la suit. Une boucle est coupée **sur ses pas** (« GRILLE » en
haut, des repères sous la forme d'onde) : chaque tranche commence pile sur un pas du motif. La prise est rejouée au volume où tu l'as
entendue.

**PLAY joue le premier pas tout de suite** (depuis le 27/12/2026) : avant, le premier temps d'un motif (le premier kick, le premier
clic du métronome) n'était entendu qu'au tour suivant, et une boucle armée à l'arrêt commençait par un silence.

**LOAD**, le gestionnaire de presets (onglet AUTRE, juste après PARAM), liste tes presets par leur nom, le plus récent en haut, avec
la capture d'écran du preset choisi à droite, son dossier, son mode et son nombre de sons. L'encodeur B, le joystick
(haut / bas) ou les touches choisissent.

| Bouton | Ce qu'il fait |
|---|---|
| B1 CHARGER (ou B poussé, ou la même touche une 2e fois) | Tout revient comme au moment de l'enregistrement et tu te retrouves dans le mode où tu étais. |
| B2 NOMMER | Renomme le preset en choisissant **deux mots** : un nom (encodeur A) et un adjectif (encodeur B), parmi 134 de chaque, dans l'ordre alphabétique (tourne vite pour avancer 4 par 4). Le joystick marche aussi : gauche / droite choisit la roue, haut / bas le mot. **B1 OK** (ou B poussé) garde le nom, **B2 HASARD** en tire deux au sort, **B3 ANNULER** revient sans rien changer. |
| B3 SUPPR | Demande « SUPPRIMER ? » : **B3 encore** efface le dossier du preset sur la carte (sa config, sa capture **et tous ses sons**, leur nombre est affiché) ; n'importe quoi d'autre annule. |

Pas encore enregistré : les fichiers de DJ, et les modes DR2 et I303.

## L'automation : PLAY tenu + un potard (depuis le 3/12/2026)

Un « LFO manuel » : **tiens PLAY et tourne un potard** (K1-K4) : son mouvement est enregistré, puis rejoué **en boucle** dès que PLAY est
relâché. La boucle suit le tempo : **le nombre de temps où PLAY a été tenu**, arrondi au temps supérieur (8,1 temps donnent 9 temps ; 16 au plus). Plusieurs potards
peuvent être enregistrés en même temps (8 automations au plus).

- Elle **reste sur son paramètre** : celui du mode, du pad, de la page (ou de l'effet ouvert dans la grille FX, ou du pas tenu) où elle a été
  enregistrée ; elle continue en fond quand tu choisis un autre pad ou un autre mode. Exemples : la COULEUR d'un drum METAL de DRUMS, le TUNE d'un
  autre, un réglage d'un effet, un bouton d'un instrument de FM1.
- **Dans DRUMS, le joystick aussi** : PLAY tenu + le joystick (seul) enregistre la hauteur (JX) et la durée (JY) des frappes ; rejouées
  tant que le joystick est au centre (le bouger reprend la main), en fond dans les autres modes aussi.
- Enregistrer à nouveau le même paramètre remplace son automation.
- L'automation reste sur **le paramètre enregistré**, pas sur le potard : change de page, de module ou de pad (ONDE, SERUM, MPC, SLICER, la
  grille FX…), elle continue sur son paramètre et le potard règle celui de la page affichée (depuis le 1/1/2027).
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
| SAMPS | Lecture · REC / Auto 8 · FX · Pas / Fichiers | Vue FICHIERS : le joystick seul parcourt les fichiers ; vue PAS : B4 tenu, le pad |
| GEST, GEST2 | Lecture · Loop / Live · FX · Copie | GEST2 (303) : B2, onde et octave |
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

### L'arpégiateur (F4 tapé deux fois)

Dans FM1, DX7 et RACK, **F4 tapé deux fois** ouvre le panneau **ARPEGE** (l'octave changée par le premier appui
revient comme avant). L'encodeur B (ou le joystick haut / bas) choisit la ligne, l'encodeur A (ou le joystick gauche /
droite) sa valeur, B enfoncé passe à la suivante ; F4 ou A enfoncé le ferme, et les touches jouent pendant qu'il est ouvert.
- **MODE** : OFF, HAUT, BAS, HAUT-BAS, ALEA (au hasard), ORDRE (dans l'ordre où les touches ont été pressées), ACCORD
  (toutes les notes ensemble à chaque pas).
- **VITESSE** : 1/4, 1/8, 1/8T (triolet), 1/16, 1/16T, 1/32, sur le tempo (calé sur le séquenceur quand il joue).
- **OCTAVES** : l'arpège monte sur 1 à 4 octaves.
- **GATE** : la durée de chaque note, de 10 à 100 % du pas.
- **LATCH** : les notes continuent une fois les touches lâchées ; une nouvelle touche après les avoir toutes lâchées
  commence un nouvel arpège.

Quand le mode n'est pas OFF, les touches tenues forment l'arpège (avec un ACCORD de la gamme : les notes de l'accord de la
touche). En enregistrement (F2), ce sont les notes des touches (la base) qui s'écrivent sur le motif ; l'arpège les transforme à
la lecture. Les réglages sont gardés.

**L'arpège continue hors de son mode** : les notes latchées et le motif de la piste (FM1, DX7 ou RACK) continuent d'être arpégés
quand on passe dans un autre mode ou au menu. Une touche jouée dans un autre mode à arpège (DX7 après FM1, par exemple) lui
passe l'arpège ; ARPEGE sur OFF l'arrête.

### Le tempo tapé (F2 tapé deux fois > TAP BPM)

Dans le panneau BEAT (F2 tapé deux fois, dans tous les modes à séquenceur), la ligne **TAP BPM**, juste avant METRONOME : tapez le
rythme sur **n'importe laquelle des 16 touches** (elles ne jouent pas de note sur cette ligne) ou en **poussant l'encodeur B**. Dès le
3e tap, le tempo est réglé sur la moyenne de vos derniers taps (jusqu'à 8) ; la ligne affiche le nombre de taps et le tempo trouvé.
Une pause de plus de 2 secondes, ou un tap très en avance / en retard sur les autres, commence une nouvelle série. Si la lecture
tourne, chaque tap à partir du 3e **cale aussi les temps** de la groovebox sur les vôtres : tous les séquenceurs (DRUMS, FM1, MPC...)
suivent. Seul le temps est calé, pas le « 1 » de la mesure. L'encodeur A (ou le joystick à gauche / droite) règle le tempo à 1 BPM près.
Sous l'horloge MIDI d'un ordinateur, la ligne affiche MIDI et ne change rien.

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
| **DRIVE** : **OVRD** (façon Tube Screamer : les graves gardés propres, les médiums saturés en douceur, la bosse des médiums), **DIST** (façon RAT : gain énorme, l'ampli op qui s'assombrit à fond, diodes dures), **FUZZ** (façon Big Muff : deux étages qui écrêtent, médiums creusés, épais), **FOLD** (l'onde repliée sur elle-même, métallique), **TUBE** (deux triodes : asymétrique, qui « respire » avec le jeu), **TAPE** (bande : les aigus saturent d'abord, plus sombre, bosse dans les graves) ; **le volume ne change pas** (comparé comme l'oreille l'entend), **Drv à 0 = le son d'origine**, Drv règle le grain, Tone la brillance | **DELAY** : Lvl, Div (1/16 à 1/2), FB, Typ **CLEAN** / **TAPE** (sombre, qui pleure) / **RESO** (l'ancien RESECHO, feedback près de l'auto-oscillation) | **TAPE** : bande usée, Wow (pleurage lent), Flut (scintillement), Age (plus sombre, saturé, souffle), Mix | **SLICER** : découpe rythmique sur 16 pas, Div (1/32 à 1/4), Pat (PLAIN, OFFBEAT, 3+1, CLAVE, SKIP, BREAK, TRIPLE, HALF), Dep, Len |
| **REVERB** : Lvl, Live, Damp, Xover | **EQ** : Low, Mid, Hi, MidF (fréquence du médium) | **TREMOLO** : Rate (1/32 à 1 mesure, sur le tempo), Dep, Shape SIN / TRI / SQR, Mode TREM / PAN | **DUCK** : la « pompe » sidechain sur le temps, Div (1/8, 1/4, 1/2), Dep, Rel |
| **CHORUS** : Lvl, Mode I / II / I+II | **PHASER** : Lvl, Rate, Dep, FB | **RINGMOD** : Freq, Mix, Mode RING / SHFT+ / SHFT- (décalage de fréquence) | **RESO** : résonateur accordé sur une note (Note, FB, Damp, Mix) : batterie et nappes « chantent » |

Retirés le 2026-11-16 : **RES** et **RESECHO** sont les types TAPE et RESO de DELAY, **REP** est le type FOLD de
DRIVE, **BITCRS** (qui n'était qu'un repli très fort, +10 dB) est remplacé par CRUSH. Dans **RACK**, l'octave se
règle avec le **joystick haut / bas** pendant que la grille FX est ouverte (les cases OCT- / OCT+ ont laissé la
place aux FX).

**Trop de FX à la fois** : le processeur a un budget par bloc de son, et chaque FX en prend une part (la réverbe,
le flanger, RESO et DRIVE le plus ; CRUSH, SLICER et DUCK presque rien). Quand un nouveau FX dépasserait ce budget,
il est refusé et « FX REFUSE CPU nn% » s'affiche : coupe un FX ou joue moins de notes.

### Choisir ses 16 effets, RAND, et les effets dans RACK (depuis le 19/12/2026)

La grille de F3 n'est plus figée : ses 16 cases piochent dans une **bibliothèque** plus longue — les 16 effets ci-dessus,
**RAND**, et les effets de RACK (**SPECTRAL**, **ENSEMBLE**, **HADAMARD** (réverbe), **REPEAT**, **EROSION**, **GLITCH**).
Le mode **FX** (onglet AUTRE) les range : une touche choisit la case, **l'encodeur B** (ou le joystick haut / bas) change son
effet (un effet déjà placé ailleurs échange sa place), **B3** l'écoute (allumé / éteint), **B2** ouvre la grille de F3 pour essayer,
**B1** deux fois remet la grille d'usine. Le choix est gardé dans la mémoire du synthé.

**RAND** (à la place de RESO dans la grille d'usine ; RESO reste dans la bibliothèque) : à chaque coup de DRUMS et de MPC et à
chaque note de FM1 et DX7, avec la chance **Prob**, les réglages K1-K4 du son s'écartent au hasard, au plus de **Ampl**, pour cette
note seulement (tes réglages ne bougent pas). Un accord fait un seul tirage. Dans la grille punch, la case RAND (l'ancienne
WOBBLE) l'active tant qu'elle est tenue.

Un effet de RACK sur la grille prend de la mémoire à sa première mise en route (REPEAT beaucoup) : s'il n'y a pas la place,
« FX REFUSE / MEMOIRE PLEINE » s'affiche. Dans l'autre sens, RACK a maintenant **TAPE** (TP), **SLICER** (SL, sur le tempo),
**DUCK** (DK, la pompe sur le temps) et **CRUSH** (CR) dans sa famille EFFET, avec les mêmes réglages que sur la grille.

### L'OSC de RACK : Alias et Sync (depuis le 25/12/2026)

- **Alias** (l'ancien « Q ») : comment une onde SAW, PULSE ou TRI est calculée. **Blep** est la plus propre, **Mip** coûte moins cher,
  **Naive** est la plus brute (des fréquences parasites dans les aigus, un son plus sale).
- **Sync** (Off / On) : le *hard sync* des synthés analogiques. Sur un OSC qui a un autre OSC avant lui sur sa ligne, **On** redémarre
  sa forme d'onde à chaque période du **premier OSC de la ligne** : il joue à la hauteur de ce premier OSC, avec le timbre de sa propre
  hauteur. Montez ou descendez son **Crs** (ou modulez-le avec un LFO ou une enveloppe) pour le balayage typique. Le premier OSC peut
  rester à **Lvl 0** : on n'entend alors que l'OSC synchronisé. Seulement sur les ondes classiques (pas sur les moteurs ni les modèles).

### Une enveloppe ADSR sur une ligne de RACK (depuis le 25/12/2026)

Placez un module **ENV** sur la ligne 1 ou 2, n'importe où (avant ou après les autres), et laissez sa cible (**K4 DEST**) sur **VOLUME**
(c'est ce qui s'affiche quand il n'a pas de cible) : il devient l'**enveloppe de volume de toute la ligne**. **Atk**, **Dec**, **Sus**,
**Rel** règlent l'attaque, la chute, le maintien et la relâche de chaque note, comme sur un synthé classique. Sans ENV de ce genre, la
ligne garde son enveloppe par défaut (attaque rapide). Un ENV qui vise un paramètre (le cutoff d'un filtre...) le module, lui, comme avant.

**L'octave sur F4** : dans FM1, DX7, SERUM et RACK, F4 change l'octave du clavier ; un bandeau OCTAVE l'affiche, et la ligne du séquenceur
indique OCT+1, OCT-1... Dans RACK, sur un module de mode (FM1, DX7, DRUMS, MPC, SIREN), F4 ouvre toujours son interface.

### Les modes dans RACK (depuis le 19/12/2026)

Dans RACK, B1 ouvre le menu des modules : une 5e famille, **MODES**, propose **FM1**, **DX7**, **DRUMS**, **MPC** et **SIREN**.
Le module *est* le mode : ses sons, ses motifs et son séquenceur, tels que tu les as réglés. Placé dans le rack, sa sortie quitte le
mixage général et entre dans la chaîne du rack : les effets placés après lui (sur la ligne M par exemple) le traitent. Son réglage
**Lvl** est son niveau. **F4** sur le module ouvre l'interface du mode ; **B1 tenu** ou **l'appui sur l'encodeur B** te ramène
dans RACK. Le clavier de RACK joue aussi FM1 et DX7 quand ils sont placés ; DRUMS, MPC et SIREN jouent leurs propres motifs.
DRUMS et MPC partagent la même sortie : place l'un ou l'autre. Le curseur sur le module DRUMS ou MPC, les 16 touches jouent ses pads (DRUMS : ses 16 drums depuis le bas à gauche ; MPC : ses
pads et ses charleys), et **B3** fait défiler, après le niveau du module, les pages de son du dernier drum frappé : K1-K4 les règlent,
comme dans le mode lui-même. Le curseur sur **SIREN** (depuis le 21/12/2026), les 16 touches sont ses sirènes (tenues = le son) et B3
fait défiler ses 4 pages (SON, LFO, ENV, DUB). Sur DRUMS, MPC ou SIREN, **F2** arme l'enregistrement de ce mode (le titre affiche REC) :
ce que tu joues s'écrit dans son motif, comme dans le mode. L'octave de RACK se règle maintenant dans le panneau du double clic
sur F2 (ligne OCTAVE, aussi dans FM1 et DX7).

- Une touche de la grille **active/désactive** l'effet correspondant (appui court).
- Une fois un effet actif, les pots **P4-P7** règlent ses paramètres (le nom de chaque
  paramètre s'affiche à l'écran au-dessus du pot correspondant). Dans FM1 et DX7, ils ne règlent l'effet que tant que
  la grille est ouverte : grille fermée, K1-K4 règlent l'instrument, même avec des effets allumés (et une automation des
  K1-K4 de l'instrument reste sur l'instrument).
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

## SERUM — un synthé FM techno (depuis le 22/12/2026)

SERUM (onglet SYNTH, après RACK) est un synthé **FM à 4 opérateurs** dont chaque opérateur lit une **table d'ondes** (SIN, TRI, SAW,
SQR, PULSE, ORGUE, VOX, METAL ; entre deux tables, le son passe de l'une à l'autre). Un filtre, deux enveloppes, deux LFO calés sur le
tempo et une petite matrice de modulation donnent les sons de techno : basses acides, reese, wobble, stabs, nappes, cloches, bruits.

- **25 presets** en 5 familles (BASS, LEAD, STAB, PAD, FX) : **encodeur B tourné**. Le nom et la famille sont en haut de l'écran,
  avec l'algorithme et la forme d'onde de l'opérateur 1.
- **Les modules** (depuis le 25/12/2026) : l'écran montre le synthé en **12 blocs**, dans l'ordre du son, chacun avec un petit dessin
  de son état :

  | | | | |
  |---|---|---|---|
  | **OSC1** (sa table, MORPH, DETUNE) | **OP2** (ratio, niveau, table) | **OP3** (ratio, niveau, table) | **OP4** (ratio, niveau, table, FEEDBACK) |
  | **FM** (ALGO 1-8, la quantité de FM, VEL>FM) | **FILT** (LP / BP / HP / OFF, CUTOFF, RESO, DRIVE ; page 2 : ENV>FILT, SUIVI) | **AMP** (attaque, decay, sustain, relâche) | **JEU** (POLY / MONO, GLIDE, NIVEAU) |
  | **ENV2** (attaque, decay, sustain, relâche ; page 2 : vers le FM, vers la table) | **LF1** (vitesse, forme, vers le FM, vers la table ; page 2 : vers la hauteur) | **LF2** (vitesse, forme, vers le cutoff, vers le FM) | **PRST** (K1 le preset, K2 la famille) |

  **Le joystick** (sans touche tenue) déplace le curseur d'un bloc à l'autre (la grille boucle) ; **K1-K4** règlent le bloc choisi,
  dont les valeurs s'affichent dessous ; **B3** passe à sa 2e page quand il en a une (FILT, ENV2, LF1) ; **encodeur B tourné en le
  tenant poussé** : le bloc suivant. Un LFO ou ENV2 qui ne module rien est dessiné en pointillés. Les vitesses de LFO : de 8 mesures à
  1/32 sur le tempo, ou 0,1 à 16 Hz ; les formes : SIN, TRI, DENT, CARRE, HASARD, LISSE ; les quantités de modulation ont 0 au centre.
- En REC à l'arrêt, joystick gauche / droite déplace le curseur des pas (haut / bas change toujours de ligne de blocs). Une note tenue,
  le joystick revient au son : gauche / droite plie la note (±2 demi-tons), vers le haut ajoute du FM.
- **Le séquenceur** est celui de RACK : **F1** PLAY, **F2** REC (à l'arrêt : saisie pas à pas au curseur ; F2 tenu + joystick haut /
  bas : x2 / /2 ; F2 deux fois : BEAT), **B1 / B2** le motif précédent / suivant, **encodeur B poussé** : SUPPRIMER PAT (poussé encore :
  effacé). **F3** les FX (deux fois : GAMME, avec les accords), **F4** l'octave (deux fois : ARPEGE).
- SERUM a jusqu'à 6 voix ; quand la charge monte, il en perd (2 au moins), comme FM1. Sa piste dans MASTER s'appelle **SERUM** (celle
  de l'ancienne 303). Les projets gardent son son, son preset et ses motifs.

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

**Depuis le 3/12/2026, tous les séquenceurs démarrent à 8 pas** (DRUMS, POLY, SIREN, SAMPS, DRUM2 et FM1) : les 8
touches de pas montrent tout le motif, B1 (PAS 9-16) n'apparaît qu'au-delà. **F2 tenu + le joystick en haut** double le motif (16 pas ; la 2e
moitié est une copie de la 1re, ou ce qu'un /2 avait caché revient), **en bas** le ramène à 8 (la 2e moitié est gardée, muette). DRUMS va
jusqu'à 64 pas, FM1 jusqu'à 128. Un motif effacé revient à 8 pas. (303S n'a pas de grille de pas : il s'allonge avec les notes jouées.)

**DRUM2** (boîte à rythmes 8 pads), **DR2** (séquenceur batterie hiérarchique 64 pas),
**SYSEQ** (séquenceur synthé polyphonique 16 pas), **303S** (séquenceur TB-303 avec
accent/glissando), **SS2** (séquenceur d'échantillons 16 pas), **GEST** (gestionnaire de
motifs — copier/coller entre séquenceurs, mode LOOP/LIVE) (GROOVE et EUCLI ont été supprimés le 18/12/2026).

**Les sons de DRUMS** (sa 2e banque) : 4 drums, **KK1** la grosse caisse, **SN1** la caisse claire, **CHH** le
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

## GEST — les motifs de chaque piste, et le mode SONG (synthé à 20 touches)

Les 16 touches sont 4 lignes de 4 motifs : **DRUMS** (le vrai mode DRUMS et ses motifs, depuis le 17/12/2026), **SAMPS**, **FM1**,
**DX7**. Une touche choisit le motif de sa piste (en lecture : à la fin de la mesure), deux appuis rapides ouvrent la piste sur ce
motif ; **B1 maintenu** (ou l'appui de l'encodeur B) ramène à GEST. K1-K4 : le volume de chaque ligne. **F4** copie un motif rempli,
le colle sur un motif vide ; deux appuis l'effacent. **F2** fait défiler **LOOP** (chaque piste boucle son motif), **LIVE** (à chaque
mesure, le motif rempli suivant) et **SONG**.

**SONG** (depuis le 17/12/2026) : une chanson est une liste de **scènes** ; une scène = un motif par ligne et un nombre de mesures.

| En SONG | Action |
|---|---|
| **B1** AJOUT | Une scène après le curseur : une copie de celle-ci (la première : les motifs qui jouent) |
| **B2** SUPPR | Retire la scène sous le curseur |
| **B3** MESURES | 1, 2, 4, 8 ou 16 mesures pour la scène sous le curseur |
| **Encodeur B** | Le curseur ; à l'arrêt, la scène est jouée tout de suite |
| **Une touche** | Le motif de sa ligne dans la scène sous le curseur |
| **F1** | Lecture depuis le curseur : chaque scène joue ses mesures, puis la suivante ; après la dernière, la première |

La liste s'affiche sous la grille (la scène jouée en vert, « > ») ; elle est gardée dans les projets (REC, B1 + B3).

## MPC — jouer la batterie avec les doigts (synthé à 20 touches, depuis le 16/12/2026)

Dans SEQNC. Les **12 pads** jouent le kit de DRUMS **à l'appui et au relâchement** (un son par geste, réglable par pad : une
caisse claire et sa note fantôme, un charley ouvert et sa fermeture...). La **rangée du haut** = 4 **charleys** : l'appui ouvre
la cymbale, le relâchement la ferme (K2 de la page JEU : FERMETURE). Ce sont des cymbales métalliques propres à MPC : un charley qui
se ferme sur sa pédale, un plus aigu qui se ferme sec, une ride et une crash (attrapées au relâchement). Au relâchement, une cymbale ouverte (HAT, RIDE, CRSH) fait entendre son **étouffement**, un bref son sourd, comme une main qui l'attrape : d'autant plus fort qu'elle sonnait encore. Une HAT ouverte sonne tant que la touche est tenue (à la pause, les charleys que tu ne tiens pas se ferment) ; K1 SON des pages APPUI /
RELACHE les propose après les 16 drums (HAT, RIDE, CRSH, PED, CHIK). **B3** = les réglages du drum du pad (comme dans DRUMS) ; sur une cymbale (HAT, RIDE, CRSH, PED, CHIK), ses 5 pages de son METAL (SON, FM, GRAIN, FILTRE, RING : 20 réglages), gardées dans les projets. **F2** enregistre ce que tu tapes dans la boucle A à D (encodeur B ; appuyé : l'effacer), 1, 2 ou 4 mesures (double clic F2 : MESURES),
quantifiée (K1 de la page JEU) ; armé à l'arrêt, ton premier coup lance l'horloge (après une pause, tes coups jouent sans relancer : F1 reprend, toujours en REC). **B2** annule la dernière prise, **B1** change de
page (JEU / APPUI / RELACHE : le son, la hauteur, le niveau, la durée du dernier pad), **F4** la banque : les pads jouent les drums 1-8 de DRUMS ou les 9-16 (leurs réglages gardés), et les 4 charleys un 2e jeu de cymbales (un charley plus sombre, une china, une splash, une cloche de ride). Le métronome est dans le
panneau du double clic sur F2 (METRONOME). La boucle B contient un
deux-temps d'usine.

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
| **P4-P7, page LFO** | VITESSE, PROF (combien de demi-tons il monte, par demi-ton entier ou demi : 0,5, 1, 1,5...), FORME (sinus, triangle, carré = deux tons, monte, descend, hasard), MONTEE (la hauteur monte ou descend tant qu'on tient) |
| **P4-P7, page ENV** | ATTAQUE, RELACHE, CHUTE (de combien de demi-tons elle tombe au relâchement), ENVOI (vers le delay) |
| **P4-P7, page DUB** | Le delay et la réverbe, pour tous les pads : TEMPS (20 ms à 1 s ; tourné pendant que ça résonne, les échos glissent comme sur une bande), FEEDBACK (au-delà de 100 % : l'auto-oscillation, sans saturer), TON (les échos plus sombres ou plus clairs), REVERB |
| **Joystick seul** | Gauche / droite : la hauteur de toutes les sirènes (±12 demi-tons) ; haut / bas : le LFO plus vite / plus lent (x4) |
| **B1** | Lecture / arrêt (l'horloge commune) |
| **B2** | REC : un pad joué en lecture s'écrit sur le pas le plus proche |
| **B3** | Effets (tenu : punch) |
| **B4** | Le motif suivant (8 ; en lecture, à la fin de la mesure) ; **B4 tenu + un pad de la 1re rangée** : ce motif ; **B4 tenu + joystick** : motifs (gauche / droite), effacer (bas) |

Le motif 1 est vide, les motifs 2 à 4 donnent des exemples. SIREN a sa ligne dans MASTER.

**Sur le GRV-mini (20 touches), depuis le 26/12/2026** : un motif fait **8, 16, 32 ou 64 pas** (F2 tenu + joystick
haut / bas, ou la ligne PAS du menu F2 tapé deux fois). Les 2 rangées du haut montrent 8 pas ; **B1** passe aux 8 suivants
(PAS1-8, PAS9-16 ... PAS57-64, puis retour au début ; caché à 8 pas). L'écran montre ces 8 pas en grand et, dessous, tout le
motif en petit avec la page en cours encadrée. **B2** = la page de réglages (SON, LFO, ENV, DUB), **B3** = « SUPPRIMER »
(B3 encore : le motif effacé). **L'encodeur B** tourné = le motif (comme DRUMS), poussé = « SUPPRIMER PAT ». **F4** = les
pads 1-8 / 9-16 ; **F4 tenu 1 s** = « SONS D'USINE ? » (voir ci-dessous).

**F4 tenu : revenir aux sons d'usine (depuis le 26/12/2026, GRV-mini)**. Dans **SIREN**, **SERUM**, **FM1**, **DX7**,
**MPC**, **MPC2** et **RACK**, F4 tenu 1 seconde affiche une question ; **F4 encore** remet les sons d'origine, n'importe
quelle autre touche, bouton ou encodeur annule (et ne fait rien d'autre) ; sans réponse, elle disparaît après 5 s. Ce qui
revient :

| Mode | Ce qui est remis | Ce qui reste |
|---|---|---|
| SIREN | Les 16 sirènes d'usine (toutes leurs pages) | Les motifs, le delay / la réverbe DUB |
| SERUM | Le preset choisi tel qu'à l'origine | Les motifs |
| FM1 / DX7 | Les K1-K4 de l'instrument (ceux du preset) | L'instrument, les motifs (pas sur un kit) |
| MPC / MPC2 | Les sons des pads, des charleys (et leur 2e jeu), les cymbales, et le kit DRUMS / DRUMS2 que les pages B3 règlent | Les boucles |
| RACK | Les valeurs de tous les modules | Les modules, leurs liens, les motifs |

DRUMS et DRUMS2 ont le même geste depuis le 10/12 (« KIT D'USINE ? »). Un appui court sur F4 garde son rôle habituel.

Sur le GRV-mini (depuis le 22/12/2026), comme dans FM1 / DX7 : **F4** passe des pads 1-8 aux pads 9-16, **B1 / B2** le motif précédent /
suivant, **B3** propose d'effacer le motif (B3 encore : effacé), **l'encodeur B** tourné passe des pas 1-8 aux pas 9-16.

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
- **Le poussoir de l'encodeur B** : les fichiers (le navigateur de DJ : **..** pour remonter, l'encodeur B ou le joystick pour se
  déplacer, son poussoir pour ouvrir / charger ; la 1re ligne enregistre l'entrée, la 2e propose la dernière prise du panneau REC,
  voir « REC et LOAD » ; F2 jusqu'au 22/12/2026). Juste après le chargement, les tranches sont égales et jouables ; « ANALYSE... »
  puis les coupes se posent sur les attaques (sur les pas pour une boucle de REC : « GRILLE »).
- **F1 : PLAY**, **F2 : REC** — le séquenceur de SLICER (depuis le 22/12/2026), comme celui de FM1 : 4 motifs de 16 à 64 pas, deux
  tranches par pas. À l'arrêt, REC écrit pas à pas (chaque touche sur le pas du curseur, qui avance ; la même tranche encore : retirée) ;
  en lecture, la touche tombe sur le pas le plus proche, sa durée = le temps qu'on la tient. F2 tenu + joystick haut / bas : 32 / 16 pas
  (ou F2 deux fois : le PAS du menu BEAT). F4 > **MOTIF** (le suivant, à la fin de la mesure en lecture) et **EFFACER MOTIF** (pousser
  deux fois). Un déroulé choisi (F4) ou BREAK démarre et s'arrête avec PLAY. La ligne sous la forme d'onde : « P1 05/16 REC ». **F3** : FX.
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

**GRANU dans SLICER** (refait le 26/12/2026). **B3** encore après BREAK : le sample en **grains** (de petits morceaux superposés), comme
BREAK le joue en tranches.

- **F1** lance la lecture : **tout le sample** (sa fenêtre) défile sous une **tête de lecture** (le trait blanc), à la VITESSE de la
  page LECTURE (x1 = le temps réel, 0 = figé, négatif = à l'envers). F1 encore : l'arrêt.
- **Une touche tenue** fait **se concentrer** les grains sur sa tranche, le temps qu'on la tient ; au relâchement, ils reviennent à la
  tête, qui a continué d'avancer derrière (le trait devient gris pendant ce temps). Plusieurs touches : les grains se répartissent sur
  leurs tranches. À l'arrêt, une touche tenue joue sa tranche seule.
- **B1 : le FOCUS**, ce que fait une touche tenue : **NUAGE** (les grains partout dans la tranche, une texture), **BOUCLE** (la tranche
  bouclée en grains, à la vitesse), **FIGE** (figé sur son début, l'attaque ; SPRAY l'élargit), **SAUT** (la tête saute au début de la
  tranche et continue de là, comme une touche de cue).
- **B2 : la page** des K1 à K4 :
  - **GRAIN** : TAILLE (5 ms à 1 s), DENSITE (grains par seconde), PITCH (±24 demi-tons), SPRAY (le hasard sur la place des grains) ;
  - **LECTURE** : VITESSE de la tête, SPREAD (la largeur stéréo), DETUNE (le hasard sur la hauteur), ENVERS (la part de grains à
    l'envers) ;
  - **FOCUS** : ce qui change pendant qu'une touche est tenue : F.TAILLE et F.DENSITE (multipliées, x0,25 à x4), F.PITCH (±24 demi-tons
    ajoutés), **FONDU** (0 à 2 s : le temps pour passer de la tête à la tranche et revenir ; les grains basculent petit à petit) ;
  - **ENVELOPPE** : FORME (des grains doux ou percussifs), ATTAQUE et RELACHE (l'entrée et la sortie du son), NIVEAU.
- **F4 > SYNC** : OFF, ou la fenêtre jouée sur 1, 2, 4, 8 ou 16 mesures (la vitesse suit le tempo) et la tête remise au début toutes les
  N mesures. F4 garde aussi PITCH PLAY, COUPES, BUFFER, MOTIF et EFFACER MOTIF.
- Le joystick : gauche / droite plie la hauteur des grains, haut / bas décale leur place.
- MAINTIEN, FREEZE et DRONE ont disparu : la lecture du sample entier les remplace (une vitesse de 0 fige le son).

L'analyse porte sur les 30 premières secondes du sample : sur un long morceau, les tranches sont dans ces 30 secondes. Moins
d'attaques que de tranches : les plus longues tranches sont coupées en deux.

## SAMPL — jouer et enregistrer un motif (depuis le 22/12/2026)

Le mode BEAT est supprimé : SAMPL a maintenant son propre séquenceur, comme FM1 ou SLICER. 4 motifs de 16 à 64 pas, jusqu'à 4 touches
par pas, sur l'horloge commune (le tempo de l'encodeur A, en même temps que DRUMS, FM1...).

- **F1** : PLAY / STOP. **F2** : REC. **F3** : les FX. **F4** : les options.
- **À l'arrêt, REC écrit pas à pas** : chaque touche jouée s'écrit sur le pas du curseur, qui avance ; la même touche sur ce pas encore :
  elle est retirée. Plusieurs touches tenues ensemble vont sur le même pas.
- **En lecture, REC enregistre en direct** : la touche tombe sur le pas le plus proche, sa durée = le temps qu'on la tient.
- **La longueur** : F2 tenu + joystick haut (x2) / bas (/2), ou F2 deux fois : la ligne PAS du menu BEAT (16, 32, 64).
- **F4** : **MOTIF** (le suivant, à la fin de la mesure en lecture), **EFFACER MOTIF** (pousser deux fois), **ECOUTE** (l'entrée
  entendue, l'ancien F1) et **REC ENTREE** (une touche vide enregistre l'entrée, l'ancien F2).
- La ligne d'aide montre « P1 05/16 REC » (le motif, le pas, l'état).

Les motifs sont gardés dans les projets (REC : B1 + B3). Le séquenceur joue tant que SAMPL est affiché (ses touches reviennent aux
autres modes quand on le quitte). Un projet enregistré dans BEAT s'ouvre dans SAMPL.

**Une prise mal écrite sur la carte est jetée** (depuis le 25/12/2026) : si une écriture échoue pendant l'enregistrement, ou si la
prise relue une fois fermée n'est pas celle enregistrée, l'écran affiche « CARTE / ECRITURE PERDUE: REESSAYER », la prise est
supprimée et la touche reste comme avant : il suffit d'enregistrer à nouveau. Avant, une telle prise donnait une erreur de chargement
ou un son strident.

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

## LIGNES — les deux entrées, chacune ses effets (depuis le 27/12/2026)

Deux appareils (ou un micro et un instrument) branchés sur les **entrées 1 et 2** jouent **en même temps** : l'entrée 1 est la ligne
**A**, l'entrée 2 la ligne **B**. Chaque ligne a son **gain**, son **niveau**, sa **balance** et **sa propre chaîne de 8 effets**,
indépendante de l'autre. Le tout passe ensuite par les effets généraux (F3, R1-R3) et le volume.

**Les 16 touches sont les 16 cases d'effets** : la moitié gauche (2 colonnes) est la ligne A, la moitié droite la ligne B ; dans chaque
moitié, l'ordre de lecture (de gauche à droite, de haut en bas) est l'ordre de la chaîne. Au départ : COMPRESS, DRIVE, FILT, EQ, CHORUS,
PHASER, DELAY, REVERB, tous éteints. **Une touche allume / éteint sa case et la choisit** (allumée, la touche prend la couleur de sa ligne :
orange pour A, cyan pour B ; la case choisie est blanche). Comme dans F3, un effet refusé (« FX REFUSE ») dépasserait la charge du
processeur.

**Régler la case choisie** : K1-K4 sont ses valeurs (une page de 4 ; **B1** passe à la page suivante quand il y en a plusieurs). **B2**
change son module : la liste de tous les effets (ceux de F3 et du RACK : filtre, drive, saturation, delay, réverbes, chorus, glitch,
érosion...), l'encodeur B ou le joystick pour choisir, B2 (ou le poussoir B) pour valider, B3 (ou le poussoir A) pour annuler. **B3**
remet ses réglages d'usine. Le même effet peut être sur les deux lignes avec des réglages différents. Le joystick choisit une case sans
l'allumer.

| Contrôle | Rôle |
|---|---|
| **Encodeur A / B** | Le gain de A / de B : 1 dB par cran (3 dB en tournant vite), de 0 à +36 dB (jusqu'à +24 dB dans le préampli de l'entrée, au-delà en numérique) |
| **Poussoir A / B** | Couper (MUTE) / rétablir A / B |
| **16 touches** | Les cases d'effets : à gauche A, à droite B |
| **K1-K4** | Les valeurs de la case choisie (page MIX : les niveaux et les balances) |
| **B1** | La page suivante de la case (page MIX : mute A) |
| **B2** | Changer le module de la case (page MIX : mute B) |
| **B3** | Les réglages d'usine de la case (page MIX : niveaux et balances remis) |
| **Joystick** | Choisir une case, sans l'allumer ; dans la liste : monter / descendre |
| **F1 / PLAY** | L'écoute coupée / rétablie |
| **F2** | Enregistrer le mix sur la carte (REC/MIXnnn.wav, comme DJ et DUO) |
| **F3** | Les effets généraux, sur le mix des deux lignes ; tenu + une touche : le punch |
| **F4** | La page **MIX** : K1 / K2 le niveau de A / de B (0 à 200 %), K3 / K4 leur balance (gauche - droite). **Tenu 1 s** : LIGNES remis à l'usine (F4 encore pour confirmer) |

L'écran : en haut les deux lignes, avec leur gain et deux barres de niveau : **E** l'entrée après son gain, **S** la sortie de la ligne
après ses effets ; « CLIP » en rouge si l'entrée sature (baisser le gain). Puis les 16 cases, puis les valeurs de la case choisie.

Bon à savoir : le haut-parleur du synthé ne joue que le canal gauche ; une ligne balancée tout à droite ne s'entend donc qu'au casque (ou
en MONO, PARAM > CANAUX AUDIO). Les réglages sont gardés d'une fois sur l'autre, et dans les projets (REC > CONFIG). Les lignes ne sont pas
des pistes de MASTER : dans l'enregistrement d'une boucle (B1 deux fois), elles sont dans le master, pas dans une piste à part.

## GENE — la musique qui évolue toute seule (depuis le 18/12/2026)

GENE compose seul : **8 « génomes »**, chacun un morceau complet (batterie, basse FM1, accords et mélodie DX7, une grille d'accords sur
4 mesures). **F1** lance la lecture ; toutes les DUREE mesures, deux génomes se croisent, l'enfant mute un peu, remplace le moins bon et
se joue.

Ce que GENE compose est écrit dans de **vrais patterns**, comme dans GEST : le pattern **5 à 8** de **DRUMS**, de **FM1** (la basse) et de
**DX7** (accords et mélodie) — jamais les patterns 1 à 4. Les instruments de FM1 et DX7 sont ceux du génome. L'écran montre la grille
(DRM / FM1 / DX7 × P5 à P8) : le pattern qui joue sur chaque ligne est plein, **G** marque la colonne où GENE écrit, **\*** une colonne
gardée. Ces patterns continuent de jouer dans les autres modes ; l'évolution, elle, ne tourne que dans GENE.

| Contrôle | Action |
|---|---|
| **B1 GARDER** | Fige la colonne en cours (elle ne sera plus réécrite) et GENE passe à la colonne libre suivante. Sur une colonne gardée sélectionnée : **LIBERER** |
| **B2 SUIVANT** | Il plaît moins : on passe au suivant à la mesure |
| **B3 BOND** | Un enfant très muté, joué à la mesure suivante |
| **F2 GEL** | Arrête l'évolution (on garde ce qu'on entend) ; **F3** les effets ; **F4** la page EVOLUTION / SONS |
| **K1-K4 (EVOLUTION)** | MUTATION, DENSITE, COMPLEXITE, DUREE (4, 8 ou 16 mesures) |
| **K1-K4 (SONS)** | La basse FM1 et le lead DX7 (AUTO : chaque génome les siens ; un instrument changé dans FM1 / DX7 est gardé), l'octave, le niveau de la batterie |
| **Les 16 touches** | Une **colonne par piste** (batterie, basse, mélodie, accords), et de haut en bas : |
| ↳ **MUTE** (rangée du haut) | Coupe / remet la piste (allumée : active ; rouge : muette) |
| ↳ **MUTATION** | Fait muter cette piste seule, tout de suite, dans le pattern qu'elle joue |
| ↳ **ANNULER** | Annule sa dernière mutation (jusqu'à 4 ; allumée tant qu'il y en a) |
| ↳ **SUIVANT** (rangée du bas) | Passe la piste au pattern suivant (5 à 8, à la mesure ; la mélodie et les accords partagent le pattern DX7). **Double appui** : ouvre DRUMS, FM1 ou DX7 sur ce pattern ; **B1 maintenu** ou l'**encodeur B enfoncé** y ramène à GENE |
| **Encodeur B** | Toutes les lignes sur la colonne suivante ; enfoncé : une nouvelle population (confirmer) |

## DRUMS — la boîte à rythmes (depuis le 09/12/2026)

Le premier mode de l'onglet SEQNC. Il réunit tout ce que faisaient les anciens DRUMS (à la Electribe), METAL (des percussions FM
métalliques), MACHINE (des percussions synthétisées), ALEA (des samples de la carte tirés au hasard) et TRIG (les trigs à la Elektron),
qui ont disparu. **16 percussions** en deux **banques de 8** sur les touches du bas : au départ les 8 premières de METAL (KICK, RIM,
SNARE, CLAP, SNARE2, LOWTOM, CL.HH, FL.TOM) et les 8 de l'ancien DRUMS (KK1, SN1, CHH, OHH, ZAP, SWP, BLP, RIS) ; **F4** passe de l'une à
l'autre. Sur la piste **DRUMS** de MASTER.

**Chaque percussion peut devenir n'importe quel son** : **K4 sur la page SON = son MODELE**, dans une seule liste de 32 :

| Modèles | Ce que c'est |
|---|---|
| **KK1 … RIS** (8) | Les sons de l'ancien DRUMS : grosse caisse, caisse claire, charlestons, et 4 effets (ZAP, SWP, BLP, RIS). Page SON : PITCH, DECAY, NIVEAU |
| **Les 7 modèles METAL** | Des percussions FM métalliques (le moteur SOPHIE) : 5 pages de réglages, SON, FM, GRAIN, FILTRE, RING (B3) |
| **Les 16 modèles MACHINE** | Des percussions synthétisées : analogiques (KICK, SNARE, CL.HAT, OP.HAT, CLAP, TOM, COWBELL, RIM), FM, physiques (PEAU, BARRE, CLOCHE, TUBE) : pages SON et TIMBRE (B3) |
| **SAMPLE** | **Un son de la carte SD, tiré au hasard** (comme l'ancien ALEA : un fichier court, moins de 5 s, pris n'importe où sur la carte). **B3** = un autre son tiré ; **F4 tenu + B3** = le son d'avant (l'historique). Page SON : PITCH, LONGUEUR, NIVEAU. 8 percussions SAMPLE au plus |

| Touches / contrôles | Rôle |
|---|---|
| **Les deux rangées du bas** | Les 8 percussions de la banque : une touche joue la sienne (avec son altération) et la choisit |
| **Les deux rangées du haut** | 8 pas du motif de la percussion choisie (allumer / éteindre). **Un pas tenu + K1 / K2 / K3** : sa hauteur, sa durée, son niveau à lui (plusieurs pas tenus : tous). **Un pas tenu + K4 : sa CONDITION** (voir plus bas) |
| **B1** | Les 8 pas suivants (caché quand le motif n'a que 8 pas) |
| **B2** | Les touches du bas passent aux **altérations** : une touche fait tourner celle qu'arme sa percussion (NRM, 50% = une fois sur deux, RND = hauteur au hasard, DBL = un 2e coup un demi-pas plus tard), posée sur ses nouveaux pas ; **un pas tenu + une de ces touches** : l'altération de ce pas ; **F4 tenu + une de ces touches** : la percussion muette. B2 encore : retour aux percussions |
| **B3** | La page de son suivante (selon le modèle) ; sur une percussion SAMPLE : un autre son tiré (F4 tenu : celui d'avant) |
| **K1-K4** | Les réglages de la page ; **K4 de la page SON = le modèle** |
| **F1** | Lecture / arrêt |
| **F2** | REC (une percussion jouée en lecture s'écrit sur le pas le plus proche) ; **F2 tenu + joystick haut / bas** : le motif x2 / /2 (8, 16, 32 ou 64 pas ; la nouvelle moitié est une copie) |
| **F3** | Effets (tenu : punch) |
| **F4** | L'autre banque ; **F4 tenu + une touche du bas** : ce motif ; **F4 tenu + K1 / K2** : le **GROOVE** / le **DRIFT** du motif (voir plus bas) |
| **Encodeur B** | Le motif (8 ; en lecture, à la fin de la mesure) ; poussé : l'effacer (après confirmation) |
| **Joystick seul** | **Une rafale** de la percussion choisie tant qu'il est poussé (comme l'ancien DRUMS) : gauche / droite sa hauteur (±12 demi-tons), haut / bas la cadence sur le tempo (en bas 1/4, 1/8, au centre 1/16, 1/16 triolet, en haut 1/32). Les coups ne s'écrivent pas dans le motif |

**Les conditions (à la Elektron)** : un pas tenu + K4 choisit quand il joue : toujours, au hasard (12, 25, 50, 75 %), selon le tour du
motif (**1:2** = au 1er tour sur 2, 2:2, 1:3 … 4:4), **FILL** (seulement quand F4 est tenu) / **!FILL**, **PRE** / **!PRE** (selon que la
condition précédente de cette percussion a joué), **1ER** / **!1ER** (le premier tour après la lecture lancée). Un pas avec une condition est
marqué à l'écran.

**Le GROOVE** (F4 tenu + K1) : le motif garde la grille, mais ses pas tombent un peu plus tôt ou plus tard : DROIT, des swings de double
croche (SW54 à SW71), de croche (8S58, 8S66), PUSH (les contretemps en avance), LAZY (la caisse claire en retard), SHFL. **Le DRIFT**
(F4 tenu + K2) ajoute un léger décalage au hasard à chaque pas, pour un jeu moins mécanique.

L'écran montre le motif entier de la percussion choisie, en rangées de 8 (1, 2, 4 ou 8 rangées selon sa longueur), la rangée que montrent
les touches marquée d'un triangle ; une altération est écrite dans son pas (5, R, 2). Le motif 1 est vide, les motifs 2 à 4 mélangent
les deux banques. (Les anciens projets gardent leurs autres réglages, mais pas leurs motifs de batterie : leur format a changé.)

## DRUMS en POLY — chaque percussion à son propre rythme (depuis le 18/12/2026)

L'ancien mode POLY est maintenant **dans DRUMS** : un motif peut passer en POLY par le menu **F2 double clic** (BEAT), ligne **POLY**
(encodeur A, ou B enfoncé). En POLY, **chaque percussion a sa propre longueur et sa propre base de temps** : le kick sur 8 pas, le clap
sur 7, le charleston sur 11... Chacune boucle sur sa longueur : elles ne se retrouvent alignées qu'après de longs cycles (8, 7 et 11 :
616 pas). Un motif en POLY est un motif à part entière (les autres restent classiques) ; la longueur du motif (PAS) n'a plus de sens : le
panneau affiche « PAR DRUM ». Le séquenceur et l'écran restent ceux de DRUMS, sur la longueur de la percussion choisie ; le titre
affiche « POLY » et cette longueur. **B3** ouvre d'abord la page **RYTHME** de la percussion choisie, puis les pages de son habituelles :

| Potard | Rôle |
|---|---|
| **K1** LONGUEUR | Son nombre de pas, de 1 à 16 |
| **K2** BASE | La durée d'un pas : 1/32, 1/16 (double croche, par défaut), 1/8, 1/4, 1/2, 1 (une mesure), 2, 4 (mesures) |
| **K3** REMPLISSAGE | Chaque cran ajoute (ou retire) un coup, placé le plus régulièrement possible (un rythme « euclidien », ce que faisait EUCLI) ; les pas posés ou retirés à la main avec les touches restent où ils sont, K3 retouché ajoute ou enlève seulement des coups |
| **K4** ALTERATION | L'altération de la percussion sur tous ses pas et les suivants : NRM, 50% (une fois sur deux), RND (hauteur au hasard), DBL (doublé) |

En passant un motif en POLY, chaque percussion part de la longueur du motif : il sonne pareil, puis on change les longueurs une à une.
Remettre POLY sur OFF revient au séquenceur classique (les longueurs POLY sont gardées pour la prochaine fois). Le groove propre de DRUMS
(F4 + K1) ne s'applique pas en POLY ; celui du panneau BEAT, oui.

## DRUMS2 — une batterie acoustique (depuis le 22/12/2026)

DRUMS2 est **DRUMS avec de vrais fûts** : les mêmes touches, pages, motifs, F1-F4, B1-B3, POLY, conditions et grooves que DRUMS
(voir « DRUMS »), mais ses propres 8 motifs et son propre kit, joués par un moteur qui imite physiquement une batterie : la peau
vibre à plusieurs fréquences, la baguette ou la batte frappe, le timbre de la caisse claire frissonne avec elle, les cymbales
s'assombrissent en s'éteignant, chaque coup est un peu différent du précédent, et le tout sonne dans une petite pièce.

- **Le kit** : rangées du bas KICK, SNARE, CL.HAT, OP.HAT / TOM 1-3, CRASH ; **F4** les 8 autres : RIM, SNARE2, PED.HAT, RIDE,
  COWBELL, KICK2, TAMB, SHAKER. Une charley fermée (ou la pédale) coupe la charley ouverte, comme sur une vraie batterie.
- **B3, les pages du son** de la drum choisie : **TUNE** (la hauteur), **DECAY** (la longueur), **NIVEAU**, **MODELE** (KICK, SNARE,
  RIM, TOM, CL.HAT, OP.HAT, PED.HAT, RIDE, CRASH, TAMB, SHAKER, COWBELL) ; puis **TON** (plus sourd / plus brillant), **TIMBRE**
  (le timbre de la caisse claire, le souffle d'une cymbale), **ATTAQUE** (la frappe), **PIECE** (la réverbération de la pièce).
- **Les motifs d'usine** : 1 vide, 2 rock, 3 funk avec des notes fantômes, 4 shuffle sur la ride, 5 un roulement de toms.
- DRUMS2 joue en fond comme les autres séquenceurs, sur la piste DRUMS de MASTER. Ses drums acoustiques sont aussi dans les
  modèles de DRUMS (K4 sur la page SON).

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

Les huit pistes : **SYNTH** (les synthés de GrvEP : LPLY, EXP, LIFE, NOOB...), **DRUMS** (les pads : DRUMS, la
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
Sur le GRV-mini, les 4 colonnes de touches sont, de gauche à droite, l'**onde**, l'**arpège**, la **gamme** et les **effets**
(la touche du bas = le premier choix ; les effets s'allument et s'éteignent un par un) ; **B1**, **B2** et **B3** font défiler
l'**enveloppe**, la **durée des notes** (GATE) et l'**octave**. K1-K4 : coupure, résonance, repli, réverbe.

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

## Le simulateur du site : micro et enregistrements

Le simulateur du site (ordinateur, téléphone, tablette) peut prendre le **micro** de l'appareil comme entrée du synthé : sur téléphone,
**☰ > Micro : activer** (sur ordinateur, le bouton **Micro : activer** de la barre). Le navigateur demande l'autorisation la première fois.
Le micro remplace alors l'entrée de la carte : SAMPL (F2 REC puis une touche), LOOP, SLICER, GRANU, DUO, le module IN du RACK et
ENREGISTRER L'ENTREE l'enregistrent comme sur l'instrument. Le son est brut, sans annulation d'écho : avec le haut-parleur du téléphone,
l'écoute (F4 > ECOUTE dans SAMPL) peut faire larsen, un casque l'évite. **☰ > Micro : couper** le débranche.

**☰ > Enregistrements** liste les prises et les projets (dossiers /REC et /PROJETS de la carte) : touchez-en un pour le télécharger. La
carte du site vit dans la mémoire du navigateur : téléchargez ce que vous voulez garder, tout disparaît quand la page est rechargée.
Le micro demande une page en https (le site l'est).
