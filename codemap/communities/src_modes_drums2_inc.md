# src/modes/drums2.inc

src/modes/drums2.inc, lines 62-161, 1 functions.

> MODE_DRUMS2, named "DRUMS": every drum machine of GrvEP in one (2026-12-08: DRUMS and METAL merged, the owner: "un mode DRUMS2, qui viendra fusionner les 2 modes DRUMS et METAL"; 2026-12-09: "rationnaliser les modes de drums [...] renommer DRUMS2 en DRUMS, et supprimer définitivement les anciens METAL et DRUMS [...] ALEA, TRIG et MACHINE [...] intégrés leurs fonctionnalités / sons clés dans DRUMS"; their modes are gone, git 507a577 has them). 16 drums, each its MODELE from one list (K4 on the sound's first page): DRUMS's eight cooked sounds (KK1 SN1 CHH OHH ZAP SWP BLP RIS, playDrum()), METAL's seven models (SOPHIE's FM percussion, src/metal_sophie.inc, the METAL engine's pads 0..15), MACHINE's sixteen (drums synthesized from scratch, src/machine_dsp.inc, its pads 0..15) and SAMPLE: a short file of the card drawn at random (ALEA's walk,

Called from: [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (2), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (2), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 62 | `dxSrcOf(uint8_t m)` |  |  |
