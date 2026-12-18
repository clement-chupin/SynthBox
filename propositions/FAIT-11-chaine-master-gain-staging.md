# 11 — Chaîne master : gain staging, limiteur, mixage des deux moteurs

**Statut** : faite (close le 2026-12-17) · **Priorité** : moyenne · **Effort** : S

## Clôture (2026-12-17)

Faite par d'autres chantiers :
- **Un seul point de mixage** : AMY retiré (proposition 02), tout passe par `audioEngineRenderBlock()` (CLAUDE.md, « One synth
  engine, one render point »), en float jusqu'au limiteur.
- **Limiteur master** toujours actif, doux, à la fin de la chaîne (`audio_engine.cpp`, « Master limiter ») ; il tient tout pic
  au-dessus de 0,98 ; sur HWV2 un gain numérique de +10 dB avant lui (`HWV2_DIGITAL_DB`).
- **Gain staging par source** : MODE_MASTER, un gain par bus (-36..+12 dB) et son crête-mètre (`audioBusPeak()`) ; les
  niveaux de FM1 (`tools/fm1_levels.py`), RACK, SIREN, DX7 alignés.
- **VU-mètre** : les 6 LED de HWV2 ; les tests (`tests/sim`, `tests/sim_hwv2`) vérifient `clip == 0` et les niveaux.

## Constat

- Les sorties des deux moteurs sont **additionnées avec saturation** (écrêtage dur en int16) dans
  `data_callback()` et `amy_render_audio()`. Quand les deux jouent ensemble (drums sur le moteur,
  synthé sur AMY), la somme peut écrêter alors que chaque moteur seul est propre.
- L'historique du HANDOFF montre une suite de corrections de volume au cas par cas : `shapeGain[]`
  (35 valeurs mesurées), INDUSTRIAL 0.82 → 0.34, gain des presets ambiants, `1/sqrt(n)` pour les
  accords NOOB, kits OMNI. Chaque nouveau son demande une nouvelle calibration.
- Il n'y a pas de limiteur sur le master : un pic dépassant la pleine échelle produit un écrêtage
  numérique dur, audible et laid au casque.

## Proposition

1. **Headroom fixe** : chaque moteur rend avec environ −6 dBFS de marge (gain de sortie constant),
   puis on additionne en float ou int32 (sans saturation à cette étape).
2. **Limiteur master** unique, juste avant la conversion int16 : look-ahead court (1-2 ms) ou
   soft-clip `tanh`-like continu. Le moteur a des saturations/compresseurs dans `fx_modules` ;
   sinon, reprendre l'algorithme du limiteur de DaisySP. Seuil réglable dans les réglages globaux.
3. Faire en sorte qu'il n'existe **qu'un seul** endroit de code pour ce mixage + limiteur (une
   fonction appelée par les deux backends), pour ne pas ré-ouvrir le piège des deux points de
   mixage (CLAUDE.md). Avec la proposition **02**, ce point devient naturellement unique.
4. **Mesure de loudness** intégrée au banc de test (**04**) : RMS court-terme en dBFS pour chaque
   shape et preset, avec une tolérance, à la place des calibrations manuelles successives.
5. VU-mètre du master (pic + RMS) sur la barre LED ou dans SYSINFO, avec un indicateur de clip.

## Critère de « fait »

- Script de test : jouer simultanément drums + accord à 4 notes + 303 au maximum donne
  `clip == 0` et un pic ≤ −0,3 dBFS.

## Risques

- Coût CPU du limiteur (faible, un seul par bloc stéréo).
- Le niveau global baisse : compenser par un gain de make-up réglé à l'oreille.
