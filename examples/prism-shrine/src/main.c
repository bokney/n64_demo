#include <runtime.h>
#include "game.h"
#include "state/state.h"
#include "states/state_registry.h"
#include "states/title.h"
#include "states/shrine.h"
#include "states/complete.h"
#include "systems/camera.h"
#include "systems/input.h"
#include "systems/render.h"
#include "ecs/ecs.h"

static state current_state;
static uint8_t current_state_id;

static void load_state(uint8_t id) { current_state_id = state_registry_load(&current_state, id); }
static void init(void) { load_state(INITIAL_STATE); }
static bool update(void) {
    joypad_poll();
    input_update();
    ecs_tick_logic(input_action_held);
    camera_system_update();
    uint8_t next = state_update(&current_state);
    if (next) { load_state(next); if (current_state_id != STATE_NONE) return true; }
    return false;
}
static void render(surface_t *display) {
    rdpq_attach_clear(display, display_get_zbuf());
    if (current_state_id == STATE_SHRINE) { render_tick(display, &current_state); shrine_render(); }
    else if (current_state_id == STATE_TITLE) title_render();
    else if (current_state_id == STATE_COMPLETE) complete_render();
    rdpq_detach_show();
}

int main(void) { runtime_run(init, update, render); return 0; }
