#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L02_00350200 (src/levels/02_florana/L02_00350200.c). */
#include "common.h"

/* localdecomp:start func_L02_0034F1A0 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern u8 hero_pickup_point_us[];
extern f32 func_00388A28(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_003887A0(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

void florana_thrower_head_aim_us(u8 *a0, s32 a1)
{
    u8 *v;
    V4 a;
    V4 b;
    V4 d;
    f32 ang;
    f32 p;
    f32 rate;
    f32 rate2;

    v = *(u8 **)(a0 + 0x68);
    rate = 0.04f;
    rate2 = 0.3f;
    *(u128_t *)&a = *(u128_t *)hero_pickup_point_us;
    if (a1) {
        *(u128_t *)&b = *(u128_t *)(a0 + 0x10);
        b.z += 2.0f;
        vec_sub_ab(&d, &a, &b);
        ang = func_003893C8(func_00388A28(d.x, d.y), *(f32 *)(a0 + 0xF8));
        p = -func_00388A28(func_003887A0(&d), d.z);
        if (ang > 1.5707964f) {
            ang = 1.5707964f;
        } else if (ang < -1.5707964f) {
            ang = -1.5707964f;
        }
        if (p > 0.5235988f) {
            p = 0.5235988f;
        } else if (p < -0.5235988f) {
            p = -0.5235988f;
        }
        *(f32 *)(v + 0x2A4) = p;
        *(f32 *)(v + 0x2A8) = ang * 0.6f;
        *(f32 *)(v + 0x9A8) = ang * 0.4f;
    }
    joint_layer_drive(a0, v + 0x940, 3, rate, rate2);
}
/* localdecomp:end func_L02_0034F1A0 */
