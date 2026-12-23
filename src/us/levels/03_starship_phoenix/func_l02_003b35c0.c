#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* Regional counterpart using the same source pattern as `phoenix_collectible_b1_sparkle_burst_us`. */
#include "common.h"

/* NTSC-U counterpart of func_L03_003C1280 (src/levels/03_starship_phoenix/L03_003C1280.c) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } SparkleBurstVector;

/* localdecomp:start func_L02_003B35C0 */
extern u8 D_L02_001E1300_003B35C0[];
extern void func_00388830(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

void func_L02_003B35C0(f32 *pos, s32 count) {
    f32 velocity[4], origin[4];
    SparkleBurstVector direction;
    SparkleBurstVector axis;
    f32 offset[4];
    f32 size, zero, angle, k;
    s32 sign;
    s32 i;
    u8 *p;
    vec_sub_ab(&direction, D_L02_001E1300_003B35C0, pos);
    func_00388830(offset, &direction, 0.3f);
    direction.z = 0;
    axis.x = 0;
    axis.y = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    k = 0.0166666675f;
    zero = direction.z;
    for (; i < count; i++) {
        size = func_0037E250(0.5f, 2.0f);
        sign = func_0037E1D8(2);
        if (!sign) sign--;
        angle = func_0037E250(-1.0471976f, 1.0471976f);
        func_00389158(velocity, &direction, &axis, angle);
        func_00388830(velocity, velocity, func_0037E250(0.05f, 3.0f) * k);
        velocity[2] = func_0037E250(1.0f, 5.0f) * k;
        vec_add_ab(origin, pos, offset);
        pos[0] += rand_range_signed(zero, 0.15f);
        pos[1] += rand_range_signed(zero, 0.15f);
        pos[2] += rand_range_signed(zero, 0.15f);
        p = particle_spawn_sparkle(origin, size * 0.1f, 0x3C, size, 0.002f, 0xDD10FFFF, 0, sign, velocity, 0);
        if (p) p[9] = 0x74;
        p = particle_spawn_sparkle(origin, size * 0.07f, 0x3C, size * 0.7f, 0.002f, 0xDD10FFFF, 1, -sign, velocity, 0);
        if (p) p[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L02_003B35C0 */
