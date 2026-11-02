# 02 — Terminer la migration vers le moteur à graphe, puis retirer AMY

**Statut** : faite (2026-11-01 ; la phase E, continue, se poursuit dans `structure/MIGRATION_PLAN.md`) · **Priorité** : haute · **Effort** : XL (par lots)

## Avancement

Le suivi détaillé se trouve dans `structure/MIGRATION_PLAN.md` (phases A à E, état par mode).
- [x] Phase A (2026-11-01) : derniers sons et régressions liés à AMY. Choke vérifié, strum
      d'OMNI réécrit, beat d'OMNI corrigé (régression), horloge audio, code mort supprimé.
- [x] Phase B : `audioSetFilter` (B1), SW2 et drive du shaper (B2), STONE (B3), GRANU et BREAK (B4) ; CRUNCH et TRACKER supprimés ; plus aucune fonction vide.
- [x] Phase C (2026-11-01) : sortie audio propre au projet (driver I2S de l'ami porté,
      miniaudio pour PC, Android et Web).
- [x] Phase D (2026-11-01) : **AMY retiré** ; RAM interne libre de ~10 Ko à ~78 Ko après
      démarrage, flash −520 Ko.
- [ ] Phase E : DSP maison optimisé ESP32-S3, avec les tests unitaires du moteur venus de la
      proposition 04.

---
*Fiche d'origine ci-dessous (écrite avant l'inventaire du 2026-11-01).*

## Constat

- Les deux moteurs tournent en même temps. `loop()` appelle `amy_update()` à chaque tick, AMY est
  initialisé en entier, et les sorties sont **additionnées avec saturation** à deux endroits
  distincts (`libminiaudio-audio.c` et `i2s.c`). Toute modification de la chaîne de sortie doit donc
  être faite deux fois, sinon on retombe sur le bug « pas de son sur carte, OK en simu ».
- Coût : la RAM interne et la PSRAM d'AMY (oscillateurs, `max_oscs` relevé à 266, buffers
  d'écho/reverb) et le CPU de `amy_render()` restent consommés, même quand plus aucun mode ne
  l'utilise vraiment. Sur un ESP32-S3 où il ne reste qu'environ 11,6 Ko de heap interne après le
  boot, c'est la plus grosse réserve récupérable.
- `main.cpp` contient encore **28 appels `amy_*` directs** (surtout les chokes de hi-hat) qui
  contournent la façade.
- Le moteur vendorisé propose déjà un séquenceur (`engine/core/sequencer.*`) et un
  `motion_seq`, alors que les séquenceurs de GrvEP restent dans `main.cpp`.

## Proposition

### Lot A : finir la façade (mode par mode)
- Prendre les stubs dans l'ordre donné par `tools/stub_report.py` (proposition **01**).
- Pour chaque mode migré : test headless RMS/pic avant/après (proposition **04**) pour garder les
  niveaux, plus une vérification audio dans le simulateur.

### Lot B : supprimer les appels AMY directs
- Remplacer les 28 `amy_*` de `main.cpp` par des fonctions façade (`audioDrumChoke(pad)`, etc.).
- Ensuite, `grep amy_ src/main.cpp` doit rester vide : c'est un critère objectif.

### Lot C : couper AMY derrière un drapeau
- Ajouter `-DGRVEP_WITH_AMY=0/1`. Avec 0, ne pas appeler `amy_start()` ni `amy_update()`, et faire
  remplir le buffer de sortie par `audioEngineRenderBlock()` seul.
- **Attention au piège documenté** : l'I2S est aujourd'hui piloté par `i2s.c` d'AMY. Il faut d'abord
  un driver I2S propre au projet (le moteur a `engine/hal/hal_audio_out.h`, à implémenter pour
  l'ESP32 comme dans `apps/ritual_machine` de l'ami), sinon couper AMY coupe la sortie audio.
- Le simulateur, Android et le Web ont la même dépendance via `libminiaudio-audio.c`. Il faut un
  callback miniaudio propre au projet.

### Lot D : retrait
- Supprimer `lib/AMY Synthesizer/` (environ 100 Mo de `lib/` au total, voir **17**), les
  `AMY_SRC` de CMake et `web_amy_stubs.c`.
- Mettre à jour CLAUDE.md : la section « Two synth engines » et les recurring bugs propres à AMY
  disparaissent.

## Gains attendus

- Un seul point de mixage, au lieu de deux à garder synchronisés.
- RAM et CPU récupérés (à **mesurer** : `pio run` RAM %, `ESP.getFreeHeap()` et temps de rendu par
  bloc avant/après).
- Toute une classe de bugs disparaît : reconfiguration d'event AMY qui coupe une voix, `S2F/F2S`,
  buffers planaires mal commentés, plages d'oscillateurs dédiées qui échappent aux FX.

## Risques

- Changement de timbre perçu sur les modes où le graphe imite AMY : prévoir une comparaison A/B
  avant de couper.
- Les modes qui reposent fortement sur des spécificités AMY (wavetables PCM embarquées, presets
  Juno/DX7 d'AMY) demandent un équivalent côté moteur. Pour le DX7, `T_DX7` existe (voir **08**).
