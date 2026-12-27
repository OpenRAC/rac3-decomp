#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/thran_asteroid_belt_records.h"
#include "vu0.h"

/* localdecomp:start func_L19_00465AD0 */
extern u8 *particle_type_60_textures[];
extern f32 particle_type_60_size_min;
extern f32 particle_type_60_size_max;
__asm__(".extern D_L19_001D7EBC, 4");
extern f32 particle_type_60_rate_base;
__asm__(".extern D_L19_001D7EC0, 4");
extern struct ParticleSpawnTypeRecord *particle_alloc(s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);

/* Spawns a particle of type 0x60 at position with the given velocity, a random size and roll,
   and a lifetime of life frames scaled by 5/6. Returns the particle, or 0 when none is free. */
struct ParticleSpawnTypeRecord *particle_spawn_type_60_thran(void *position, void *velocity, s32 life) {
    struct ParticleSpawnTypeRecord *particle = particle_alloc(0x60);
    struct ParticleSpawnTypeRecord2 *data;
    f32 rate_base;
    s32 v;
    if (particle != 0) {
        particle->unk_09 = 0x42;
        particle->unk_03 = 0x44;
        particle->unk_01 = 0;
        data = &particle->unk_20;
        particle->unk_02 = *particle_type_60_textures[0];
        particle->unk_0C = rand_range(particle_type_60_size_min, particle_type_60_size_max) * 0.5f * 210000.0f;
        particle->unk_08 = rand_below(0xFF);
        particle->unk_04 = 0x40808080;
        particle->unk_0A = (life * 5 + 2) / 6;
        *(vu0_q *)&particle->unk_10 = *(vu0_q *)position;
        *(vu0_q *)&particle->unk_20 = *(vu0_q *)velocity;
        data->unk_0C = 0;
        data->unk_18 = particle->unk_0C + particle->unk_0C;
        v = rand_int(0, 3);
        rate_base = particle_type_60_rate_base;
        data->unk_14 = v;
        data->unk_10 = ((life / 2) * 5 + 2) / 6;
        data->unk_1C = rand_range(rate_base, rate_base + 2.0f) * 0.00040000002f;
    }
    return particle;
}
/* localdecomp:end func_L19_00465AD0 */
