#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030BF20 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0030BC80 */
/* coil_arc_sparks: the sparks where a Plasma Storm arc strikes its target, count pairs of a
   coloured spark and a white one flying out of direction in a cone of +-90 degrees */
void coil_arc_sparks_us(f32 *position, f32 *direction, s32 count, u32 colour) {
    extern f32 func_0037E250(f32,f32);
    extern s32 func_0037E1D8(s32);
    extern void func_00388BD0(void *,void *);
    extern void func_003888C8(void *,void *,void *);
    extern void func_00388830(f32 *,f32 *,f32);
    extern f32 rand_range_signed(f32,f32);
    extern s32 func_0013D3E0(void);
    extern u8 *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity;
    vu0_v4 original;
    vu0_v4 angles;
    vu0_v4 matrix[3];
    f32 size;
    s32 sign;
    s32 i;
    u8 *particle;

    for (i = 0; i < count; i++) {
        size = func_0037E250(1.75f, 2.0f);
        sign = func_0037E1D8(2);
        if (!sign) sign--;
        angles.w = 0.0f;
        angles.y = func_0037E250(-1.5707964f, 1.5707964f);
        angles.x = func_0037E250(-1.5707964f, 1.5707964f);
        angles.z = func_0037E250(-1.5707964f, 1.5707964f);
        func_00388BD0(matrix, &angles);
        func_003888C8(&velocity, direction, matrix);
        func_00388830((f32 *)&velocity, (f32 *)&velocity, 0.05f);
        velocity.z += 0.05f;
        *(vu0_q *)&original = *(vu0_q *)position;
        position[0] += rand_range_signed(0.0f, 0.15f);
        position[1] += rand_range_signed(0.0f, 0.15f);
        position[2] += rand_range_signed(0.0f, 0.15f);
        /* both halves of this coin toss spawn the same pair (retail keeps only the andi) */
        if ((u32)func_0013D3E0() % 2) {
            particle = particle_spawn_sparkle(position, 60, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.00200000009f, 1);
            if (particle) particle[9] = 116;
            particle = particle_spawn_sparkle(position, 60, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.00200000009f, 1);
            if (particle) particle[9] = 116;
        } else {
            particle = particle_spawn_sparkle(position, 60, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.00200000009f, 1);
            if (particle) particle[9] = 116;
            particle = particle_spawn_sparkle(position, 60, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.00200000009f, 1);
            if (particle) particle[9] = 116;
        }
    }
}
/* localdecomp:end func_L01_0030BC80 */
