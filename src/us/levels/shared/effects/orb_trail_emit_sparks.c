#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D9D28 (src/levels/shared/L40_003D9D28.c): 0.04 -> 0.0333333; 0.02 -> 0.0166667 */
/* localdecomp:start func_L40_003D9B20 */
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

extern vu0_v4 camera_position_l40_us;
extern f32 rand_range_mp_us(f32, f32);
extern void func_003886E8(void *d, void *s, f32 k);
extern f32 func_L39_005B25C8_003D9B20(void);
extern void func_00389158(void *, void *, void *, f32);
extern s32 rand_below_mp_us(s32);
extern void particle_spawn_drift_mp(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* Spawns two layered particle sparks at the moby's position, with directions rotated around the
 * vector to a fixed point and speeds taken from the object's direction, each with random alpha and
 * the object's virtual get call. */
void orb_trail_emit_sparks(u8 *a0, OrbTrailOwner *a1) {
    vu0_v4 diff;
    vu0_v4 dir;
    vu0_v4 out;

    vec_sub_ab(&diff, &camera_position_l40_us, a0 + 0x10);
    func_003886E8(&dir, &a1->dir, rand_range_mp_us(0.0166666675f, 0.0333333351f));
    func_00389158(&out, &dir, &diff, func_L39_005B25C8_003D9B20());
    particle_spawn_drift_mp((vu0_v4 *)(a0 + 0x10), &out, 0x50804040, 0x3C, rand_below_mp_us(0xFF) & 0xFF, 1, 0x40, a1->vt->get(a1), 0.4f);
    particle_spawn_drift_mp((vu0_v4 *)(a0 + 0x10), &out, 0x407F7F7F, 0x3C, rand_below_mp_us(0xFF) & 0xFF, 1, 0x40, a1->vt->get(a1), 0.2f);
}
/* localdecomp:end func_L40_003D9B20 */
