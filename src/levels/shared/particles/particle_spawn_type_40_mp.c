#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CB428 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    u128_t v10;
    u128_t v20;
    f32 f30;
    s16 h34;
    s16 h36;
    u8 b38;
    u8 b39;
    u8 pad3A[2];
    s32 w3C;
} ParticleType40;

extern u8 *mp_particle_type_40_textures[];
extern void *part_alloc(s32);
extern s32 mp_rand(void);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);

/* Spawns a type 40 particle with a random one of eight textures and a size proportional to
   `scale`/32; kinds below 5 get a random size and lifetime, others fixed ones. */
ParticleType40 *particle_spawn_type_40_mp(u128_t *position, u128_t *velocity, u8 kind, s32 user_arg, u8 scale, s32 c) {
    ParticleType40 *particle = part_alloc(0x28);
    u8 *data;
    f32 random_turn;
    if (particle != 0) {
        particle->v10 = *position;
        data = (u8 *)&particle->v20;
        particle->v20 = *velocity;
        particle->w4 = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->b1 = 0;
        particle->b9 = ((c >> 5) << 4) + 4;
        particle->b3 = 0x44;
        random_turn = rand_angle_mp();
        *(f32 *)(data + 0x10) = random_turn;
        particle->b8 = random_turn * 256.0f;
        particle->b2 = mp_particle_type_40_textures[0][mp_rand() & 7];
        data[0x19] = scale;
        data[0x18] = kind;
        *(s16 *)(data + 0x14) = 0;
        *(s16 *)(data + 0x16) = 0;
        if (kind < 5) {
            f32 size_factor = data[0x19] * 0.03125f;
            particle->fC = rand_range_mp(size_factor * 21000.0f, size_factor * 30000.0f);
            particle->hA = 15 - mp_rand() % 12;
        } else {
            particle->fC = data[0x19] * 0.03125f * 30000.0f;
            particle->hA = 15;
        }
        *(s32 *)(data + 0x1C) = user_arg;
    }
    return particle;
}
/* localdecomp:end func_L39_005CB428 */
