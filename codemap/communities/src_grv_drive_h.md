# src/grv_drive.h

src/grv_drive.h, lines 257-365, 4 functions.

> DRIVE as a module (2026-12-23, the owner: "je ne retrouve pas [...] le drive dans les rack, harmonise tous les modules, tous les modules de rack doivent pouvoir se retrouver en FX et inversement"). GrvEP's own module, registered into the RACK engine and the master FX's registry by audio_engine.cpp (rack_graph.cpp names its id). Stereo, global (a rack's shared part). Redone on 2026-12-24 (the owner: "je ne veux pas de paramètre de Lvl, je veux que le volume soit à peu près constant entre avec et sans l'effet, que ce soit le son original quand le Drv est à 0.0 [...] les différents types de saturation manquent de caractère et de profondeur, inspire-toi d'autres projets qui ont reproduit des saturations"). Each voicing follows the published analyses of a classic circuit (ElectroSmash's TS808, ProCo RAT, Big Muff Pi; the triode-stage and tape models of the amp / tape simulation literature;

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (1), [ritual/core/dx7.c](./ritual_core_dx7_c.md) (1)

Called from: [src/audio_engine.cpp](./src_audio_engine_cpp.md) (1), [src/audio_engine.cpp § RACK (MODE_RACK)](./src_audio_engine_cpp_RACK_MODE_RACK.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 257 | `Drive::shapeAll(float *uL, float *uR, int m)` |  |  |
| 272 | `Drive::run(const q15 *const in[2], q15 *const *out, int n, float *si...)` |  | abs, clampf, shapeAll |
| 361 | `grvDrvTypeOf()` |  |  |
| 362 | `registerGrvDrive(Registry &r)` |  |  |
