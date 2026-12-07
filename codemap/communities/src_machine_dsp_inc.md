# src/machine_dsp.inc

src/machine_dsp.inc, lines 40-254, 11 functions.

> MODE_MACHINE's sound (2026-12-01, the owner: "je veux ajouter de OVERTONE [...] un mode MACHINE"): drums synthesized from scratch, after the idea of Overtone's MACHINEDRUM machine (three families: TRX analog-modelled, EFM two-operator FM, P-I physical models) and none of its code (Overtone is AGPL, the Machinedrum's engines Elektron's). GrvEP's own designs, cheap enough for 6 voices next to the rest: per sample a few oscillators, one SVF or a bank of up to 6 two-pole resonators. Included by audio_engine.cpp ("MACHINE" section, after metal_sophie.inc: it uses its sine table metSinT()); the UI is src/modes/machine.inc. On the DRUMS bus. analog   0 KICK (a sine diving + a click)  1 SNARE (two tones + filtered noise)  2 CL.HAT / 3 OP.HAT (six squares, metallic, + noise, through a high-pass)  4 CLAP (noise bursts through a band-pass)  5 TOM (a sine diving)  6 COWBELL (two squares, band-pass)

Calls into: [src/metal_sophie.inc](./src_metal_sophie_inc.md) (2), [src/audio_engine.cpp § SIREN (MODE_SIREN)](./src_audio_engine_cpp_SIREN_MODE_SIREN.md) (2)

Called from: [src/modes/machine.inc](./src_modes_machine_inc.md) (3), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 40 | `macNoise(uint32_t &s)` |  |  |
| 41 | `macSqr(float ph)` |  |  |
| 42 | `macSin(float ph)` | a phase in cycles | metSinT |
| 43 | `macDecayMul(float sec)` | -60 dB after sec |  |
| 45 | `macTrigger(uint8_t pad, float vel, float tuneOfs, float decayMul)` |  | macDecayMul |
| 130 | `macSvf(MacVoice &v, float x, int out)` | 0 LP 1 BP 2 HP |  |
| 137 | `macRender(MacVoice &v)` |  | macNoise, macSin, macSqr, macSvf, metSinT, sirExp2 |
| 222 | `machineRender(q15 *L, q15 *R, int n)` |  | load, macRender, macTrigger |
| 245 | `audioMachineSetPad(uint8_t pad, const MachinePatch &p)` |  |  |
| 246 | `audioMachineHit(uint8_t pad, float velocity, float tuneOfs, float decayMul)` |  |  |
| 253 | `audioMachineSounding()` |  | load |
