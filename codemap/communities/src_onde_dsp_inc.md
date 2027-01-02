# src/onde_dsp.inc

src/onde_dsp.inc, lines 39-257, 17 functions.

Calls into: [src/serum_dsp.inc](./src_serum_dsp_inc.md) (34), [src/onde_params.h](./src_onde_params_h.md) (5), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1)

Called from: [src/modes/onde.inc](./src_modes_onde_inc.md) (15), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (7), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 39 | `odStart(uint8_t note, float vel)` |  | load |
| 57 | `odBlep(float t, float dt, float idt)` | the polynomial step's residue, t the phase, dt a sample's |  |
| 63 | `odOsc(float p, int kind, float s, float pw, float dt, float idt)` | The phase p (0..1, a float: no conversion a sample) to the wave. | odBlep |
| 76 | `odKind(float s2)` |  | load, odEnumOf, odFoldGain, odOsc, seBip, seClamp, seCurve, seExp2 +4 |
| 162 | `ondeRender(q15 *outL, q15 *outR, int n)` |  | load, odEnumOf, odStart, seClamp, seExp2, seRand, seTime, seWave |
| 234 | `odPost(uint8_t type, uint8_t note, uint8_t vel)` |  |  |
| 240 | `audioOndeNote(uint8_t note, uint8_t vel, bool on)` |  | odPost |
| 241 | `audioOndeAllOff()` |  | odPost |
| 242 | `audioOndeSetPatch(const float *p)` |  | audioModeMem |
| 249 | `audioOndeSetParam(int i, float v)` |  |  |
| 250 | `audioOndeJoy(float bend, float wheel)` |  |  |
| 251 | `audioOndeSounding()` |  | load |
| 252 | `audioOndeSetCap(int n)` |  |  |
| 253 | `audioOndeCap()` |  | load |
| 254 | `audioOndeMaxVoices()` |  |  |
| 255 | `audioOndeScope()` |  |  |
| 256 | `audioOndeLive(float out[4])` |  | load |
