# Propositions d'amélioration — GrvEP-fusion

Ce dossier garde en mémoire les améliorations envisagées pour le projet. **Une proposition = un
fichier `.md`** : constat (ce qui a été observé dans le code au 2026-10-29), proposition détaillée,
étapes, risques, critère de « fait ». Rien ici n'est encore implémenté. Une proposition retenue,
abandonnée ou terminée garde son fichier, avec son statut mis à jour en tête.

Statuts possibles : `idée` · `retenue` · `en cours` · `faite` · `abandonnée`.
Une proposition **faite** voit son fichier renommé avec le préfixe `FAIT-`, ce qui sépare d'un coup d'œil les tâches effectuées des tâches restantes.

## Vue d'ensemble du projet (état au 2026-10-29)

- Firmware de groovebox ESP32-S3 + 3 cibles de simulation (SDL2 Linux/Windows, Android, WASM).
- ~25 000 lignes d'application, dont **`src/main.cpp` ≈ 19 000 lignes** (UI + logique des 46 modes)
  et `src/audio_engine.cpp` ≈ 3 400 lignes (façade audio).
- **Deux moteurs audio en parallèle** : AMY (historique, événementiel) et le moteur à graphe vendorisé
  dans `engine/` (issu de SevenistSynth_RitualMachine). La façade `audio_engine.cpp` bascule mode par
  mode vers le nouveau moteur ; il reste **~28 fonctions vides** (« no-op stubs »).
- Le nouveau moteur embarque des modules **encore inutilisés** par la façade : Plaits/Braids
  (`T_MIOSC`), DX7 (`T_DX7`), cordes Karplus (`T_STRINGS`), Ensemble, Phaser, séquenceur de motion
  (`T_MSEQ`), capture audio (`engine/sampler/capture.*`).
- Tests automatisés headless et CI en place (proposition 04). Les patterns et réglages **ne sont pas sauvegardés sur la SD**
  (RAM uniquement). Le MIDI USB sert surtout en sortie, l'entrée ne pilote que les LEDs de MODE_MIDI.
- Le plan de migration est maintenant versionné : `structure/MIGRATION_PLAN.md` (proposition 01, faite).

## Index

| # | Proposition | Domaine | Priorité | Effort | Statut |
|---|---|---|---|---|---|
| 01 | [Plan de migration versionné + tableau de suivi des stubs](FAIT-01-plan-migration-dans-le-depot.md) | Organisation | **Haute** | S | **faite** |
| 02 | [Terminer la migration puis retirer AMY](FAIT-02-finir-migration-retirer-amy.md) | Audio | **Haute** | XL | **faite** (2026-11-01) |
| 03 | [Sauvegarde sur SD des patterns, réglages et projets](03-sauvegarde-projets-sd.md) | Fonction | **Haute** | M | idée |
| 04 | [Tests automatisés headless + CI](FAIT-04-tests-automatises-et-ci.md) | Qualité | **Haute** | M | **faite** |
| 05 | [Découper `main.cpp` en modes autonomes (interface `Mode`)](05-decoupage-main-cpp-interface-mode.md) | Architecture | Moyenne | L | en cours (table `kModes[]`, 4 modes migrés, 2026-11-24) |
| 06 | [Budget RAM interne : mesurer, déplacer en PSRAM, surveiller](FAIT-06-budget-ram-interne.md) | Robustesse | **Haute** | M | **fait** (carte : 102 Ko libres après le démarrage au lieu de 73) |
| 07 | [MIDI complet : horloge in/out, notes entrantes, CC](07-midi-horloge-et-entree.md) | Fonction | Moyenne | M | en grande partie faite |
| 08 | [Exploiter les modules inutilisés du moteur (Plaits, DX7, Strings…)](08-exploiter-modules-moteur.md) | Son | Moyenne | M | en cours (DX7 et Strings dans RACK, mesurés et plafonnés ; Plaits trop lourd à 4 voix) |
| 09 | [Modèle de séquenceur commun, chaînage de patterns, p-locks](09-sequenceur-unifie-song-mode.md) | Fonction | Moyenne | L | idée |
| 10 | [Rationaliser les 46 modes et l'accès aux FX](10-rationaliser-les-modes.md) | UX | Moyenne | M | en cours |
| 11 | [Chaîne master : gain staging, limiteur, mixage des deux moteurs](11-chaine-master-gain-staging.md) | Son | Moyenne | S | idée |
| 12 | [Sampler : enregistrement, resampling, préconversion de la bibliothèque](12-sampler-enregistrement-resampling.md) | Fonction | Basse | M | idée |
| 13 | [Robustesse : watchdog, codes retour, journal de crash](13-robustesse-watchdog-crashlog.md) | Robustesse | Moyenne | S | idée |
| 14 | [Documentation : alléger HANDOFF, changelog, docs périmées](14-documentation-et-changelog.md) | Docs | Basse | S | idée |
| 15 | [Licences et mentions tierces](15-licences-et-mentions-tierces.md) | Légal | **Haute** (avant diffusion) | S | idée |
| 16 | [Releases automatisées et démo web publique](16-releases-et-demo-web.md) | Diffusion | Basse | S | idée |
| 17 | [Taille du dépôt : `old_project/`, binaires, `lib/`](17-taille-du-depot.md) | Organisation | Basse | S | idée |
| 18 | [Intégrer le rack, la FM, les Strings et les outils de samples de la Ritual Machine](18-integration-ritual-machine.md) | Son / UX | **Haute** (après 02) | L-XL | en cours (mode RACK fait) |
| 19 | [Ce que les Electribe de Korg peuvent apporter](19-idees-electribe.md) | UX / séquenceurs | à trier | S-L | en cours (mode TRIBE, 2026-11-21 ; effets de séquence et annulation, 2026-11-24) |
| 20 | [Ce que les firmwares custom du Digitone II peuvent apporter](20-idees-digitone.md) | séquenceurs / FX / modulation | à trier | S-L | en cours (LFO Déjà vu, mode TRIG, 2026-11-21 ; p-locks dans TRIBE, 2026-11-24) |
| 21 | [Lecture SD rapide sur HWV2 : revoir les mécanismes nés de la carte lente](21-lecture-sd-rapide-hwv2.md) | Audio / SD | Moyenne | M-L | en cours (lectures x3 ; carte de l'owner défaillante) |

Effort : S ≈ une session, M ≈ quelques sessions, L ≈ une à deux semaines, XL ≈ plusieurs semaines.

## Projets open source comparables

Voir [00-projets-similaires.md](00-projets-similaires.md) : ce que chacun fait mieux que nous et
l'idée concrète à en tirer (renvoyée vers les propositions ci-dessus).

## Ordre suggéré

1. **01** (récupérer le plan) avant toute autre session sur la migration.
2. **04** (filet de sécurité) et **06** (RAM), parce que la migration 02 va encore toucher les deux.
3. **02** par lots de modes, avec **11** au passage.
4. **03** (sauvegarde) : c'est le plus gros manque fonctionnel côté utilisateur.
5. Le reste selon les envies.
