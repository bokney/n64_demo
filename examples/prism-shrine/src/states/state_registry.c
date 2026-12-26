#include "state_registry.h"
#include "title.h"
#include "shrine.h"
#include "complete.h"
uint8_t state_registry_load(state *target, uint8_t id) {
    switch (id) {
        case STATE_TITLE: assign_state(target, title_init, title_update, title_exit); break;
        case STATE_SHRINE: assign_state(target, shrine_init, shrine_update, shrine_exit); break;
        case STATE_COMPLETE: assign_state(target, complete_init, complete_update, complete_exit); break;
        default: return STATE_NONE;
    }
    return id;
}
