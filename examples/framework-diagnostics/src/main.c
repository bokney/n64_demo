#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>

#include <libdragon.h>

#include "runtime.h"
#include "ecs/ecs.h"
#include "state/state.h"

static entity_t entity;
static state demo_state;
static uint32_t logic_ticks;
static uint32_t frames;
static bool ecs_pass;
static bool state_pass;

static bool hold_right(InputAction action) {
    return action == ACTION_RIGHT;
}

static uint8_t update_once(void) {
    return 0;
}

static void diagnostic_init(void) {
    rdpq_text_register_font(
        FONT_BUILTIN_DEBUG_MONO,
        rdpq_font_load_builtin(FONT_BUILTIN_DEBUG_MONO));

    entity = ecs_create_entity();
    ecs_add_position(entity, (Position){0.0f, 0.0f, 0.0f});
    ecs_add_input_mover(entity, (InputMover){.speed = 1});
    ecs_tick_logic(hold_right);
    ecs_pass = ecs_get_position(entity)->x == 1.0f;

    assign_state(&demo_state, NULL, update_once, NULL);
    state_pass = state_update(&demo_state) == 0 && demo_state.step == 1;
}

static bool diagnostic_update(void) {
    logic_ticks++;
    return false;
}

static void diagnostic_render(surface_t *display) {
    rdpq_attach_clear(display, display_get_zbuf());
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 12,
        "N64 FRAMEWORK DIAGNOSTIC");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 32,
        "VERSION: 1");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 48,
        "RUNTIME: PASS");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 64,
        "ECS: %s", ecs_pass ? "PASS" : "FAIL");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 80,
        "STATE: %s", state_pass ? "PASS" : "FAIL");
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 96,
        "LOGIC_TICKS: %06" PRIu32, logic_ticks);
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 112,
        "FRAMES: %06" PRIu32, frames);
    rdpq_text_printf(NULL, FONT_BUILTIN_DEBUG_MONO, 8, 144,
        "RESULT: %s", ecs_pass && state_pass ? "PASS" : "FAIL");
    rdpq_detach_show();
    frames++;
}

int main(void) {
    runtime_run(diagnostic_init, diagnostic_update, diagnostic_render);
    return 0;
}
