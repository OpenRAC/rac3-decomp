#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D2930 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *particle_type_99_textures_mp[];
extern u8 *part_alloc(s32);
extern float rand_range_mp(float, float);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern float rand_angle_mp(void);

/* Spawns a type 99 particle (probably smoke) with random size, roll, spin and pull. The lifetime
   is given in 60ths of a second and converted to 50 Hz frames. */
u8 *particle_spawn_pulled_puff_mp(u128_t *position, u128_t *velocity, s32 lifetime) {
    u8 *particle = part_alloc(0x63);
    u8 *data;
    if (particle) {
        data = particle + 0x20;
        particle[9] = 0x42;
        particle[3] = 0x44;
        particle[1] = 0;
        particle[2] = *particle_type_99_textures_mp[0];
        *(float *)(particle + 0xC) = rand_range_mp(0.05f, 0.2f) * 210000.0f;
        particle[8] = rand_below_mp(255);
        *(s16 *)(particle + 0xA) = (lifetime * 5 + 2) / 6;
        *(u128_t *)(particle + 0x10) = *position;
        *(u128_t *)data = *velocity;
        *(float *)(data + 0xC) = rand_range_mp(0.6f, 2.6f) * 0.00040000002f;
        *(float *)(data + 0x18) = *(float *)(particle + 0xC) * 2.0f;
        *(s16 *)(data + 0x16) = rand_int_mp(0, 3);
        *(s16 *)(data + 0x14) = ((lifetime / 2) * 5 + 2) / 6;
        *(float *)(data + 0x1C) = rand_angle_mp();
    }
    return particle;
}
/* localdecomp:end func_L39_005D2930 */
