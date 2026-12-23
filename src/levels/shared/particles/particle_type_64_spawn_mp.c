#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CE670 */
/* from rac2-decomp's func_L00_0033AA40 */
typedef int u128_t_005CE670 __attribute__((mode(TI)));

extern u8 *part_alloc(s32);
extern f32 rand_range_mp(f32, f32);
extern u8 *D_L39_00296918_005CE670[];

/* Spawns a type 64 particle with a position, velocity, lifetime, size, color and two float
   parameters, and a random roll. Returns the particle, or 0 if none is free. */
void *particle_type_64_spawn_mp(void *position, void *velocity, s32 frames, f32 particle_size, f32 a, f32 b, u32 color, u32 value,
                      s32 additive) {
    u8 *particle = part_alloc(0x40);
    f32 *data;

    if (particle) {
        *(u128_t_005CE670 *)(particle + 0x10) = *(u128_t_005CE670 *)position;
        particle[9] = 0x21;
        data = (f32 *)(particle + 0x20);
        particle[3] = additive ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = D_L39_00296918_005CE670[0][1];
        *(u32 *)(particle + 4) = color;
        *(f32 *)(particle + 0xC) = particle_size * 210000.0f;
        {
            f32 roll = rand_range_mp(0.0f, 255.0f);

            *(s16 *)(particle + 0xA) = frames;
            particle[8] = (s32)roll;
        }
        *(u128_t_005CE670 *)data = *(u128_t_005CE670 *)velocity;
        *(u32 *)(data + 6) = value;
        data[4] = a;
        do { data[5] = b; } while (0);
    }
    return particle;
}
/* localdecomp:end func_L39_005CE670 */
