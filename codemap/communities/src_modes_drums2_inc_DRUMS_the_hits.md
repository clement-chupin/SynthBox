# src/modes/drums2.inc § DRUMS: the hits

src/modes/drums2.inc, lines 466-556, 9 functions.

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (7), [src/modes/drums2.inc](./src_modes_drums2_inc.md) (2), [src/metal_sophie.inc](./src_metal_sophie_inc.md) (2), [src/machine_dsp.inc](./src_machine_dsp_inc.md) (2), [src/acoustic_dsp.inc](./src_acoustic_dsp_inc.md) (2), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (2), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (1), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (1)

Called from: [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (11), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (5), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (3), [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (1), [src/modes/param_eq.inc](./src_modes_param_eq_inc.md) (1), [src/modes/rack_modes.inc](./src_modes_rack_modes_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 466 | `dxHasLock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 470 | `dxLkVal(int k, const int8_t* l)` | (the drum's: +0, x1, 85 %) |  |
| 474 | `dxStreamOn(uint8_t q)` | At most 3 sample drums streamed from the card at once (ALEA's: ~70 card reads a second, ~3 streams): a new streamed hit past it stops the oldest. | audioKeySounding, audioKeyStreamed, millis |
| 479 | `dxStreamRoom(uint8_t pad)` |  | audioKeyStreamed, audioStopKey, dxStreamOn |
| 493 | `dxSmpLenMs(int dec)` | (0: the whole sound) |  |
| 495 | `dxHit(uint8_t pad, float vel, float semi = 0.0f, float decMul =...)` | One hit: vel 0..1 (85 % = a step's own level unset), semi / decMul from the step (and the alterations, the joystick's burst). | audioAcouHit, audioKeyLoaded, audioMachineHit, audioMetalHit, audioPlayKeyEx, dxSmpLenMs, dxSrcOf, dxStreamRoom +3 |
| 525 | `dxChoke(uint8_t pad, uint8_t fadeMs)` | The drum's sound cut over fadeMs, whatever its engine (MPC's charley: the hat closed at the key's release, 2026-12-18) | audioAcouChoke, audioDrum2Choke, audioMachineChoke, audioMetalChoke, audioStopKey, dxSrcOf |
| 537 | `dxHitAlt(uint8_t pad, uint8_t alt, float vel, float semi, float de...)` | With its alteration: 50% one time in two, RND a pitch +-12 at random, DBL a 2nd hit half a step later. | bpmF, dxHit, millis, random |
| 550 | `dxHitStep(uint8_t pat, uint8_t pad, uint8_t step)` |  | dxAlt, dxHitAlt, dxLkVal, frzMuted, psGated |
