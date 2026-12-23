#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00562858 (src/levels/shared/L39_00562858.c) */
/* localdecomp:start func_L39_00561D48 */
#include "vu0.h"

extern f32 func_00388A28(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns 15 ember particles at a0 flying away from the position stored at a1 + 0x23A0, with random
 * speeds, tilt and size. */
void mp_laser_bolt_impact_embers_us(f32 *a0, u8 *a1) {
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

    vec_sub_ab(d, a1 + 0x23A0, a0);
    angle = func_00388A28(d[0], d[1]);
    for (i = 0; i < 15; i++) {
        r = rand_range_mp_us(0.5f, 1.0f);
        n = rand_range_signed_mp_us(1.0f, 2.0f);
        size = rand_range_mp_us(0.05f, 0.2f) * 210000.0f;
        p = rand_range_mp_us(0.0f, 1.3962634f);
        t = func_00389380(angle, rand_range_signed_mp_us(0.0f, 1.3962634f));
        func_0037E4B8(vel, 0.0166666675f * r, t, p);
        pos[0] = a0[0] + rand_range_signed_mp_us(0.0f, 0.1f);
        pos[1] = a0[1] + rand_range_signed_mp_us(0.0f, 0.1f);
        pos[2] = a0[2] + rand_range_signed_mp_us(0.0f, 0.1f);
        particle_spawn_ember_us(pos, vel, 30, 127, 0x7F7F7F, n, rand_range_mp_us(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_00561D48 */
