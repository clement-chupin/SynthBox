# 14 — Documentation : alléger HANDOFF, changelog, docs périmées

**Statut** : idée · **Priorité** : basse · **Effort** : S

## Constat

- `structure/*.md` totalise environ 4 800 lignes. `HANDOFF.md` à lui seul fait environ 900 lignes,
  dont environ 700 de **chronologie** (entrées A → AM…), ce qui le rend lourd à lire à chaque reprise
  du projet, en particulier par un agent IA qui doit le charger en contexte.
- Certaines informations sont **périmées** depuis le fork :
  - HANDOFF §1 décrit AMY comme « le » moteur et `main.cpp` à « ~15 000 lignes » (il en fait
    environ 19 000) ;
  - HANDOFF §2.8 donne un chemin de mémoire Claude d'une autre machine
    (`-home-cchupin-projects-GrvEP`) ;
  - le README parle encore du « piège des deux copies d'AMY à synchroniser à la main », résolu
    depuis (une seule copie) ;
  - le README indique que `releases/` contient les binaires de GrvEP d'origine, pas du fork ;
  - le plan de migration est référencé hors dépôt (proposition **01**).
- `structure/prompt_claude.txt` et `prompt.txt` (racine) : notes brutes, sans rôle clair.

## Proposition

1. Sortir la chronologie de HANDOFF dans `structure/CHANGELOG.md` (ou `HISTORY.md`). HANDOFF garde :
   état actuel, règles de collaboration, pièges, travail en attente, soit environ 200 lignes.
2. Corriger les informations périmées listées ci-dessus, et ajouter un paragraphe « état de la
   fusion » qui renvoie à `structure/MIGRATION_PLAN.md`.
3. Pour les « pièges » qui deviennent impossibles une fois une proposition faite (par ex. `kIsSeq`
   après **05**, `S2F` après **02**), les marquer « obsolète depuis … » plutôt que les supprimer
   tout de suite.
4. Déplacer `prompt.txt` dans `structure/archive/`.
5. Mettre à jour `docs/GUIDE_UTILISATEUR.md` au fil des propositions visibles par l'utilisateur
   (**03**, **07**, **10**).

## Critère de « fait »

- Un nouvel agent peut reprendre le projet avec CLAUDE.md + HANDOFF (< 300 lignes) + MIGRATION_PLAN.
