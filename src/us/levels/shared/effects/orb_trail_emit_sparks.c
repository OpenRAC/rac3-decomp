#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/effects_types.h"

/*
 * NTSC-U version of `orb_trail_emit_sparks`. Constants changed from PAL to NTSC-U: 0.04 ->
 * 0.0333333; 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L40_003D9B20 */
#include "vu0.h"



extern vu0_v4 camera_position_l40_us;
extern f32 rand_range_mp_us(f32, f32);
extern void vec_scale_us(void *d, void *s, f32 k);
extern f32 func_L39_005B25C8_003D9B20(void);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 rand_below_mp_us(s32);
extern void particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* Spawns two layered particle sparks at the moby's position, with directions rotated around the
 * vector to a fixed point and speeds taken from the object's direction, each with random alpha and
 * the object's virtual get call. */
void orb_trail_emit_sparks_us(u8 *a0, OrbTrailOwner *a1) {
    vu0_v4 diff;
    vu0_v4 dir;
    vu0_v4 out;

    vec_sub_ab(&diff, &camera_position_l40_us, a0 + 0x10);
    vec_scale_us(&dir, &a1->dir, rand_range_mp_us(0.0166666675f, 0.0333333351f));
    vec_rotate_axis_us(&out, &dir, &diff, func_L39_005B25C8_003D9B20());
    particle_spawn_drift_mp((vu0_v4 *)(a0 + 0x10), &out, 0x50804040, 0x3C, rand_below_mp_us(0xFF) & 0xFF, 1, 0x40, a1->vt->get(a1), 0.4f);
    particle_spawn_drift_mp((vu0_v4 *)(a0 + 0x10), &out, 0x407F7F7F, 0x3C, rand_below_mp_us(0xFF) & 0xFF, 1, 0x40, a1->vt->get(a1), 0.2f);
}
/* localdecomp:end func_L40_003D9B20 */
