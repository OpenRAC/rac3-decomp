#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046EE10 */
extern Particle *particle_alloc(s32);
extern u8 *particle_ranged_ember_textures_us[];
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);

/* Spawns particle type 0x6B, a dark puff with random spin, size and speed that travels at most
   scale units along vel. Returns the particle, or 0. */
Particle *particle_spawn_ranged_ember_smoke_us(vu0_v4 *pos, f32 *vel, f32 scale, s32 id, s32 life) {
    Particle *particle;
    RangedEmberData *data;
    s32 r;

    particle = particle_alloc(0x6B);
    if (particle != 0) {
        particle->position = *pos;
        particle->blend = id;
        particle->shape = 0;
        data = &particle->data.ranged_ember;
        particle->draw_range = 0x44;
        particle->spin = rand_below_us(0xFF);
        particle->texture = *particle_ranged_ember_textures_us[0];
        particle->timer = life;
        data->velocity[0] = vel[0];
        data->velocity[1] = vel[1];
        data->velocity[2] = vel[2];
        /* BUG: the limits are the wrong way round, so this gives 15 to 17. */
        r = rand_int_us(0xF, 0xB);
        data->end_color = (r << 16) + (r << 8) + r;
        data->spin = rand_int_us(1, 4);
        data->total_life = life;
        data->flags = 0;
        data->alpha = rand_int_us(0x5F, 0x7F);
        data->start_size = rand_range_us(0.125f, 0.15f) * 0.5f * 210000.0f;
        data->end_size = rand_range_us(0.25f, 0.5f) * 210000.0f;
        data->max_distance = (s32)(scale * 128.0f);
        data->start_speed = (s32)(rand_range_us(0.9f, 1.1f) * 0.0833333358f * 128.0f);
        data->end_speed = (s32)(rand_range_us(0.0f, 0.0125f) * 128.0f);
        data->travelled = 0;
        particle->color = (data->alpha << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_0046EE10 */
