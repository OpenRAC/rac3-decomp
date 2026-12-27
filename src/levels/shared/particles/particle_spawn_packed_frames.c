#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_particles.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_004729D8 */

extern u8 *particle_packed_frames_texture[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);

/* Spawns particle type 0x6C with two vectors, random packed frame numbers and four motion bytes
   in units of 1/128 (each picked at random when passed as 0). tex 1 to 14 fixes the upper
   nibble, which also sets the alpha. Returns the particle, or 0. */
Particle *particle_spawn_packed_frames(vu0_v4 *pos, struct ParticleSpawnPackedFramesVars *vec_a, f32 *vec_b, s32 blend, s32 life, u8 c1E, u8 c1F, u8 c1C, u8 c1D, u8 tex, f32 scale)
{
    Particle *particle = particle_alloc(0x6C);
    FireSmokeData *data;
    f32 *data_vec_b;
    s32 low_nibble, high_nibble;
    if (particle != 0) {
        particle->position = *pos;
        particle->blend = blend;
        particle->shape = 0;
        particle->draw_range = 0x44;
        data = &particle->data.fire_smoke;
        particle->spin = rand_below(0xFF);
        data_vec_b = particle->data.fire_smoke.velocity;
        particle->texture = *particle_packed_frames_texture[0];
        particle->timer = life;
        data->drift[0] = vec_a->unk_00;
        data->drift[1] = vec_a->unk_04;
        data->drift[2] = vec_a->unk_08;
        data_vec_b[0] = vec_b[0];
        data_vec_b[1] = vec_b[1];
        data_vec_b[2] = vec_b[2];
        low_nibble = rand_int(0, 0xB);
        if (tex != 0 && tex < 15) high_nibble = tex;
        else high_nibble = rand_int(0, 0xF);
        data->gray_and_alpha = low_nibble | (high_nibble << 4);
        data->state_and_spin = rand_int(1, 4) << 4;
        data->total_life = life;
        if (c1E == 0) data->start_size = (s32)(rand_range(0.3f, 0.5f) * 128.0f);
        else data->start_size = c1E;
        if (c1F == 0) data->end_size = (s32)(rand_range(1.0f, 2.0f) * 128.0f);
        else data->end_size = c1F;
        if (c1C == 0) data->start_speed = (s32)(rand_range(0.9f, 1.1f) * 0.10000001f * 128.0f);
        else data->start_speed = c1C;
        if (c1D == 0) data->end_speed = (s32)(rand_range(0.0f, 0.0125f) * 128.0f);
        else data->end_speed = c1D;
        data->drift_scale = (s32)(scale * 128.0f);
        particle->color = ((high_nibble + 0x70) << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_004729D8 */
