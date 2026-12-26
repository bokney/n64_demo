#ifndef RUNTIME_H
#define RUNTIME_H

#include <stdbool.h>

#include <libdragon.h>

/* update returns true when the fixed-step accumulator should be reset. */
void runtime_run(
    void (*init)(void),
    bool (*update)(void),
    void (*render)(surface_t *display));

#endif
