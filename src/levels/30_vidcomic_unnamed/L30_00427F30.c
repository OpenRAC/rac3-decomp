#include "common.h"

/* localdecomp:start func_L30_00427F30 */
typedef int u128_t_00427F30 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00427F30;
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);

/* Spawns n smoke particles flying outwards in an even ring in the x-y plane from pos. radius is
   their outward speed, spread a random addition to it, lo and hi the size range. */
void func_L30_00427F30(void *pos, s32 n, u32 colour, f32 radius, f32 spread, f32 lo, f32 hi) {
    V4_00427F30 velocity;
    s32 i;
    s32 texture;
    f32 angle;
    f32 speed;
    f32 tau;
    f32 size_scale;
    u8 *particle;
    u8 *particle_data;

    *(u128_t_00427F30 *)&velocity = 0;
    velocity.w = 1.0f;
    for (i = 0; i < n; i++) {
        tau = 6.2831855f;
        angle = (f32)i / (f32)n * tau;
        speed = radius * 0.020000001f + func_L01_00443A18(0.0f, spread * 0.020000001f);
        velocity.x = speed * func_0038D0B0(angle);
        velocity.y = speed * func_0038D098(angle);
        texture = func_00382498(0, 2) - 1;
        size_scale = 210000.0f;
        particle = func_L01_004669B0(pos, 0.1f, 1.0f, 1.0f, func_003824E0(lo, hi) * size_scale, texture, &velocity,
                              colour | 0x7F7F7F, 0);
        if (particle != 0) {
            particle_data = particle + 0x20;
            *(s16 *)(particle + 0xA) = 0x32;
            *(s32 *)(particle_data + 4) = 2;
            particle_data[0xA] = colour;
            particle_data[0xB] = particle[0xA];
        }
    }
}
/* localdecomp:end func_L30_00427F30 */

LINKER_REMNANT("asm/levels", func_L30_00428120);
