# src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")

src/audio_engine.cpp, lines 3178-3324, 13 functions.

> The Felucca-Engines and the VA engine (felucca_host.c), voices of their own like the strum's, mixed in audioEngineRenderBlock() before the master FX. The host runs on the audio thread only: the UI's requests go through a small queue (single consumer; producers serialized by a mutex: loop() and audioHandlerTask both call here), applied at the start of a block. Rendered only while one of the two modes is open.

Calls into: [src/felucca_host.c](./src_felucca_host_c.md) (16)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (16), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (12), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (5), [src/project.inc](./src_project_inc.md) (4), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (3), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2), [src/audio_engine.cpp § THE RATE AT RUN TIME (ECO = 32 kHz, 2026-12-07)](./src_audio_engine_cpp_THE_RATE_AT_RUN_TIME_ECO_32_kHz_2026_12_07.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (1), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 3178 | `fePush(FeCmd c)` | One Felucca voice peaks near VOICE_FS (24000) at full amplitude, the VA's presets carry their own Level (often -10..-20 dB): each its make-up, then the VOL p... | load |
| 3193 | `feHostInit()` | The host of the rate (g_fe32: src/felucca_host_32k.c), made at its first use; | fe_init |
| 3198 | `feRateSwitch(bool to32)` | the audio stopped (audioSetSampleRate()) | feHostInit, fe_all_off, fe_knob_set, fe_load_inst_hold, fe_part |
| 3210 | `feService()` | audio thread | fe_all_off, fe_knob_set, fe_load_inst_hold, fe_note_off, fe_note_on, fe_part, load |
| 3233 | `audioFeOpen(bool open)` |  | fePush |
| 3237 | `fePart(int part)` |  |  |
| 3238 | `audioFeLoad(int inst, bool hold, int part)` |  | fePart, fePush, fe_inst_engine, fe_inst_gain, fe_inst_knob |
| 3245 | `audioFeNoteOn(uint8_t note, float vel, int part)` |  | fePart, fePush |
| 3249 | `audioFeNoteOff(uint8_t note, int part)` |  | fePart, fePush |
| 3250 | `audioFeAllOff(int part)` | part -1: both | fePart, fePush |
| 3257 | `audioFeKnob(int k, int value, int part)` | The knobs as the UI last set them: the loaded instrument's own values from audioFeLoad() on, then each audioFeKnob(). | fePart, fePush |
| 3262 | `audioFeKnobValue(int k, int part)` |  | fePart |
| 3265 | `audioFeJoy(float x, float y, int part)` | The joystick alone in FM1 (SAMPLER_PLAN.md step 1): X bends +-2 semitones, Y up opens the filter, down closes it (+-40 knob steps; | fePart |
