# 19 — Ce que les Electribe de Korg peuvent apporter

**Statut** : en cours — le mode TRIBE (2026-11-21) essaie E1-E6, E8, E9, puis (2026-11-24) E10 et E13 à part, sans toucher aux autres modes ; le propriétaire dira ensuite lesquelles porter ailleurs · **Priorité** : à décider idée par idée · **Effort** : S à L selon l'idée

Le propriétaire (2026-11-21) : « Intéresse-toi à la logique des Electribe de Korg. Ils peuvent nous apporter des modes et
de nouvelles méthodes d'ergonomie pour notre instrument. »

Sources lues :
- les manuels de l'Electribe 2 et de l'Electribe Sampler (2014-2016) : le mode d'emploi et le guide des paramètres ;
- la page « workflow » de Korg ;
- le manuel de l'ESX-1 (2003).

Les manuels des ER-1, EA-1, ES-1 et EMX-1 n'ont pas été trouvés. Les liens sont dans la dernière section.

## Ce qui fait la logique Electribe

1. **Les pads changent de rôle selon un mode de pads.** Les mêmes 16 pads servent tour à tour à déclencher, à éditer les
   pas, à jouer en clavier ou en accords, à sauter de pas (*step jump*) ou à choisir un motif (*pattern set*). GrvEP le
   fait déjà mode par mode ; l'Electribe le fait à l'intérieur d'un seul mode, d'un geste.
2. **Tout se joue pendant la lecture, sans arrêter.**
   - On choisit une partie sans la faire sonner.
   - On efface en direct en tenant un pad : ses notes disparaissent au passage de la tête de lecture.
   - Mute et solo se font d'un geste.
   - Un changement de motif tombe **à la fin du motif en cours**, jamais au milieu.
3. **Les potards s'enregistrent.** C'est la *motion sequence* : en REC, un tour de potard est gardé pas par pas, puis
   rejoué.
4. **Un SHIFT + un pad ouvre un réglage.** Shift + pad 1 = swing, Shift + pad 7 = dernier pas, Shift + pad 14 = effacer
   la séquence... Il n'y a jamais de menu profond.

## Idées, rangées par intérêt pour GrvEP

Pour chaque idée : ce que fait l'Electribe, puis ce que ce serait chez nous (32 touches, 4 boutons, joystick, 7
potards, écran 128x128).

### Fort intérêt

| # | Idée | Electribe | Chez GrvEP | Effort |
|---|---|---|---|---|
| E1 | **Changement de motif à la fin de la mesure** | Le motif choisi attend la fin de celui qui joue. | Aujourd'hui, `seqPatSelect()` change tout de suite, au milieu de la mesure. Le motif demandé serait mis en attente et affiché « P2→P3 », puis appliqué au pas 0. La lecture CHAINE de DRUMS le fait déjà à la mesure. | S |
| E2 | **Motion sequence** | En REC, un tour de potard est gardé par pas. Deux modes : *Smooth* (continu) ou *Trigger Hold* (la valeur au moment de chaque note). | En REC, P4-P7 (pitch, durée, volume...) seraient gardés pour chaque pas de la piste, puis rejoués à chaque tour. Effacement : B4 tenu + JY bas, comme un motif. Le plus gros apport musical. | M à L |
| E3 | **Dernier pas par piste (polymétrie)** | *Last Step* de 1 à 16 par partie : un motif de 11 pas contre un de 16. | Une longueur par piste (DRUMS, SAMPS, FM1, 303S en a déjà une). Les pas au-delà restent gardés mais muets. Réglage : bouton tenu + touche de pas = le dernier pas. | S à M |
| E4 | **Effacement en direct** | *Part Erase* : on tient le pad d'une partie, ses notes s'effacent au passage de la tête. | Dans DRUMS / SAMPS : B2 tenu + une touche de pad efface ce pad tant qu'on tient, sans arrêter la lecture. | S |
| E5 | **Roll** | Le pad tenu se répète 2, 3 ou 4 fois par pas. | En lecture, un pad tenu sur la rangée du bas se répète ; le joystick Y choisit 2, 3 ou 4 frappes par pas. Avec REC, les frappes s'écrivent sur les pas (DBL existe déjà pour 2). | S |
| E6 | **Mute / solo d'un geste** | Tenir Part Mute + un pad ; Solo pareil. | MASTER coupe déjà une piste entière. Il manque le mute d'un pad dans DRUMS / SAMPS : B3 tenu + une touche du bas, le pad s'éteint sur les LED. | S |

### Intérêt moyen

| # | Idée | Electribe | Chez GrvEP | Effort |
|---|---|---|---|---|
| E7 | **Chaîne avec répétitions** | Par motif : *CHAIN TO* (le motif suivant) et *CHAIN REPEAT* (1 à 64 tours). | La lecture CHAINE de DRUMS (2026-11-20) passe au motif rempli suivant à chaque mesure. Il manquerait un nombre de tours par motif (1, 2, 4, 8), réglé dans GEST. Lien avec la proposition 09 (song mode). | S |
| E8 | **Pattern set sur les touches** | Tenir *Pattern Set* + un pad = sauter à ce motif (changement à la fin du motif). | B4 tenu + une des 8 touches d'une rangée = le motif 1 à 8, sans passer par GEST. Va avec E1. | S |
| E9 | **Step jump** | En lecture, un pas pressé fait sauter la tête ; plusieurs pas pressés forment une boucle. | B1 tenu + une touche de pas = saut, deux touches = boucle sur la plage (bégaiement en live). | M |
| E10 | **Effets de séquence** | *Seq Reverse*, *Seq Doubler*, *Odd/Even Stepper* : des effets qui jouent sur l'ordre des pas, pas sur l'audio. | Quatre « FX » de lecture sur l'horloge commune : à l'envers, double vitesse, pas impairs seuls, pas pairs seuls. Ils ne coûtent aucun CPU audio. | M |
| E11 | **FX maître au XY avec HOLD** | Le pad tactile X/Y pilote l'effet maître ; HOLD le fige à son relâchement. | Le joystick pilote deux paramètres de l'effet actif ; le clic fige (HOLD). Le FX Punch existe déjà ; il manquerait le XY et le HOLD. | M |
| E12 | **Groove templates** | 25 grooves (conga, crescendo...) avec une profondeur, par partie. | Des courbes de vélocité / décalage par piste, qui s'ajoutent au swing commun du joystick. | S à M |
| E13 | **Annuler** | Shift + < annule la dernière opération. | Une annulation de la dernière modification de motif (une seule copie du motif avant le geste). | S |

### Plus tard, ou déjà couvert ailleurs

| # | Idée | Où c'est traité |
|---|---|---|
| E14 | Resampling : un motif ou une partie rendus en sample | Proposition 12 (sampler, enregistrement, resampling) |
| E15 | Time Slice avec un seuil de détection | BREAK, et l'étape 3 de `structure/SAMPLER_PLAN.md` (découpe sur les attaques) |
| E16 | Mode clavier / gamme / accords sur les pads | STONE (chromatique), OMNI (accords) ; une gamme commune serait un réglage global |
| E17 | Song mode / event recorder | Proposition 09 (séquenceur unifié, song mode) |
| E18 | Échantillonnage à l'entrée audio | Pas d'entrée audio connue sur la carte |
| E19 | Pages SHIFT + pad | Notre schéma est « bouton tenu + joystick ». Un « bouton tenu + touche » pour les réglages du séquenceur (swing, longueur, dernier pas, groove) serait le prolongement naturel, à définir avec E3 et E8. |

## Fait dans TRIBE le 2026-11-24

Le propriétaire : « j'adore le mode TRIBE, il permet d'explorer plein de manières de faire du live ».
- **E10, effets de séquence** : B2 tenu + la 2e rangée = REV, PING, RND, X2, /2, IMPR, PAIR, OFF (un par famille).
- **E13, annuler** : B2 tenu + joystick à gauche échange le motif avec sa copie d'avant le dernier geste (encore : rétablir).
- Le pas tenu + P4-P6 (D3 de la proposition 20) et une aide à l'écran qui suit ce qui est tenu.
- **E11, fait (2026-11-24)** : dans TRIBE, avec un FX allumé et rien de tenu, le joystick pilote deux paramètres continus du dernier FX allumé (X = le 1er, Y = le 2e, depuis leurs valeurs jusqu'à leurs bornes ; au centre ils reviennent) ; le clic fige (HOLD), un 2e clic relâche. FILT s'arrête à 8 kHz / Res 2,0 (au-delà, le motif 2 saturait). Sans FX, le joystick reste le swing et le clic le menu. Test `67_tribe_xy`.
- Restent pour TRIBE : E7 (chaîne avec répétitions), E12 (grooves : ceux de TRIG).

## Proposition d'ordre

Le propriétaire décide. Si on suit l'intérêt et l'effort :
- d'abord **E1 + E8** (le changement de motif propre et choisi au doigt) ;
- puis **E4 + E5 + E6** (le jeu en direct, chacun petit) ;
- puis **E3** (la polymétrie) ;
- enfin **E2** (la motion sequence), qui est le plus gros chantier et le plus musical.

## Sources

- Electribe 2 / electribe sampler, mode d'emploi : https://www.adorama.com/col/productManuals/KOELCTRB2SRD.pdf
- Electribe 2, guide des paramètres (avec le tableau des raccourcis Shift) : https://www.allfordj.ru/upload/iblock/e90/rukovodstvo_polzovatelya_korg_electribe_2.pdf
- Korg, page workflow : https://www.korg.com/uk/products/dj/electribe/workflow_2.php
- ESX-1, manuel : https://archive.org/download/manualsonline-id-49311c31-a76e-47c4-be71-f4dd6e3d9c1d/49311c31-a76e-47c4-be71-f4dd6e3d9c1d.pdf
