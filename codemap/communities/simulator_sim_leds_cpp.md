# simulator/sim_leds.cpp

simulator/sim_leds.cpp, lines 24-66, 4 functions.

> sim_leds.cpp — replaces Leds.cpp in simulator build LED colors are stored in g_simLeds[]; SDL reads them via g_ledsDirty flag.

Called from: [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (24), [src/beat_menu.inc](./src_beat_menu_inc.md) (1), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (1), [src/project.inc § MODE_LOAD: the presets' manager](./src_project_inc_MODE_LOAD_the_presets_manager.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (1), [src/modes/duo.inc](./src_modes_duo_inc.md) (1), [src/modes/fxlib.inc](./src_modes_fxlib_inc.md) (1), [src/modes/gene.inc](./src_modes_gene_inc.md) (1), [src/modes/grain.inc](./src_modes_grain_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 24 | `simLedsShow(const CRGB* leds, int count)` | Called by FastLED.show() |  |
| 30 | `setup_leds()` |  |  |
| 37 | `test_leds()` |  |  |
| 42 | `crdToIdx(int x, int y)` |  |  |
