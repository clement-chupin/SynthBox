# 01 — Versionner le plan de migration et suivre les stubs restants

**Statut** : faite (2026-11-01) · **Priorité** : haute · **Effort** : S

## Réalisé

- Le plan d'origine (`~/.claude/plans/...`) n'a pas pu être récupéré : il est resté sur l'autre
  machine. Comme l'objectif a changé (retirer AMY au profit d'un DSP maison), un **nouveau plan
  versionné** le remplace : `structure/MIGRATION_PLAN.md`. Il contient l'état par mode, les règles
  et les phases A à E.
- `tools/amy_report.py` remplace le `/tmp/gen_stubs.py` perdu. Il donne en markdown les fonctions
  vides de la façade (avec le nombre d'appels dans `main.cpp`, triées), les usages directs d'AMY
  dans `src/`, et les fichiers de build qui le citent encore.
- Toutes les références au chemin hors dépôt sont mises à jour (`CLAUDE.md`, `README.md`,
  `platformio.ini`, commentaires de `audio_engine.cpp`).
- Découverte de l'inventaire : 45 fonctions vides encore appelées. **STONE, GRANU, BREAK, CRUNCH et
  TRACKER sont muets**, le choke hi-hat ne fonctionne plus, et le strum d'OMNI joue encore sur AMY.
  Tout cela est planifié dans `MIGRATION_PLAN.md`.

---
*Fiche d'origine ci-dessous.*

## Constat

- `CLAUDE.md`, `README.md`, `platformio.ini` et `src/audio_engine.cpp` renvoient tous vers
  `~/.claude/plans/mutable-nibbling-melody.md` pour « l'état exact de chaque mode ».
- **Ce fichier n'existe pas sur ce PC** (`~/.claude/plans/` est vide). Il se trouve hors dépôt, sur
  une autre machine. La source de vérité de la migration n'est donc ni versionnée, ni partagée avec
  l'ami auteur du moteur.
- L'état réel se reconstitue seulement en lisant `audio_engine.cpp`. Le bloc « Generated no-op
  stubs » (vers la ligne 1816) contient encore **~28 fonctions vides**. Son en-tête dit qu'il se
  régénère avec `/tmp/gen_stubs.py`, un script lui aussi hors dépôt et perdu.
- Des commentaires parlent de « Phase 1 (current) » alors que les phases 5 (303), 7 (modular) et une
  partie des FX ont été faites depuis.

## Proposition

1. Récupérer le plan sur l'autre machine et le copier dans `structure/MIGRATION_PLAN.md`. Mettre à
   jour toutes les références (CLAUDE.md, README, platformio.ini, commentaires de
   `audio_engine.cpp`).
2. Ajouter en tête de ce fichier un **tableau d'état par mode** :

   | Mode | Moteur actuel | Fonctions façade utilisées | Stubs restants | Vérifié simu | Vérifié carte |
   |---|---|---|---|---|---|

3. Versionner un petit script `tools/stub_report.py`, qui remplace `/tmp/gen_stubs.py` :
   - il parse `audio_engine.h` et `audio_engine.cpp` ;
   - il liste les fonctions dont le corps ne contient que des `(void)x;` ou un `return` constant ;
   - pour chacune, il compte les appels depuis `main.cpp` (`grep -c`), ce qui donne directement
     **les stubs les plus « visibles » à traiter en premier** ;
   - il sort un tableau markdown à coller dans `MIGRATION_PLAN.md`.
4. Mettre à jour les commentaires « Phase 1 (current) » de `audio_engine.cpp`.

## Critère de « fait »

- `grep -rn "mutable-nibbling-melody" .` ne renvoie plus de chemin hors dépôt.
- `python3 tools/stub_report.py` produit la liste triée par nombre d'appels.

## Risques

Aucun sur le code. Il faut juste retrouver la dernière version du plan (vérifier sur la machine
d'origine, chemin `~/.claude/plans/`).
