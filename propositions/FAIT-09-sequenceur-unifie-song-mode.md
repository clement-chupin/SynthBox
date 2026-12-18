# 09 — Modèle de séquenceur commun, chaînage de patterns, p-locks

**Statut** : faite (close le 2026-12-17) · **Priorité** : moyenne · **Effort** : L

## Constat

- Une dizaine de séquenceurs indépendants dans `main.cpp`, chacun avec ses propres tableaux, son
  propre tick et ses propres fonctions de copie/sauvegarde : DRUM2, DR2 (64 pas), SYSEQ, 303S,
  303S2, SS2, GROOVE, EUCLI, CRUNCH, TRACKER, BREAK, plus GEST qui gère des slots de patterns
  au-dessus de certains d'entre eux.
- Certains ticks tournent « sans condition de mode » (DRUM2/SYSEQ/SS2/303S2 continuent en
  arrière-plan), d'autres non. Le comportement varie d'un séquenceur à l'autre (voir l'entrée Y du
  HANDOFF, glissando qui ne s'interpolait que si l'écran affichait 303S).
- MODE_GROOVE montre déjà la bonne direction : un séquenceur unifié (drums + synth + 303 avec
  accent/slide/probabilité/ratchet et longueur par piste).
- Il manque ce qu'on trouve sur les grooveboxes de référence (Deluge, Elektron, LXR, Plinky) :
  **chaînage de patterns / song mode**, **paramètres par pas** (p-locks) et **motion recording**.

## Proposition

### Étape 1 : horloge unique
- `Clock` global (BPM, swing, PPQN 96, play/stop, source interne ou MIDI de la proposition **07**)
  qui cadence **tous** les séquenceurs, à partir d'une seule tâche à haute priorité.
- Chaque séquenceur s'abonne : `onTick(uint32_t tick)`. Il n'y a plus d'horloges locales.

### Étape 2 : structure de données commune
```cpp
struct Step  { uint8_t note, vel, flags /*acc,slide,mute*/, prob, ratchet, microTiming; uint8_t lockMask; };
struct Lock  { uint8_t param; uint8_t value; };            // p-locks, pool partagé
struct Track { uint8_t length, division, instrument; Step steps[64]; };
struct Pattern { Track tracks[N]; };
```
- Les modes gardent leur UI propre (EUCLI dessine des anneaux, DR2 adresse en 4.4.4…), mais lisent
  et écrivent ce modèle commun. Copier/coller, sauvegarde (**03**) et MIDI sont alors écrits une
  seule fois.

### Étape 3 : fonctions nouvelles
- **Song mode / chaîne** : liste ordonnée `(pattern, répétitions)`, éditée sur la grille (GEST
  pourrait devenir cet éditeur).
- **P-locks** : maintenir un pas et tourner un potard enregistre la valeur de ce paramètre pour ce
  pas seulement (modèle Elektron).
- **Motion recording** : en enregistrement, les mouvements de potards sont capturés par pas (base
  possible : `T_MSEQ` du moteur, voir **08**).
- **Fill / conditions de pas** (1:2, 3:4, FILL), simples à ajouter une fois le modèle en place.

## Ordre de migration conseillé

GROOVE (déjà le plus général) → DRUM2/DRUMS2/DRUMS3 → SYSEQ → 303S → EUCLI → le reste. Garder la
compatibilité de chargement des anciens patterns avec la proposition **03**.

## Risques

- Changement de « feel » si le timing interne change : comparer le tick audio avant/après avec un
  script de test (**04**).
- La taille mémoire des patterns × slots : à mettre en PSRAM (**06**).

## Clôture (2026-12-17)

Choix du propriétaire (2026-12-17) : **le mode song dans GEST**, et **le modèle de séquenceur commun est abandonné**. Les modes
gardent leurs propres données, car les fusions (DRUMS, SLICER, SAMPL) les ont déjà réduites.

- **GEST SONG** (`src/modes/gest_song.inc`) : F2 fait tourner GEST entre LOOP, LIVE et SONG. Une chanson compte au plus
  32 scènes ; chacune donne un pattern par ligne (DRUMS, SAMPS, FM1, DX7) et une durée de 1 à 16 mesures. Encodeur B : le
  curseur (à l'arrêt, la scène est appliquée tout de suite). Touche : le pattern de la scène. B1 AJOUT, B2 SUPPR, B3 MESURES.
  En lecture, les scènes s'enchaînent à la fin de leurs mesures, sur l'horloge partagée. La chanson est dans les projets
  (`kPj[]` « gestSong »). Test `sim_hwv2/92_gest_song`.
- Les autres points de la fiche existaient déjà : l'horloge commune, le chaînage (DRUMS CHAIN, LIVE), les conditions et les
  p-locks (DRUMS : pas tenu + K1-K4, conditions de TRIG), l'automation (`auto_rec.inc`).
- La ligne DRUMS de GEST est le vrai DRUMS (MODE_DRUMS2) depuis le 2026-12-17.
