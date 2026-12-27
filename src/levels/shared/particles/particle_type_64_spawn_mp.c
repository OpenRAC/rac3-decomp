#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CE670 */
/* from rac2-decomp's func_L00_0033AA40 */

extern Particle *part_alloc(s32);
extern f32 rand_range_mp(f32, f32);
extern u8 *D_L39_00296918_005CE670[];

/* Spawns a type 64 particle with a position, velocity, lifetime, size, color and two float
   parameters, and a random roll. Returns the particle, or 0 if none is free. */
Particle *particle_type_64_spawn_mp(vu0_v4 *position, vu0_v4 *velocity, s32 frames, f32 particle_size, f32 a, f32 b, u32 color, u32 value,
                      s32 additive) {
    Particle *particle = part_alloc(0x40);
    BurstingEmberData *data;

    if (particle) {
        particle->position = *position;
        particle->draw_range = 0x21;
        data = &particle->data.bursting_ember;
        particle->blend = additive ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = D_L39_00296918_005CE670[0][1];
        particle->color = color;
        particle->size = particle_size * 210000.0f;
        {
            f32 roll = rand_range_mp(0.0f, 255.0f);

            particle->timer = frames;
            particle->spin = (s32)roll;
        }
        data->velocity = *velocity;
        data->end_color = value;
        data->floor_z = a;
        do { data->gravity = b; } while (0);
    }
    return particle;
}
/* localdecomp:end func_L39_005CE670 */
