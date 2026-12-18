# 10 — Rationaliser les 46 modes et l'accès aux FX

**Statut** : faite (close le 2026-12-17) · **Priorité** : moyenne · **Effort** : M

## Clôture (2026-12-17)

Le propriétaire a fusionné les modes lui-même, au fil des demandes (le critère de « fait » est tenu : moins d'entrées, aucune
fonction perdue, FX partout où un mode produit du son) :
- **Synthés** : l'onglet SYNTH ne garde que FM1, DX7 (FM2) et RACK ; SYNTH, PRSET, PKMN, SERUM, MOD2, FELU, AMBNT sont partis
  dans FM1 / RACK (2026-11-13) ; OMNI, I303, LIFE, SWRN, EXP2, EXP3 supprimés (2026-12-10).
- **Batterie** : un seul DRUMS (MODE_DRUMS2) qui a absorbé METAL, l'ancien DRUMS (TRIBE), ALEA, TRIG et MACHINE (2026-12-09) ;
  GROOV + EUCLI = EUCLI ; X0X retiré ; GEST sur 4 x 4, GEST2 retiré (2026-12-14) ; 303S retiré (2026-12-16).
- **Samples** : STONE, GRANU, BREAK et SLICER = SLICER (2026-12-10) ; SAMPL = MICRO (2026-12-06).
- TRACKER et CRUNCH retirés avec AMY (2026-11-01). Le code devenu inaccessible est listé dans `structure/CLEANUP.md`.
- Menu HWV2 : SYNTH 3, SAMPL 6, GENER 4, SEQNC 8, AUTRE 15 entrées ; les thèmes peuvent réorganiser les onglets (`ONGLET=`).
- La « revue d'usage » s'est faite ainsi, mode par mode ; l'onglet AUTRE (outils, LIGHT, ANIM, VID...) reste à trier si le
  propriétaire le souhaite, sans en faire une tâche ouverte ici.

## Avancement (2026-10-30)

Choix du propriétaire : fusionner les 3 paires, 5 onglets thématiques, onglet RÉCENTS en premier,
FX dans les modes qui n'y avaient pas accès.

- [x] NOOB+NOOB2, OMNI+OMNI2 : une entrée chacun. P2 parcourt les 35 SynthShapes puis les
      6 presets ambiants, en conservant les réglages au changement de moteur
      (`noobSetVoice()` / `omniSetVoice()`).
- [x] DRUMS2+DRUMS3 donnent « X0X » : P2 choisit le kit 808/909, et le pattern, la banque et le
      transport suivent le kit (`drumsSetKit()`).
- [x] Menu en 6 onglets RECNT / SYNTH / SAMPL / GENER / SEQNC / AUTRE. Plus de défilement
      (8/5/8/10/11 entrées), tailles calculées par `sizeof`.
- [x] RECNT : les 9 derniers modes, mémorisés en NVS (simulateur/Android : fichier ; Web : en
      mémoire seulement).
- [x] FX (B2, avec FX Punch) dans LIFE, GEN, SWARM.
- [ ] TRACKER : n'est plus listé dans le menu, et son audio est un stub vide dans le nouveau
      moteur. Décider s'il faut le réactiver (après sa migration audio) ou le retirer.
- [ ] Revue d'usage avec le propriétaire (modes à reléguer).
- Vérifié dans le simulateur (scénario headless : bascules de moteur, conservation des réglages,
  son présent après bascule, persistance des récents sur 2 lancements, captures OLED) et build
  ESP32 OK (RAM +72 octets). Testé sur carte le 2026-10-30 (même scénario + 20 bascules sans fuite mémoire).

## Constat

- `enum AppMode` compte **46 modes**. Plusieurs sont des variantes proches, nées de demandes
  successives :
  - NOOB / NOOB2, OMNI / OMNI2 : même UI, autre moteur (synthé vs ambient) ;
  - DRUMS2 / DRUMS3 : même template, réglage 808 vs 909 ;
  - DRUM2 / DR2 / DRUMS2 / DRUMS3 / GROOVE / EUCLI : six séquenceurs de batterie ;
  - 303S / 303S2 / I303 ;
  - EXP / EXP2 / EXP3 / POKEMON : modes « jouets » ;
  - SAMPLE / SS2 / STONE / CRUNCH / GRANULAR2 / BREAK / DJ : sampler.
- Le menu est une grille 3×5 par catégorie (`kMenuCatInstr/Seq/Aut[]`), donc plusieurs pages à
  parcourir au joystick.
- HANDOFF §6.1 : **le menu FX manque dans LIFE, GEN, SWARM, TRACKER**, ce qui empêche aussi FX Punch
  dans ces modes.
- Le précédent du HANDOFF (§6.8) va dans le même sens : « enrichir un mode existant (nouveaux algos)
  a mieux marché que créer un mode jumeau ».

## Proposition

1. **Fusionner les jumeaux** par un sélecteur interne plutôt qu'une entrée de menu :
   - NOOB + NOOB2 → NOOB avec un choix moteur « Synth / Ambient » ;
   - OMNI + OMNI2 → idem ;
   - DRUMS2 + DRUMS3 → DRUMS avec un « Kit : 808 / 909 / … » (ouvre la porte à d'autres kits).
   Cela fait au moins 3 entrées de moins, sans perte de fonction.
2. **Favoris / récents** : un 4ᵉ onglet du menu avec les 8 derniers modes utilisés, mémorisés via
   la proposition **03** (NVS). C'est le geste le plus fréquent.
3. **Accès FX partout** (HANDOFF §6.1) : appliquer la recette documentée à LIFE/GEN/SWARM (B2 libre)
   et TRACKER (appui long B1).
4. **Revue d'usage** avec le propriétaire : marquer les modes réellement utilisés. Les autres
   peuvent passer dans une catégorie « Labo », plus loin dans le menu, plutôt que d'être supprimés.
5. Avec la proposition **05**, un mode « caché » devient un simple drapeau.

## Critère de « fait »

- Moins d'entrées de menu, aucune fonction perdue, FX accessibles dans tous les modes qui produisent
  du son.

## Risques

- Habitudes de l'utilisateur et `docs/GUIDE_UTILISATEUR.md` à mettre à jour.
- Les patterns sauvegardés (si **03** est faite avant) doivent survivre à la fusion : prévoir
  l'identifiant de mode dans le format et une table de correspondance.
