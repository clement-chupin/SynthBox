# ritual/core/ui_internal.h

ritual/core/ui_internal.h, lines 19-36, 2 functions (vendored: keep changes minimal and marked).

> GrvEP-fusion: NOT the friend's ui_internal.h (his whole UI). The few things his ui_graphs.c (copied unchanged) needs from it and from framework/ui/gui.h, so MODE_RACK can draw his module pictures with GrvEP's u8g2 display.

Calls into: [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (9), [ritual/core/ui_graphs_glue.c](./ritual_core_ui_graphs_glue_c.md) (1)

Called from: [engine/modules/fx2_modules.cpp](./engine_modules_fx2_modules_cpp.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [ritual/core/ui_graphs.c](./ritual_core_ui_graphs_c.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 19 | `clampi(int v, int lo, int hi)` |  |  |
| 21 | `gui_rect(int x, int y, int w, int h)` |  | draw_comb, draw_eg_graph, draw_engine_preview, draw_env, draw_filter, draw_fx_module, draw_mi_preview, draw_sat +2 |
