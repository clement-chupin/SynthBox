# src/main.cpp § PRESET PATTERNS

src/main.cpp, lines 16405-16552, 2 functions.

> The sequencers' four factory patterns, in GEST's slots 2-5 (the 5th reached from GEST only): slot 1 starts EMPTY in every sequencer (the owner, 2026-11-13: "je veux que le premier pattern de tous les modes soit vide, de façon à ce que quand j'arrive dans DRUMS et que j'y place des éléments, quand je joue, je n'entende pas les autres trucs") — they share the clock, so a filled pattern 1 played under whatever was placed. Pattern N of DRUMS, 303S and SYNS go together (all in A minor: "harmoniser ces patterns"). They are the slots' starting content, edited in place: an edit or a clear is kept when another pattern is picked (seqPatSelect()). 6-8 start empty. vel[pad][step]: 0=rest, 1-127=velocity. Row/mod/pit default to 0.

Calls into: [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (1)

Called from: [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 16405 | `initGestPresets()` | The sequencers' four factory patterns, in GEST's slots 2-5 (the 5th reached from GEST only): slot 1 starts EMPTY in every sequencer (the owner, 2026-11-13: "... |  |
| 16542 | `getArduinoLoopTaskStackSize(void)` | Arduino-ESP32's cores/esp32/main.cpp sizes loopTask's stack from this weak symbol (default 8192 if unset). | hcLoad |
