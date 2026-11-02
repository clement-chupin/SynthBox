# 18 — Intégrer le rack, la FM, les Strings et les outils de samples de la Ritual Machine

**Statut** : en cours (2026-11-01 : mode RACK fait, étapes 1 et 2) · **Priorité** : haute, après le retrait d'AMY (proposition 02) · **Effort** : L à XL

Source : le projet de l'ami, `https://github.com/sevenist/SevenistSynth_RitualMachine` (cloné dans
`~/projects/SevenistSynth_RitualMachine`). Son moteur (`framework/engine/`) est déjà copié dans
`engine/` ; son application (`apps/ritual_machine/`) et ses cartes (`framework/boards/`) ne le sont pas.

## Choix du propriétaire (2026-11-01)

- **Rack modulaire** : un **nouveau mode RACK**, dans l'onglet SYNTH, aux conventions de GrvEP (menu,
  FX, potards, boutons).
- À récupérer aussi : **FM 6 opérateurs (DX7)**, **Strings**, **outils de samples**.
- Ordre : **retirer AMY d'abord** (propositions 02 / `structure/MIGRATION_PLAN.md` phases C et D),
  puis cette intégration, sur une base propre et avec la RAM récupérée.

## Ce qui existe chez lui

| Élément | Où | Réutilisable tel quel ? |
|---|---|---|
| Modèle du rack : 16 emplacements, 2 branches + ligne M, sources / processeurs / modulateurs, cibles de modulation, Para | `apps/ritual_machine/src/core/rack.c/.h` (C pur, sans dessin ni audio) | Oui |
| Compilateur rack → `GraphDesc` du moteur (identifiants de nœuds stables, reconstruction sans perdre l'état) | `apps/ritual_machine/src/platform/engine/rack_graph.cpp/.h` | Oui, c'est le même moteur |
| Paramètres, presets, historique | `core/synth_params.*`, `core/patch.*`, `core/history.*` | À évaluer |
| Écran du rack (lignes 1 / 2 / M, cellules de 32 px, popup Edit / Type / Insert / Tgt / Prm / Dpth / Row / Para...) | `core/scr_rack.c` + sa boîte à outils (`ui_screen`, `framework/ui/gui.c`, sprites) | À adapter aux contrôles de GrvEP |
| FM DX7 : 32 algorithmes, 128 patchs | `core/dx7*.c`, module `T_DX7` (déjà dans `engine/`) | Oui |
| Strings : jusqu'à 32 voix, chorus d'ensemble | type de synthé du rack, module `T_STRINGS` (déjà dans `engine/`) | Oui |
| Outils de samples : découpe, trim, normalize, reverse, time-stretch, Paulstretch, lo-fi, Capture | `app_capture.c`, `engine/offline/`, `engine/sampler/capture.*` (déjà dans `engine/`) | En partie (le traitement est dans `engine/offline`) |
| Sortie audio I2S de la carte (même brochage que GrvEP) | `framework/boards/hwv1/audio_out_esp32.cpp` | Oui : sert la phase C de la migration |

## Plan proposé (à détailler au démarrage)

1. **[fait 2026-11-01] Mode RACK, son.** Copier `rack.c` et `rack_graph.cpp` (en gardant l'en-tête d'auteur), créer un
   rôle moteur « rack » dans la façade (une instance d'`Engine`, graphe dans le `scratchGraph()` en
   PSRAM), jouer un rack par défaut au clavier. Tests : un script par type de module.
2. **[fait 2026-11-01] Mode RACK, édition.** Écran inspiré de son onglet RACK, avec les contrôles de GrvEP : le joystick
   choisit la cellule et la ligne, un clic ouvre le menu du module, les potards P4-P7 règlent les
   paramètres du module sélectionné, B1 = FX comme partout, B2 = profondeur ou cible de la modulation.
   Images de référence OLED dans `tests/sim/golden/`.
3. **Sauvegarde des racks** sur la SD, à brancher sur la proposition 03.
4. **FM (DX7)** : un mode FM (ou un type de rack) avec les 128 patchs ; navigation par catégories
   comme PRESETS.
5. **Strings** : idem.
6. **Outils de samples** : découpe et traitements hors ligne dans SAMPL et GRANU ; Capture comme
   rééchantillonnage (rejoint la proposition 12).

## Points d'attention

- **Licence** : le code de l'ami n'a pas de fichier de licence (seul le code Mutable Instruments
  qu'il intègre est MIT). Lui faire choisir une licence avant toute diffusion (proposition 15).
  Garder un en-tête « auteur : sevenist » sur chaque fichier repris.
- **RAM** : une instance d'`Engine` de plus coûte de la RAM interne (file de commandes) et un tas de
  modules. À mesurer avec `tools/check_ram_budget.py` et sur la carte, en profitant de la RAM rendue
  par le retrait d'AMY.
- **CPU** : son rack peut aller jusqu'à 8 voix × 16 modules. Fixer un budget par voix, mesuré sur la
  carte avec les statistiques de `audio_out` (blocs en retard).
- **Brochage du haut-parleur** : sa carte documente GPIO 5 = LM4871 (actif bas), le `HWConfig.h` de
  GrvEP dit MAX98357A (actif haut). GrvEP ne pilote pas ce GPIO : ne pas reprendre son code de
  haut-parleur sans vérifier sur la carte.
