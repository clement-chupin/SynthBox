# src/grv_drive.h

src/grv_drive.h, lines 141-145, 2 functions.

> DRIVE as a module (2026-12-23, the owner: "je ne retrouve pas [...] le drive dans les rack, harmonise tous les modules, tous les modules de rack doivent pouvoir se retrouver en FX et inversement"). GrvEP's own module, registered into the RACK engine and the master FX's registry by audio_engine.cpp (rack_graph.cpp names its id): the master DRIVE's DSP (audio_engine.cpp's driveShape() and its ST_DRIVE stage, 2026-12-22) per instance. Four voicings (OVRD a screamer: the lows kept clean, the mids into an asymmetric soft clip; DIST highs pushed into a hard clip; FUZZ biased, squared off, gated; FOLD a sine wavefolder), the input normalised by its slow peak, a tone low-pass, then the output matched to the input's loudness (both weighted +6 dB above ~1.5 kHz, 250 ms) times Lvl: the knob is the character, Lvl the level. Stereo, global (a rack's shared part).

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 141 | `grvDrvTypeOf()` |  |  |
| 142 | `registerGrvDrive(Registry &r)` |  |  |
