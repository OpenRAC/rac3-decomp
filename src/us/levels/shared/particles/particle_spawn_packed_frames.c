#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_particles.h"
#include "structs/particle.h"
#include "common.h"
/* localdecomp:start func_L01_0046F288 */

extern u8 *particle_packed_frames_texture_us[];
extern Particle *particle_alloc(s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);

/* Returns the particle, or 0. */
Particle *particle_spawn_packed_frames_us(vu0_v4 *pos, struct ParticleSpawnPackedFramesVars *a, f32 *b, s32 render, s32 life, u8 c1E, u8 c1F, u8 c1C, u8 c1D, u8 tex, f32 scale)
{
    Particle *particle = particle_alloc(0x6C);
    FireSmokeData *data;
    f32 *v;
    s32 t, n;
    if (particle != 0) {
        particle->position = *pos;
        particle->blend = render;
        particle->shape = 0;
        particle->draw_range = 0x44;
        data = &particle->data.fire_smoke;
        particle->spin = rand_below_us(0xFF);
        v = particle->data.fire_smoke.velocity;
        particle->texture = *particle_packed_frames_texture_us[0];
        particle->timer = life;
        data->drift[0] = a->unk_00;
        data->drift[1] = a->unk_04;
        data->drift[2] = a->unk_08;
        v[0] = b[0];
        v[1] = b[1];
        v[2] = b[2];
        t = rand_int_us(0, 0xB);
        if (tex != 0 && tex < 15) n = tex;
        else n = rand_int_us(0, 0xF);
        data->gray_and_alpha = t | (n << 4);
        data->state_and_spin = rand_int_us(1, 4) << 4;
        data->total_life = life;
        if (c1E == 0) data->start_size = (s32)(rand_range_us(0.3f, 0.5f) * 128.0f);
        else data->start_size = c1E;
        if (c1F == 0) data->end_size = (s32)(rand_range_us(1.0f, 2.0f) * 128.0f);
        else data->end_size = c1F;
        if (c1C == 0) data->start_speed = (s32)(rand_range_us(0.9f, 1.1f) * 0.0833333358f * 128.0f);
        else data->start_speed = c1C;
        if (c1D == 0) data->end_speed = (s32)(rand_range_us(0.0f, 0.0125f) * 128.0f);
        else data->end_speed = c1D;
        data->drift_scale = (s32)(scale * 128.0f);
        particle->color = ((n + 0x70) << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_0046F288 */
