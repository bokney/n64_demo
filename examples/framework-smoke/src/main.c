#include <assert.h>
#include <stdio.h>

#include "ecs/ecs.h"
#include "state/state.h"

static bool hold_right(InputAction action) {
    return action == ACTION_RIGHT;
}

static uint8_t update_once(void) {
    return 0;
}

int main(void) {
    entity_t entity = ecs_create_entity();

    assert(entity < MAX_ENTITIES);
    ecs_add_position(entity, (Position){0.0f, 0.0f, 0.0f});
    ecs_add_input_mover(entity, (InputMover){.speed = 1});

    ecs_tick_logic(hold_right);
    assert(ecs_get_position(entity)->x == 1.0f);

    state demo_state;
    assign_state(&demo_state, NULL, update_once, NULL);
    assert(state_update(&demo_state) == 0);
    assert(demo_state.step == 1);

    ecs_destroy_entity(&entity);
    assert(entity == MAX_ENTITIES);

    puts("framework-smoke: PASS");
    return 0;
}
