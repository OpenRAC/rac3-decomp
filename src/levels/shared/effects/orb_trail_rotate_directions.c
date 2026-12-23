#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
typedef int u128_t_003DA350 __attribute__((mode(TI)));
typedef union {
    u128_t_003DA350 q;
    f32 f[4];
} ViewTestPoint;

/* localdecomp:start func_L40_003DA2D0 */
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 glow_flare_directions[8];
extern u8 glow_flare_axes[8];

/* orb_trail_rotate_directions: Turns the four shared flare directions at `glow_flare_directions` by 4 degrees around their axes (`glow_flare_axes`) and sets their length to 0.25. */
void orb_trail_rotate_directions(void)
{
    u8 *directions = glow_flare_directions;
    u8 *axes = glow_flare_axes;
    s32 i;

    for (i = 3; i >= 0; i--) {
        vec_rotate_axis(directions, directions, axes, 0.0698131695f);
        axes += 0x10;
        vec_set_length(directions, directions, 0.25f);
        directions += 0x10;
    }
}
/* localdecomp:end func_L40_003DA2D0 */

/* localdecomp:start func_L40_003DA350 */
extern s32 sphere_in_view_mp(void *, s32, f32);

/* Tests whether a sphere is in view, given its center (w is set to 1) and radius. Returns 1 when
   visible, else 0. */
s32 sphere_visible_mp(ViewTestPoint *centre, f32 radius) {
    ViewTestPoint point;
    s32 result;

    point.q = centre->q;
    point.f[3] = 1.0f;
    result = sphere_in_view_mp(&point, 0, radius);
    if (~result < 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_003DA350 */

/* localdecomp:start func_L40_003DA390 */
#include "vu0.h"

extern u8 *orb_direction_owner;
__asm__(".extern D_L40_00249640, 4");
extern void vec_scale(void *, void *, f32);
extern s32 orb_trail_flares_update(void *, void *);
extern s32 rand_below_mp(s32);
extern void orb_trail_emit_sparks(void *, void *);
extern s32 timer_tick_short(void *);
extern void glow_destroy(u8 *);
extern void particle_free(u8 *);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern u8 *particle_spawn_follow_sparkle(void *, s32, s32, s32);
extern void orb_trail_rotate_directions(void);
extern s32 sphere_visible_mp(ViewTestPoint *a0, f32 radius);

/* Per-frame update of a trail orb: four particles (pvar +0x30) fly along cubic curves from their
   start points to a spot just behind the target player (pvar +0x4C). They are freed when their
   timers run out. The orb itself ends when its own timer (pvar +0x40) runs out. */
void orb_trail_update(u8 *orb) {
    vu0_v4 vB;
    vu0_v4 vA;
    vu0_v4 goal;
    vu0_v4 vC;
    vu0_v4 spark_pos;
    u8 *pvar;
    u8 *target;
    u8 *particle;
    u8 *particle_vars;
    u8 **slot;
    u8 *spark;
    s32 i;
    f32 ratio;
    f32 *src;

    pvar = *(u8 **)(orb + 0x68);
    target = *(u8 **)(pvar + 0x4C);
    if (target == 0) {
        return;
    }
    if (sphere_visible_mp((ViewTestPoint *)(target + 0xA0), 48.0f) == 0) {
        return;
    }
    if (orb_direction_owner == orb) {
        orb_trail_rotate_directions();
    }
    if (pvar[0x42] != 0) {
        vec_scale(orb + 0x10, target + 0x250, -0.75f);
        vec_add_ab(orb + 0x10, target + 0xA0, orb + 0x10);
        *(f32 *)(orb + 0xFC) = 0.5235988f;
        if (orb_trail_flares_update(orb, target) != 0 && rand_below_mp(5) == 0) {
            orb_trail_emit_sparks(orb, target);
        }
    }
    if (timer_tick_short(pvar + 0x40) != 0) {
        glow_destroy(orb);
        return;
    }
    vec_scale(&goal, target + 0x250, -0.75f);
    vec_add_ab(&goal, target + 0xA0, &goal);
    slot = (u8 **)(pvar + 0x30);
    for (i = 3; i >= 0; i--, slot++) {
        particle = *slot;
        if (particle == 0) {
            continue;
        }
        particle_vars = particle + 0x20;
        if (timer_tick_short(particle_vars + 0x1E) != 0) {
            if (pvar[0x42] == 0 && orb_direction_owner != 0) {
                pvar[0x42] = 1;
            }
            particle_free(particle);
            *slot = 0;
            continue;
        }
        ratio = 1.0f - (f32)*(s16 *)(particle_vars + 0x1E) / (f32)*(s16 *)(particle_vars + 0x1C);
        src = (f32 *)(particle + 0x30);
        vA.x = src[0];
        vA.y = src[1];
        vA.z = src[2];
        vA.w = 0.0f;
        vB.x = vA.x - *(f32 *)(particle_vars + 0x4);
        vB.y = vA.y - *(f32 *)(particle_vars + 0x8);
        vB.z = vA.z - *(f32 *)(particle_vars + 0xC);
        vC.x = goal.x - *(f32 *)(particle_vars + 0x4);
        vC.y = goal.y - *(f32 *)(particle_vars + 0x8);
        vC.z = goal.z - *(f32 *)(particle_vars + 0xC);
        *(f32 *)(particle + 0x10) = scalar_cubic(vB.x, vA.x, goal.x, vC.x, ratio);
        *(f32 *)(particle + 0x14) = scalar_cubic(vB.y, vA.y, goal.y, vC.y, ratio);
        *(f32 *)(particle + 0x18) = scalar_cubic(vB.z, vA.z, goal.z, vC.z, ratio);
        spark_pos.x = rand_range_signed_mp(0.0f, 0.01f) + *(f32 *)(particle + 0x10);
        spark_pos.y = rand_range_signed_mp(0.0f, 0.01f) + *(f32 *)(particle + 0x14);
        spark_pos.z = rand_range_signed_mp(0.0f, 0.01f) + *(f32 *)(particle + 0x18);
        spark = particle_spawn_follow_sparkle(&spark_pos, 0x11, 0, 0);
        if (spark != 0) {
            *(s32 *)(spark + 4) = 0x7F7F4040;
            *(f32 *)(spark + 0xC) = 10000.0f;
        }
    }
}
/* localdecomp:end func_L40_003DA390 */
