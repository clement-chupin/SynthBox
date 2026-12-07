# 20 — Ce que les firmwares custom du Digitone II peuvent apporter

**Statut** : en cours — la forme de LFO « Déjà vu » et le mode TRIG (p-locks, conditions, grooves) sont faits
(2026-11-21) ; le reste est à trier · **Priorité** : à décider idée par idée · **Effort** : S à L selon l'idée

Le propriétaire (2026-11-21) : « Intéresse-toi aux firmwares custom créés pour le Digitone 2 : comment sont faits les
effets, les patterns, l'UI/UX, et améliore mon synthé avec cela. Si la contribution est facile, fais-la directement ; si
elle est normale, fais-la dans un mode dédié ; si elle est complexe, rédige une proposition. »

## Les firmwares lus

Tous patchent l'OS 1.12 d'Elektron, sans en distribuer le code.

| Projet | Licence | Ce qu'il ajoute |
|---|---|---|
| **Overtone** (complex-ping) | AGPL-3.0 | effets insérés par piste, GROOVE, glissements de paramètres, 2 arpèges, 2 suiveurs d'enveloppe, machines LOOP / THRU / SOPHIE / MACHINEDRUM |
| **Digiwerk** (naturarum, dn2-cfw) | GPL-2.0 | compresseur 3 bandes, flanger, écho à bande à têtes multiples, LFO « Déjà vu », arpèges SHUF / RAND / Turing Machine |
| **DN2 WISHES** (w0ts) | AGPL-3.0 | 2 effets insérés par piste (13 effets), filtres analogiques, machines JUNO / ANALOG / 303 / PLAITS / DRUM |
| **digi_macro** (toonst) | GPL-2.0 | 8 macros de jeu, chacune sur 4 paramètres |
| **elekloader** | GPL-2.0 | une plateforme de mods (un menu de tuiles sur une touche de piste tenue) |

**Les licences** : toutes sont GPL ou AGPL. Comme pour Sloop et Felucca (les FX des firmwares FM-1), ces projets servent
de **références de conception seulement** : aucune ligne de leur code n'est copiée. Exception : la machine SOPHIE
d'Overtone est un portage de *Schwung Sophie*, sous licence **MIT**. Ce code d'origine pourrait être porté (idée D9).

## Ce qui est fait (2026-11-21)

- **Facile, fait directement : la forme de LFO « Déjà vu »** (`MODSHAPE_DJVU` dans les LFO des effets, deux profils
  « Deja Vu 1/8 » et « Deja Vu Slow »). C'est une boucle de 8 valeurs au hasard, rejouée dans l'ordre, une par cycle.
  Chaque valeur a une chance sur 8 d'être retirée quand son tour vient. La modulation se répète, donc elle s'entend
  comme un motif, et elle dérive lentement. Test `56_lfo_dejavu`.
- **Normal, fait dans un mode dédié : TRIG** (onglet SEQNC). Ce sont les trigs à la Elektron, sur les 8 sons de DRUMS :
  - **Parameter locks** : un pas tenu + P4-P6 = la hauteur, la durée et le niveau de ce pas seul. C'est le geste
    Elektron.
  - **Conditions de déclenchement** (P7, pas tenu) : 12 / 25 / 50 / 75 %, A:B (1:2 … 4:4), FILL / !FILL (B2 tenu),
    PRE / !PRE, 1ER / !1ER.
  - **GROOVE d'Overtone** : un poids par pas sur un cycle, avec 11 presets (STRT, SW54 … SW71, 8S58, 8S66, PUSH, LAZY,
    SHFL) sur P2. Une DRIFT (P7) déplace les poids à chaque cycle. Les frappes sont programmées un pas à l'avance, donc
    un pas peut tomber en avance comme en retard.
  - Test `57_trig`.

## Fait le 2026-11-24

- **D3 dans TRIBE** : un pas tenu + P4-P6 = la hauteur, la durée, le niveau de ce pas seul (les mêmes valeurs par pas que
  la motion sequence) ; un pas allumé pressé puis relâché sans tourner s'éteint, comme dans TRIG. Les autres séquenceurs
  restent à décider.

## Idées restantes, rangées par intérêt pour GrvEP

### Fort intérêt

| # | Idée | Dans les firmwares | Chez GrvEP | Effort |
|---|---|---|---|---|
| D1 | **Groove commun** | Le GROOVE d'Overtone remplace le swing de toute la machine. | Le groove de TRIG appliqué à l'horloge commune : tous les séquenceurs en profitent. Le swing du joystick deviendrait la profondeur du groove choisi. Cela touche tous les modes rythmiques et la synchro MIDI (horloge externe : décaler les notes, pas l'horloge). | M |
| D2 | **Glissements de paramètres** (*parameter slides*) | `SLD` / `SLEN` : une valeur verrouillée glisse jusqu'au pas suivant, effets compris. | Dans FM1 et 303S : un pas marqué « glisse » fait glisser le cutoff ou la valeur verrouillée vers celle du pas suivant. Il faut d'abord des p-locks dans ces modes. | M |
| D3 | **P-locks dans les autres séquenceurs** | Le cœur du séquenceur Elektron. | Le geste de TRIG (pas tenu + potard) porté dans DRUMS, SAMPS, FM1 et 303S, avec un stockage par pas dans la banque GEST. C'est ce que le propriétaire a demandé de choisir lui-même (« je te dirai après comment impacter les autres modes »). | M à L |
| D4 | **Suiveur d'enveloppe** comme source de modulation | 2 suiveurs par son (`SRC`, `ATK`, `DEC`, `THR`, `DEP`, `DEST`), sur n'importe quel paramètre. | Une source de plus dans `gModSlots[]` : le niveau d'une piste (`audioBusPeak()`), lissé, module un paramètre d'effet. Exemple : la batterie qui ferme le filtre de FM1. Avec un seuil et une profondeur positive ou négative. | M |
| D5 | **Macros de jeu** | digi_macro : 8 macros, chacune sur 4 paramètres avec une profondeur ±. | Un mode ou une surcouche MACRO : P1-P7 deviennent 7 macros, chacune réglée (bouton tenu + touches) sur jusqu'à 4 paramètres d'effets ou de mode. Le gros du travail : une table « paramètre adressable » commune aux modes. | L |

### Intérêt moyen

| # | Idée | Dans les firmwares | Chez GrvEP | Effort |
|---|---|---|---|---|
| D6 | **Écho à bande à têtes multiples** | TAPE de Digiwerk : `MODE` (têtes 1, 2, 3, 12, 23, 13, 123), `WID`, `AGE` (pleurage, scintillement, souffle). | Un 4e type pour DELAY (`kDelayTypN`), avec 3 têtes au lieu d'une. Son coût CPU est à mesurer (`kFxCostUs[]`). | M |
| D7 | **Compresseur 3 bandes** | CMP3 de Digiwerk : 2 fréquences de coupure, et par bande `THR` / `ATK` / `REL` / `RAT` / `MIX`. | Un type de COMPRESS, mais la grille des 16 FX est pleine. Il prendrait les mêmes 4 potards, avec une page par bande. | M à L |
| D8 | **Arpège Turing Machine** | Digiwerk : une boucle de notes sur la gamme, `LENGTH` 1-16, `LOOP CHANGE` (la chance qu'un pas change). | Dans OMNI ou FM1 : un générateur de motif qui écrit dans le motif actif. Il réutilise la boucle de « Déjà vu », appliquée aux notes d'une gamme. | S à M |
| D9 | **FAIT (2026-12-01, mode METAL)** — **Machine SOPHIE** (percussions métalliques, tuyaux, grosses caisses) | Overtone, portée de *Schwung Sophie* (MIT). | Un instrument de plus dans la banque de FM1, ou un 9e son de DRUMS, porté depuis le code MIT d'origine (vérifier la licence du dépôt Schwung). | M |
| D10 | **Changement de motif instantané** | Overtone : le motif choisi démarre au pas où il en serait, pas à la fin de la mesure. | Une option des séquenceurs à côté de l'attente de fin de mesure (TRIBE, TRIG) : B4 tenu + B1 = « tout de suite ». | S |
| D11 | **Valeur jouée sur les potards** | Overtone : l'écran montre la valeur réellement jouée (locks, glissements, LFO). | Le popup des potards de TRIG et FM1 affiche la valeur modulée (lock, LFO) à côté de la valeur de base. | S |

### Plus tard, ou couvert ailleurs

| # | Idée | Où c'est traité |
|---|---|---|
| D12 | **FAIT (2026-12-01, mode LOOP : une mesure capturée sur la carte, 16 tranches)** — Machine LOOP (boucleur 8 s par piste, `TAPE` / `STRC`) | Proposition 12 (sampler, enregistrement, resampling) |
| D13 | Machine THRU (une piste passe dans le filtre d'une autre) | RACK : une entrée « piste » dans le rack serait le moyen naturel |
| D14 | Effets insérés par piste (2 emplacements par piste) | Notre chaîne FX est commune (un seul rendu, `audioEngineRenderBlock()`) ; par piste, il faudrait un FX par bus de MASTER : le budget CPU l'interdit pour l'instant (`FX_LOAD_MAX`) |
| D15 | Plaits, Juno, 303 en machines | Plaits / Braids (`T_MIOSC`) est déjà dans le moteur vendorisé ; la 303 existe (I303, 303S) |

## Proposition d'ordre

Le propriétaire décide. Si on suit l'intérêt et l'effort :
1. **D1**, le groove commun, après avoir écouté celui de TRIG.
2. **D3**, les p-locks des autres séquenceurs ; ce sera le moment de dire comment toucher les autres modes.
3. **D4**, le suiveur d'enveloppe ; il pose la base de D5, les macros.
4. **D2**, les glissements de paramètres ; il a besoin de D3.

## Sources

- Overtone : https://github.com/complex-ping/overtone
- Digiwerk (dn2-cfw) : https://github.com/naturarum/dn2-cfw
- DN2 WISHES : https://github.com/w0ts/dn2-wishes
- digi_macro : https://github.com/toonst/digi_macro
- elekloader : https://github.com/elekloader/elekloader
