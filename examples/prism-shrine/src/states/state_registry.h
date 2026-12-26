#ifndef PRISM_SHRINE_STATE_REGISTRY_H
#define PRISM_SHRINE_STATE_REGISTRY_H
#include "state/state.h"
#include "game.h"
#define INITIAL_STATE STATE_TITLE
uint8_t state_registry_load(state *target, uint8_t state_id);
#endif
