#include <framework/runtime.h>
#include "game.h"
#include "state/state.h"
#include "states/state_registry.h"
#include "systems/render.h"
#include "systems/input.h"
#include "systems/camera.h"
#include "ecs/ecs.h"

static state current_state;

static void hello_init(void) {
    state_registry_load(&current_state, INITIAL_STATE);
}

static bool hello_update(void) {
    joypad_poll();
    input_update();
    ecs_tick_logic(input_action_held);
    camera_system_update();

    uint32_t next_state = state_update(&current_state);
    if (next_state != STATE_NONE &&
        state_registry_load(&current_state, (uint8_t)next_state) != STATE_NONE) {
        return true;
    }

    return false;
}

static void hello_render(surface_t *display) {
    rdpq_attach_clear(display, display_get_zbuf());
    render_tick(display, &current_state);
    rdpq_detach_show();
}

int main(void) {
    fw_runtime_run(hello_init, hello_update, hello_render);
    return 0;
}
