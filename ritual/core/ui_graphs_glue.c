// GrvEP-fusion: gui_draw_text_centered() from the friend's framework/ui/gui.c (the one helper of his GUI toolkit
// that ui_graphs.c calls), for MODE_RACK.
#include "core/ui_internal.h"

void gui_draw_text_centered(u8g2_t *g, gui_rect_t r, const char *s) {
    const int w = u8g2_GetStrWidth(g, s), h = u8g2_GetAscent(g) - u8g2_GetDescent(g);
    u8g2_DrawStr(g, r.x + (r.w - w) / 2, r.y + (r.h + h) / 2 - 1, s);
}
