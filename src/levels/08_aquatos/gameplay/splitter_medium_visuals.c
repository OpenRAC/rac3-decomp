#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_0039EBC0 */
extern s32 timer_tick(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void draw_callback2_add(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void splitter_medium_glows_draw(void *);
extern u8 camera_position[];
__asm__(".extern D_L08_001E1D40, 16");

/* Per-frame visuals of the medium splitting enemy: ticks its timers, queues its draw callback
   and ground probe when visible and pulses its glow color. */
void splitter_medium_visuals(struct Moby *moby) {
    struct SplitterMediumVars *pvars = moby->pvar;
    f32 phase;

    timer_tick(&pvars->timer_190);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
        if (moby->in_view != 0) {
            draw_callback2_add(splitter_medium_glows_draw, moby);
        }
    }
    phase = angle_add(pvars->random_angle, 0.13962635f);
    pvars->random_angle = phase;
    moby->glow_color = colour_lerp(0x8000B0B0, 0x80004040, (fast_sin(phase) + 1.0f) * 0.5f);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
}
/* localdecomp:end func_L08_0039EBC0 */
