# src/grv_pitch_shift.h

src/grv_pitch_shift.h, lines 81-85, 2 functions.

> A pitch shifter that keeps the duration (2026-12-05, the owner, MODE_MICRO: "une option de pitch shiffter, qui modifie le pitch sans modifié la durée du sample"). GrvEP's own module, registered into the Pads engine by audio_engine.cpp (no change to the vendored engine): the Pads' bus C (outputs 6 / 7) goes through it into the master, where MICRO's keys sound (audioKeysSetBus()). Two read heads slide along a short delay line at the pitch's rate, half a window apart, each faded in and out by a Hann window (the two gains always sum to 1): the classic "rotating tape heads". At 0 semitones the input passes straight (no delay, no comb); a change to / from 0 crossfades over ~10 ms. Window 1536 samples (35 ms): fine for voices and instruments, some roughness on sharp attacks (each head restarts every window). Parameter 0: the shift in pitch units (256 = a semitone, +-24 semitones).

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 81 | `grvTypeOf()` |  |  |
| 82 | `registerGrvModules(Registry &r)` |  |  |
