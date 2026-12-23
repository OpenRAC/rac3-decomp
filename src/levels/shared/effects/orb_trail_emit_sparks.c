#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 (*get)(void *);
} OrbTrailOwnerVTable;

typedef struct {
    u8 pad0[0x14];
    OrbTrailOwnerVTable *vt;
    u8 pad18[0x250 - 0x18];
    vu0_v4 dir;
} OrbTrailOwner;


/* localdecomp:start func_L40_003D9D28 */
#include "vu0.h"

extern vu0_v4 camera_position;
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *d, void *s, f32 k);
extern f32 rand_angle_mp(void);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 rand_below_mp(s32);
extern void particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* Emits two colored sparks from a trail orb. The direction is the vector from the orb to
   `camera_position`, combined with a scaled copy of the owner's vector at +0x250 by a random
   amount. The owner's vtable slot 0x10 gives its moby. */
void orb_trail_emit_sparks(u8 *orb, OrbTrailOwner *owner) {
    vu0_v4 diff;
    vu0_v4 dir;
    vu0_v4 out;

    vec_sub_ab(&diff, &camera_position, orb + 0x10);
    vec_scale(&dir, &owner->dir, rand_range_mp(0.020000001f, 0.040000003f));
    vec_rotate_axis(&out, &dir, &diff, rand_angle_mp());
    particle_spawn_drift_mp((vu0_v4 *)(orb + 0x10), &out, 0x50804040, 0x3C, rand_below_mp(0xFF) & 0xFF, 1, 0x40, owner->vt->get(owner), 0.4f);
    particle_spawn_drift_mp((vu0_v4 *)(orb + 0x10), &out, 0x407F7F7F, 0x3C, rand_below_mp(0xFF) & 0xFF, 1, 0x40, owner->vt->get(owner), 0.2f);
}
/* localdecomp:end func_L40_003D9D28 */

/* localdecomp:start func_L40_003D9E78 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern const f32 orb_flare_spin_steps[] __attribute__((section(".sdata")));
extern const f32 orb_flare_sizes[] __attribute__((section(".sdata")));
extern const f32 orb_flare_heights[] __attribute__((section(".sdata")));
extern u8 particle_texture_table[];
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, f32, s32);

typedef struct {
    u8 pad0[0x44];
    s16 timer[4];
    u8 pad4C[4];
    f32 angle[4];
} OrbTrailFlares;
/* Updates the four flare sprites of a trail orb: ticks their timers (pvar +0x44), spins their
   angles (+0x50), fades their color and draws two billboards each. Returns 1 when at least one
   flare still has 0x29 or more ticks left. */
s32 orb_trail_flares_update(u8 *orb, OrbTrailOwner *owner) {
    vu0_v4 v;
    vu0_v4 step;
    OrbTrailFlares *flares = *(OrbTrailFlares **)(orb + 0x68);
    s32 k;
    s32 result = 0;
    f32 base_z;
    f32 progress;
    f32 size;
    s32 color;
    s32 alpha;
    u8 *sprite;

    vec_sub_ab(&v, &camera_position, orb + 0x10);
    vec_set_length(&v, &v, -0.3f);
    vec_set_length(&step, &v, 0.1f);
    vec_add_ba(&v, &v, orb + 0x10);
    base_z = v.z;
    for (k = 0; k < 4; k++) {
        u8 *tbl = particle_texture_table;

        if (timer_tick_short(&flares->timer[k]) != 0) {
            continue;
        }
        if (flares->timer[k] >= 0x29) {
            result = 1;
        }
        flares->angle[k] += orb_flare_spin_steps[k];
        if (flares->angle[k] >= 255.0f) {
            flares->angle[k] -= 255.0f;
        } else if (flares->angle[k] <= 0.0f) {
            flares->angle[k] += 255.0f;
        }
        color = colour_lerp(0x407F2020, 0x107F2020, fabs_asm(0.5f - (f32)(0xD4 - flares->timer[k]) / 212.0f));
        progress = 1.0f - (f32)flares->timer[k] / 75.0f;
        v.z = base_z + orb_flare_heights[k];
        size = orb_flare_sizes[k];
        alpha = color >> 24;
        alpha = (s32)((f32)alpha * (1.0f - progress));
        color = (alpha << 24) | (color & 0xFFFFFF);
        sprite = particle_spawn_still_mp(&v, color, (s32)flares->angle[k], 0x35, 0, 2, 1, size * progress, owner->vt->get(owner));
        if (sprite != 0) {
            sprite[2] = **(u8 **)(tbl + 0xF8);
        }
        sprite = particle_spawn_still_mp(&v, (alpha << 24) | 0xFFFFFF, (s32)flares->angle[k], 0x35, 0, 2, 1, size * (progress * 0.7f), owner->vt->get(owner));
        if (sprite != 0) {
            sprite[2] = **(u8 **)(tbl + 0xF8);
        }
        vec_add_ab(&v, &v, &step);
    }
    return result;
}
/* localdecomp:end func_L40_003D9E78 */
