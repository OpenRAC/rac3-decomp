#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `moby_dissolve_init` in src/levels/shared/moby/moby_dissolve_update.c: 120 and
 * 60 (frames at 60 Hz) where PAL passes 100 and 50.
 */
/* localdecomp:start func_L24_003A8290 */
extern s32 dissolve_emitter_registered_us;
extern f32 dissolve_streak_min_spacing_us;
__asm__(".extern D_L24_001DE47C, 4");
__asm__(".extern D_L24_001DE488, 4");
extern u8 dissolve_particle_emitter_us[] __attribute__((section(".sdata")));
extern u8 dissolve_streak_draw_settings_us[] __attribute__((section(".sdata")));
extern s32 dissolve_streak_draw_mode_us;
extern f32 rand_range_us(f32, f32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void quad_settings_init(u8 *);
extern void dissolve_particle_update();

typedef struct {
    u8 pad0[4];
    s32 z[4];
    u8 pad14[0x50 - 0x14];
    f32 a[12];
} DissolveStreakInitVars;

/*
 * Initializes the dissolve effect: registers its particle emitter the first time, picks 12 random
 * positions from 0 to 1 for the streaks, each kept at least `dissolve_streak_min_spacing` from the
 * one before, prepares the quad settings and clears the ghost slots.
 */
void moby_dissolve_init_us(struct Moby *a0) {
    DissolveStreakInitVars *v = a0->pvar;
    s32 i;

    if (dissolve_emitter_registered_us == 0) {
        dissolve_emitter_registered_us = 1;
        particle_emitter_init(dissolve_particle_emitter_us, 120, 60, 2.2f, 4, dissolve_particle_update);
    }
    v->a[0] = rand_range_us(0.0f, 1.0f);
    for (i = 1; i < 12; i++) {
        v->a[i] = (1.0f - (dissolve_streak_min_spacing_us < v->a[i - 1] ? dissolve_streak_min_spacing_us : v->a[i - 1])) - (dissolve_streak_min_spacing_us < 1.0f - v->a[i - 1] ? dissolve_streak_min_spacing_us : 1.0f - v->a[i - 1]);
        v->a[i] = rand_range_us(0.0f, v->a[i]);
        if (v->a[i - 1] - (dissolve_streak_min_spacing_us < v->a[i - 1] ? dissolve_streak_min_spacing_us : v->a[i - 1]) < v->a[i]) {
            v->a[i] += (dissolve_streak_min_spacing_us < v->a[i - 1] ? dissolve_streak_min_spacing_us : v->a[i - 1]) + (dissolve_streak_min_spacing_us < 1.0f - v->a[i - 1] ? dissolve_streak_min_spacing_us : 1.0f - v->a[i - 1]);
        }
    }
    quad_settings_init(dissolve_streak_draw_settings_us);
    dissolve_streak_draw_mode_us = 0x65;
    for (i = 3; i >= 0; i--) {
        v->z[i] = 0;
    }
}
/* localdecomp:end func_L24_003A8290 */
