#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_005C7B40 */
typedef struct {
    u8 pad0;
    u8 unk_01;
    u8 texture;
    u8 blend;
    s32 color;
    u8 unk_08;
    u8 unk_09;
    s16 life;
    float size;
    vu0_q unk_10;
    vu0_q unk_20;
    s32 unk_30;
    s32 unk_34;
    s16 unk_38;
    s16 unk_3A;
    float unk_3C;
} ShrinkingParticle;

extern u8 *shrinking_particle_texture_mp[];
extern void *part_alloc(s32);
extern s32 mp_rand(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ float unk_0C;
} SpawnShrinkingEffectParticleWithGravityAndSecondarySpawnsUnk10;


/* from `particle_spawn_spark_mp`'s shape */
/* Spawns a type 15 particle with a position, velocity, color, lifetime and size; a texture or
   blend of -1 takes the default. Returns the particle, or 0 if the lifetime is 0 or none is
   free. */
ShrinkingParticle *particle_spawn_with_velocity_mp(vu0_q *pos, vu0_q *velocity, s32 color, s32 a3, s32 life, s32 a5, s32 texture, s32 blend, float size, s32 a9) {
    ShrinkingParticle *particle;
    struct ParticleSpawnWithRecord *data;
    if (life == 0) {
        return 0;
    }
    particle = part_alloc(0xF);
    if (particle != 0) {
        particle->unk_10 = *pos;
        particle->color = color;
        ((SpawnShrinkingEffectParticleWithGravityAndSecondarySpawnsUnk10 *)(&particle->unk_10))->unk_0C = (float)a9;
        particle->unk_09 = 0xA4;
        if (blend != -1) {
            particle->blend = blend;
        } else {
            particle->blend = 0x48;
        }
        particle->unk_01 = 0;
        particle->size = size;
        particle->unk_08 = mp_rand();
        if (texture == -1) {
            particle->texture = *shrinking_particle_texture_mp[0];
        } else {
            particle->texture = texture;
        }
        particle->life = life;
        data = (struct ParticleSpawnWithRecord *)&particle->unk_20;
        data->life = life;
        data->size = size;
        data->color = color;
        data->unk_14 = a3;
        data->unk_1A = a5;
        particle->unk_20 = *velocity;
        data->unk_0C = 0.00584f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C7B40 */
