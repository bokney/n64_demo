#include <runtime.h>

#include <t3d/t3d.h>

#define LOGIC_RATE_HZ 60

static void fw_runtime_platform_init(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 3, GAMMA_NONE, FILTERS_DISABLED);
    rdpq_init();
    t3d_init((T3DInitParams){});
    dfs_init(DFS_DEFAULT_LOCATION);
    audio_init(32000, 4);
    mixer_init(32);
    joypad_init();
    timer_init();
}

void fw_runtime_run(
    void (*init)(void),
    bool (*update)(void),
    void (*render)(surface_t *display)) {
    if (update == NULL || render == NULL) {
        return;
    }

    fw_runtime_platform_init();

    if (init != NULL) {
        init();
    }

    const uint64_t ticks_per_update = TICKS_PER_SECOND / LOGIC_RATE_HZ;
    uint64_t current_time = timer_ticks();
    uint64_t accumulator = 0;

    for (;;) {
        const uint64_t new_time = timer_ticks();
        accumulator += new_time - current_time;
        current_time = new_time;

        if (audio_can_write()) {
            short *audio_buf = audio_write_begin();
            mixer_poll(audio_buf, audio_get_buffer_length());
            audio_write_end();
        }

        while (accumulator >= ticks_per_update) {
            if (update()) {
                accumulator = 0;
                break;
            }
            accumulator -= ticks_per_update;
        }

        surface_t *display;
        while ((display = display_try_get()) == NULL) {
        }
        render(display);
    }
}
