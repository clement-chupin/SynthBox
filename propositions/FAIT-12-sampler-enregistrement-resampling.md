# 12 — Sampler : enregistrement, resampling, préconversion de la bibliothèque

**Statut** : faite (close le 2026-12-17) · **Priorité** : basse · **Effort** : M

## Clôture (2026-12-17)

L'essentiel est fait, autrement que prévu (HWV2 a une entrée audio, le codec ES8388) :
- **Entrée micro / ligne** : MODE_MICRO devenu SAMPL (prises sur les 16 touches, jouables dès l'arrêt, `SmpLiveWriter`),
  « ENREGISTRER L'ENTREE » dans chaque navigateur (`inrec.inc`), SLICER, GRANU, LOOP, BEAT, DUO.
- **Resampling** : LOOP enregistre la sortie (`audioRecSource(1)`) en boucle jouable ; le panneau REC (B1 + B3) enregistre
  l'audio du master dans le projet ; DJ enregistre son mix (F4).
- Non fait, abandonné : l'outil PC de préconversion `tools/to_smp.py` et la conversion en tâche de fond (HWV2 lit la carte
  ~3x plus vite, proposition 21 ; un WAV se joue pendant sa conversion), l'USB audio dans le sens hôte -> carte (la carte son USB
  casse le MIDI USB, CLAUDE.md).

## Constat

- Le streaming SD (`SampleBank`, `.smp`, `smpLoaderTask`) fonctionne. Mais la **première lecture**
  d'un MP3 coûte environ 2,4× sa durée en conversion sur la carte (une piste de 2:22 prend ~60 s),
  avec des erreurs d'écriture SD aléatoires à rattraper.
- Le moteur contient `engine/sampler/capture.*` (capture audio), **non utilisé** par la façade. Il
  n'y a donc pas d'enregistrement ni de resampling, alors que c'est un usage central des grooveboxes
  (EP-133, OP-1, Deluge, Zeptocore).
- L'ESP32-S3 n'a pas d'entrée audio câblée à ce jour (à vérifier dans `structure/HARDWARE.md`). Le
  resampling interne (enregistrer le master) ne demande en revanche aucun matériel.

## Proposition

1. **Outil PC de préconversion** `tools/to_smp.py` (miroir de `to_bvid.py`, qui existe déjà pour la
   vidéo) : convertit un dossier de WAV/MP3 en `.smp` dans `/grvsmp/cache/<hash>.smp`, avec **le même
   hash** que celui calculé sur la carte. On copie la carte et tout est instantané. Le format
   `.smp` est déjà documenté dans `engine/sampler/smp_format.h`.
2. **Conversion en tâche de fond** optionnelle sur la carte : au boot, si rien ne joue, parcourir la
   bibliothèque et convertir ce qui manque, à basse priorité, avec un indicateur dans SYSINFO.
3. **Resampling** : bouton « REC master » qui capture N mesures (synchronisées à l'horloge, **09**)
   via `capture.*` dans un nouveau `.smp`, chargeable aussitôt sur un pad (SS2/CRUNCH/STONE).
   C'est le geste « bounce » de l'EP-133/OP-1.
4. **Entrée micro/ligne** (si le matériel l'ajoute un jour : codec I2S full-duplex) : même chemin
   que 3.
5. **USB Audio** : le build déclare déjà un UAC en « mic-only » (la carte vers l'hôte). On pourrait
   ajouter le sens hôte vers la carte pour enregistrer depuis l'ordinateur. Vérifier d'abord le
   budget d'endpoints (commentaire de `platformio.ini`).

## Risques

- Écriture SD pendant la lecture streamée : la bande passante SD est partagée, il faut un buffer
  PSRAM et une seule tâche d'E/S (règle déjà établie : tout passe par `smpLoaderTask`).
- RAM : un buffer de capture de 2 mesures à 120 BPM fait 4 s, soit environ 350 Ko en mono 16 bits
  à 44,1 kHz. Il dépasse la PSRAM libre (~440 Ko) si le sampler tourne en même temps. Il faut donc
  streamer vers la SD par blocs.
