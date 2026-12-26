#include "complete.h"
#include <libdragon.h>
#include "game.h"
#include "systems/input.h"
void complete_init(void) {}
uint8_t complete_update(void) { return input_action_pressed(ACTION_CONFIRM) ? STATE_TITLE : STATE_NONE; }
uint8_t complete_exit(void) { return STATE_NONE; }
void complete_render(void) { rdpq_set_mode_standard(); rdpq_text_printf(NULL,FONT_BUILTIN_DEBUG_MONO,10,12,"PRISM SHRINE"); rdpq_text_printf(NULL,FONT_BUILTIN_DEBUG_MONO,76,190,"THE SHRINE REMEMBERS"); rdpq_text_printf(NULL,FONT_BUILTIN_DEBUG_MONO,88,218,"PRESS A TO RETURN"); }
