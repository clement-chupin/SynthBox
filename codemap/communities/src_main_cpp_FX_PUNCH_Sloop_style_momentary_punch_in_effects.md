# src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)

src/main.cpp, lines 4884-5006, 3 functions.

> « si je maintiens appuyé FX, j'accède à un menu qui me permet d'appliquer des effets sur mon son tant que c'est maintenu, les mêmes que Sloop > FX Punch » — Sloop (a custom firmware for the M-VAVE FM-1, github.com/isod89/sloop-fm1, itself built on Felucca — the same lineage MODE_FELU is inspired by) holds a layer button, then holds one of 16 keys; the effect runs on the whole mix for exactly as long as that key is held and reverts cleanly on release. 8 of the 16 (the "looper" ones — loop 1/4-1/32, stutter, reverse, tape stop, half speed) use a live-mix CAPTURE ring buffer with variable-rate/position playback (audioPunch*(), audio_engine.cpp — see its own comment block). BITCRUSH/ALIAS

Calls into: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (2)

Called from: [src/main.cpp § MODULATION-SLOT ENGINE](./src_main_cpp_MODULATION_SLOT_ENGINE.md) (7), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (7), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/project.inc](./src_project_inc.md) (2), [src/modes/duo.inc](./src_modes_duo_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4884 | `punchKindIsLooper(PunchKind k)` | True for the 8 "looper" kinds (opt 0-7) — these bypass fxList[]/punchFxSlot() entirely and go straight to the audioPunch*() ring-buffer engine instead. |  |
| 4925 | `fxOrderAdd(uint8_t fx)` |  | audioSetFxOrder |
| 4930 | `fxOrderRemove(uint8_t fx)` |  | audioSetFxOrder |
