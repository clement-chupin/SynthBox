# src/skin_indus.inc

src/skin_indus.inc, lines 11-174, 7 functions.

> The INDUSTRIEL skin (2026-12-01, the owner: "le mode jeu et le mode industriel soient des skins complètement différents l'un de l'autre. Actuellement, j'ai l'impression que le mode industriel est juste un changement de couleur"; "inspiré de behringer, korg, tb 303"): a hardware panel rather than a game. Its own menu (an amber LCD with the bank and the mode in big letters, the six tabs as function keys with their LEDs, the modes as key caps, on a brushed steel panel with screws: the background canvas, include/grv_color.h), its own chrome on the modes (the header as a label strip, the status strip with a 7-segment tempo, the popups as riveted cream plates) and its palette / background (main.cpp's "THEMES": kTheme_INDUSTRIEL_*). The modes' own drawing is unchanged. Picked by PARAM's INTERFACE (g_set.ui == UI_INDUS); MINIMALISTE is the plain interface of before, JEU the world map (src/men...

Calls into: [include/grv_color.h](./include_grv_color_h.md) (28), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (22), [src/main.cpp § INSTRUMENT BROWSER](./src_main_cpp_INSTRUMENT_BROWSER.md) (15), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (2), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1)

Called from: [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (4), [src/main.cpp § MENU](./src_main_cpp_MENU.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 11 | `indusSeg7(int x, int y, int value, int digits, int dw, int dh, bool...)` | ---- a 7-segment number (the LCDs): digits dw x dh pixels, a segment 2 px thick ---- |  |
| 30 | `indusScrew(int cx, int cy)` | a screw head on the canvas (HWV2) and a cross in 1 bit | colBgDisc, colBgPx |
| 35 | `indusPanel(int y0, int y1)` | the brushed steel panel (the canvas): DARK with lighter streaks, deterministic | colBgRect |
| 53 | `indusMenuDraw()` | Classic menu's state and navigation (menuCategory = the bank, menuOnTabBar, menuRow / menuCol in menuCols() columns): only the drawing differs. | bpmF, colBgBegin, colBgDisc, colBgRRect, colBgRect, colRect, indusPanel, indusScrew +6 |
| 138 | `indusPlate(int x, int y, int w, int h)` | A popup as a riveted plate: cream, black text (colours of the tiles it covers), its frame doubled, a rivet in each corner. | colRect |
| 146 | `indusColTheme()` | The modes' header (rows 0..7): a label strip, dark text on orange; | colFillUnset |
| 151 | `indusStrip()` | The status strip (rows 128..159): an LCD with the tempo in 7 segments and the transport, the mode's B1..B3 as labelled keys. | bpmF, colRect, hwv2ModeBtn, indusColTheme, indusSeg7 |
