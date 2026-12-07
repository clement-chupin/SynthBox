# src/main.cpp § INSTRUMENT BROWSER

src/main.cpp, lines 4084-4281, 13 functions.

Calls into: [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (2)

Called from: [src/menu_game.inc](./src_menu_game_inc.md) (22), [src/menu_games.inc](./src_menu_games_inc.md) (20), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (19), [src/skin_indus.inc](./src_skin_indus_inc.md) (15), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (14), [src/menu_styles.inc](./src_menu_styles_inc.md) (11), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (3), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (3), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/modes/param.inc](./src_modes_param_inc.md) (2), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4084 | `menuLayDefault()` |  | menuCols |
| 4096 | `menuTabCount()` | The grid's columns for the navigation of the theme (g_set.ui): a list 1, a row (carousel, platforms, space, board) every mode on one row, else the theme's CO... |  |
| 4097 | `menuTabName(int t)` |  |  |
| 4099 | `menuItemByLabel(const char* lb)` | A mode's label (menuLabels[]) as a theme writes it: the default layout's item first (two items share "303S"), any case | uiRowNav |
| 4108 | `menuCols()` | A theme.txt line (its key upper-cased, its value as written): ONGLET=NAME:LABEL,LABEL,... | uiRowNav |
| 4110 | `menuColW()` |  | menuCols |
| 4112 | `menuColW()` | (the first board's 3 columns: 42) | menuCols |
| 4114 | `menuLayParse(const char* key, const char* val)` |  | menuItemByLabel |
| 4146 | `menuCatSize(uint8_t cat)` |  |  |
| 4149 | `menuCatItem(uint8_t cat, uint8_t idx)` |  |  |
| 4154 | `menuItemListed(uint8_t item)` | Only items still listed in a fixed tab are valid recents — drops entries saved by an older firmware whose mode has since been merged/unlisted (NOOB2, OMNI2, ... |  |
| 4160 | `menuRecentLoad()` |  | begin, menuItemListed |
| 4172 | `menuRecentPush(MenuItem item)` |  | begin, menuItemListed |
