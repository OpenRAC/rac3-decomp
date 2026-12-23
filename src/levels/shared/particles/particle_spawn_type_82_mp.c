#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005D0378 */
extern void *part_alloc(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 mp_rand();
extern u8 *mp_particle_type_82_textures[];
/* Spawns a type 82 particle with a random one of eight textures; kinds below 5 get a random size
   and lifetime, others fixed ones. Returns the particle, or 0 if none is free. */
void *particle_spawn_type_82_mp(u128_t *position, u128_t *velocity, u8 kind, s32 user_arg) {
    u8 *particle = part_alloc(0x52);
    u8 *data;
    f32 random_turn;
    if (particle != 0) {
        *(u128_t *)(particle + 0x10) = *position;
        data = particle + 0x20;
        *(u128_t *)(particle + 0x20) = *velocity;
        *(u32 *)(particle + 4) = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        random_turn = rand_range_mp(0.0f, 1.0f);
        *(f32 *)(data + 0x10) = random_turn;
        particle[8] = (s32)(random_turn * 256.0f);
        particle[2] = mp_particle_type_82_textures[0][mp_rand() & 7];
        data[0x18] = kind;
        *(s16 *)(data + 0x14) = 0;
        *(s16 *)(data + 0x16) = 0;
        if (kind < 5) {
            *(f32 *)(particle + 0xC) = rand_range_mp(7000.0f, 10000.0f);
            *(s16 *)(particle + 0xA) = 15 - mp_rand() % 12;
        } else {
            *(s16 *)(particle + 0xA) = 15;
            *(f32 *)(particle + 0xC) = 10000.0f;
        }
        *(s32 *)(data + 0x1C) = user_arg;
    }
    return particle;
}
/* localdecomp:end func_L39_005D0378 */
