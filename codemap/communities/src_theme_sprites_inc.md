# src/theme_sprites.inc

src/theme_sprites.inc, lines 15-103, 10 functions.

> A theme's sprites (2026-12-05, the owner: "donne-moi la possibilité de faire moi-même mes sprites afin de créer mon propre mode graphique"; picked: one PNG per sprite). tools/theme_build.py turns docs/themes/NAME/sprites/*.png into the theme's sprites.bin, which grvThemeApply() reads here into PSRAM (48 KB at most). The menus draw a sprite by its name (its PNG's name, lower case) where they have one, else their own drawing: docs/themes/README.md lists the names each navigation looks for (mode_fm1, onglet_synth, heros, coffre...). sprites.bin: "GSP1", u16 count, u16 0, then count entries {char name[16]; u8 w, h; u16 0; u32 offset} and the pixels: 4 bits each (two a byte, the even one low), row by row, 0 = transparent, 1..15 = the theme's colour of that number (g_grvPal, GC_*).

Calls into: [engine/core/heap.cpp](./engine_core_heap_cpp.md) (2), [include/grv_color.h](./include_grv_color_h.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (1)

Called from: [src/menu_games.inc](./src_menu_games_inc.md) (27), [src/menu_game.inc](./src_menu_game_inc.md) (6), [src/menu_styles.inc](./src_menu_styles_inc.md) (4), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2), [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (2), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 15 | `thSpritesLoad(const char* dir)` |  | free, smpBigAlloc |
| 38 | `thSprFind(const char* name)` |  |  |
| 49 | `thSprCount()` |  |  |
| 51 | `thSpr(const char* name, int x, int y, bool flip = false)` | Drawn on the colour canvas, its top left at (x, y); | colBgPx, thSprFind |
| 67 | `thSprC(const char* name, int cx, int cy, bool flip = false)` | centred on (cx, cy) | thSpr, thSprFind |
| 71 | `thSprFeet(const char* name, int fx, int fy, bool flip = false)` | its bottom centre on (fx, fy): a character's feet | thSpr, thSprFind |
| 76 | `thModeIcon(MenuItem it, int cx, int cy)` | A mode's icon: "mode_<its label>" (mode_fm1, mode_drums...); | thSprC |
| 81 | `thTabIcon(int tab, int cx, int cy)` |  | menuTabName, thSprC |
| 90 | `thHero(const char* alt, int x, int y, bool left, bool step)` | The hero, its feet at (x, y), facing left or right, standing or a step: "heros" / "heros_pas" (looking right; | thSprFeet |
| 102 | `simtThemeSprites()` |  |  |
