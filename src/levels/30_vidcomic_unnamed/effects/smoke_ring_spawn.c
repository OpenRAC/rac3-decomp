#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00427F30 */
typedef int u128_t_00427F30 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00427F30;
extern f32 rand_range_signed(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);

/* Spawns n smoke particles flying outwards in an even ring in the x-y plane from pos. radius is
   their outward speed, spread a random addition to it, lo and hi the size range. */
void smoke_ring_spawn(void *pos, s32 n, u32 colour, f32 radius, f32 spread, f32 lo, f32 hi) {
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
        speed = radius * 0.020000001f + rand_range_signed(0.0f, spread * 0.020000001f);
        velocity.x = speed * fast_sin(angle);
        velocity.y = speed * fast_cos(angle);
        texture = rand_int(0, 2) - 1;
        size_scale = 210000.0f;
        particle = particle_spawn_smoke(pos, 0.1f, 1.0f, 1.0f, rand_range(lo, hi) * size_scale, texture, &velocity,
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
