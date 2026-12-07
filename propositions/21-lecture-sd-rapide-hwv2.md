# 21 — Lecture SD rapide sur HWV2 : revoir les mécanismes nés de la carte lente

**Statut : en cours** (2026-12-04 : mesures, lecture par tampon interne faite ; la carte de l'owner est défaillante) (demandée par l'owner le 2026-12-04 : « lors de la conception sur la version précédente, la lecture sd et la ram
était limitée [...] là, normalement, on peut lire la carte sd beaucoup plus rapidement, afin de rendre quasiment [instantané] le
chargement des samples, les lire alors qu'ils ne sont pas entièrement chargés par exemple, ou plusieurs à la fois »).

## Constat

La première carte lisait la SD en **SPI interrogé** (« polled ») : 4 Ko coûtaient ~7,6 ms (`sdbench`), soit ~70 lectures par seconde,
environ 3 sons en streaming à la fois. Pour tenir, on a empilé :

| Mécanisme | Où | Raison d'origine |
|---|---|---|
| Conversion unique WAV/MP3 → `.smp` en cache (`/grvsmp/cache`) | `src/smp_import.*` | format lisible par blocs, MP3 décodé une fois |
| Têtes de 90 ms en mémoire (`kKeyHeadMs`), réserve `kHeadReserve` 48 Ko, `kAleaHeadSpare` | `audio_engine.cpp`, `sample_bank.cpp` | une attaque sans attendre la carte |
| Sample entier seulement sous 64 Ko (`kAleaWholeMax`) | `sample_bank.cpp` | tas des pads de 768 Ko |
| Fenêtre de lecture de 200 ms (`ENGINE_READ_HORIZON_MS`), anneaux gardés entre notes (`ENGINE_RING_KEEP`) | `sample_bank.cpp`, `stream.h` | économiser les lectures |
| 8 fichiers ouverts (`kOpenMax`), tampon stdio de 512 o | `audio_engine.cpp` | coût d'ouverture, RAM interne |
| Lecteur sur sa propre tâche (`sdRead`) | `SdFileStorage::startReader()` | lectures qui bloquaient l'UI |
| ALEA : au plus 3 sons en streaming (`AL_MAX_STREAMS`) | `main.cpp` | débit de la carte |
| Marques runtime (`smpSetMarks()`) | `sample_bank.cpp` | départ loin dans un fichier sans attente |

HWV2 a un lecteur **SDMMC 4 bits avec DMA** (`grvSdBegin()`, `GRVEP_HWV2_SD_KHZ`, 20 MHz aujourd'hui). Mesuré sur HWV2 : la conversion
d'un MP3 tourne à ~1x le temps réel (un 4:47 en ~5 min), plus lente que sur HWV1 (2,4x) : le décodage Helix ou l'écriture en est
probablement la cause, pas la lecture.

## Mesures (2026-12-04, carte de l'owner, 20 MHz, 4 bits ; verbes du pont `sdbench2`, `sdwbench`, `sdfat`, `sdfatscan`, `sdstable`)

| Lecture | vers RAM interne (DMA) | vers PSRAM |
|---|---|---|
| 4 Ko d'un coup | 1,2-1,5 ms | 4,4 ms |
| 16 Ko d'un coup | 0,65-0,8 ms par 4 Ko | 4,4 ms par 4 Ko |

Le pilote SDMMC ne fait pas de DMA vers la PSRAM : il lit alors secteur par secteur (une commande, ~0,55 ms, chacun). Les blocs des
flux sont en PSRAM. **Fait** : `SdFileStorage::fdOf()` lit par `read()` POSIX dans un tampon interne de 4 Ko puis copie (HWV2 seulement,
`g_sdFdReads`, `sdfd 0|1` pour comparer). En situation (DJ, une platine) : 8,7 ms -> 3,0 ms par lecture, pire cas 35 -> 21 ms.
La conversion imprime ses temps toutes les 10 s (`smp: converting ...: read / decode / write`).

**La carte de l'owner rend des données fausses** : les mêmes secteurs relus 100 fois (`sdstable`) diffèrent d'une lecture à l'autre
(des bits basculés, sans erreur de CRC), à 5, 10, 20 MHz, en 1 ou 4 bits, dans une zone de la FAT (début de la FAT stable) : la carte,
pas la liaison. FatFs relit la FAT faussée, la réécrit : 116-211 entrées invalides (`sdfatscan`), écriture `FR_INT_ERR` au 1er cluster
alloué (EIO côté VFS). Le registre d'état (CMD13) est sain et une écriture brute réussit. À changer avant toute mesure d'écriture.

## Proposition

1. **Mesurer d'abord** : `sdbench` sur HWV2 (4 Ko, 16 Ko, 64 Ko, aléatoire), à 20 puis 40 MHz ; le débit d'écriture ; le coût réel
   d'une conversion (décodage vs écriture).
2. **Lire sans attendre la conversion** : un WAV 16 bits 44,1/48 kHz est déjà presque un `.smp` : le lire directement (en-tête
   sauté), la conversion devenant facultative ; un MP3 jouable pendant sa conversion (comme MICRO, `SmpLiveWriter` : le `.smp` valide
   jusqu'où il est écrit).
3. **Plus de sons à la fois** : relever `AL_MAX_STREAMS`, les voix du moteur Pads (8 aujourd'hui), lectures plus grosses (16-64 Ko)
   si le DMA les rend moins chères par octet.
4. **Revoir chaque réserve** du tableau ci-dessus une fois les chiffres connus (têtes plus courtes ? fenêtre plus courte ?), en
   gardant HWV1 tel quel (`#ifdef GRVEP_HWV2`).

## Risques

- La PSRAM reste de 2 Mo : plus de flux = plus d'anneaux.
- Le moteur vendorisé (`engine/sampler/`) : changements minimaux et marqués « GrvEP-fusion ».
- La carte de l'owner a montré des erreurs d'écriture (FAT abîmée, 2026-12-03/04) : ne pas confondre avec un défaut de débit.

## Fait quand

Un dossier sur les 16 touches de SAMPL est jouable dès l'automap, un MP3 neuf se lit en quelques secondes, ALEA / SAMPS tiennent
8 sons en streaming sans `[SMP] underruns`, chiffres de la carte notés ici.
