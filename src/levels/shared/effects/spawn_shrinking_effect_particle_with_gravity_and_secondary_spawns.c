#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C7B40 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 b8;
    u8 b9;
    s16 hA;
    float fC;
    u128_t v10;
    u128_t v20;
    s32 w30;
    s32 w34;
    s16 h38;
    s16 h3A;
    float f3C;
} ShrinkingParticle;

extern u8 *shrinking_particle_texture_mp[];
extern void *part_alloc(s32);
extern s32 mp_rand(void);

/* from `particle_spawn_spark_mp`'s shape */
/* Spawns a type 15 particle with a position, velocity, color, lifetime and size; a texture or
   blend of -1 takes the default. Returns the particle, or 0 if the lifetime is 0 or none is
   free. */
ShrinkingParticle *particle_spawn_with_velocity_mp(u128_t *pos, u128_t *velocity, s32 color, s32 a3, s32 life, s32 a5, s32 texture, s32 blend, float size, s32 a9) {
    ShrinkingParticle *particle;
    u8 *data;
    if (life == 0) {
        return 0;
    }
    particle = part_alloc(0xF);
    if (particle != 0) {
        particle->v10 = *pos;
        particle->w4 = color;
        *(float *)((u8 *)&particle->v10 + 12) = (float)a9;
        particle->b9 = 0xA4;
        if (blend != -1) {
            particle->b3 = blend;
        } else {
            particle->b3 = 0x48;
        }
        particle->b1 = 0;
        particle->fC = size;
        particle->b8 = mp_rand();
        if (texture == -1) {
            particle->b2 = *shrinking_particle_texture_mp[0];
        } else {
            particle->b2 = texture;
        }
        particle->hA = life;
        data = (u8 *)&particle->v20;
        *(s16 *)(data + 0x18) = life;
        *(float *)(data + 0x1C) = size;
        *(s32 *)(data + 0x10) = color;
        *(s32 *)(data + 0x14) = a3;
        *(s16 *)(data + 0x1A) = a5;
        particle->v20 = *velocity;
        *(float *)(data + 0xC) = 0.00584f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C7B40 */
