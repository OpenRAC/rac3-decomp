#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003E0140 (src/levels/shared/L09_003DF890.c) */
#include "vu0.h"
#include "vu0.h"
extern u8 D_L09_001E2B80_003DE5F8[];
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32 a, f32 b);

/* localdecomp:start func_L09_003DE5F8 */
#include "vu0.h"

extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 D_L09_001E2B80_003DE5F8[];

void vehicle_bullet_impact_sparks(f32 *a0) {
    f32 d[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 angle;
    f32 r;
    f32 p;
    f32 t;
    s32 n;
    s32 i;
    f32 size;

    vec_sub_ab(d, D_L09_001E2B80_003DE5F8, a0);
    angle = func_00388A28(d[0], d[1]);
    for (i = 0; i < 8; i++) {
        r = func_0037E250(0.5f, 1.0f);
        n = rand_range_signed(1.0f, 2.0f);
        size = func_0037E250(0.05f, 0.2f) * 210000.0f;
        p = func_0037E250(0.0f, 1.3962634f);
        t = func_00389380(angle, rand_range_signed(0.0f, 1.3962634f));
        func_0037E4B8(vel, 0.0166666675f * r, t, p);
        pos[0] = a0[0] + rand_range_signed(0.0f, 0.1f);
        pos[1] = a0[1] + rand_range_signed(0.0f, 0.1f);
        pos[2] = a0[2] + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember_us(pos, vel, 30, 127, 0x7F7F7F, n, func_0037E250(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L09_003DE5F8 */
