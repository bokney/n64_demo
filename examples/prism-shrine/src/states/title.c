#include "title.h"
#include <libdragon.h>
#include "game.h"
#include "systems/input.h"
void title_init(void) {}
uint8_t title_update(void) { return input_action_pressed(ACTION_CONFIRM) ? STATE_SHRINE : STATE_NONE; }
uint8_t title_exit(void) { return STATE_NONE; }
void title_render(void) {
    rdpq_set_mode_fill(RGBA32(10, 12, 32, 255)); rdpq_fill_rectangle(0, 0, 320, 240);
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 88, 72, "PRISM SHRINE");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 74, 104, "A quiet place for colour");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 88, 168, "PRESS A TO ENTER");
}
