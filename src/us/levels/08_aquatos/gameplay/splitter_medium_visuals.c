#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_0039D0C0 */
extern s32 timer_tick_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void draw_callback2_add(void *, void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void splitter_medium_glows_draw(void *);
extern u8 D_L08_001E1D40_0039D0C0[];
__asm__(".extern D_L08_001E1D40_0039D0C0, 16");

/* Per-frame visuals of the medium splitting enemy: ticks its timers, queues its draw callback and
   ground probe when visible and pulses its glow color. */
void splitter_medium_visuals_us(struct Moby *moby) {
    struct SplitterMediumVars *m = moby->pvar;
    f32 t;

    timer_tick_us(&m->timer_190);
    if (moby->in_view != 0) {
        if (vec_distance_squared(D_L08_001E1D40_0039D0C0, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 30;
        }
        if (moby->in_view != 0) {
            draw_callback2_add(splitter_medium_glows_draw, moby);
        }
    }
    t = angle_add_us(m->random_angle, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
    m->random_angle = t;
    moby->glow_color = colour_lerp_us(0x8000B0B0, 0x80004040, (fast_sin_us(t) + 1.0f) * 0.5f);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
}
/* localdecomp:end func_L08_0039D0C0 */
