#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_glow_2.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D1AB8 */
extern Particle *part_alloc(s32);
extern int mp_rand(void);
extern unsigned char *glow_particle_textures[];

/* from this file's neighbour `particle_spawn_type_21_mp` (same effect-spawn shape) */
/* Spawns a type 91 particle with a position, velocity, color, lifetime, size and pull (`g` times
   0.0004); a texture or blend of -1 takes the default. Returns the particle, or 0 if the
   lifetime is 0 or none is free. */
Particle *particle_spawn_glow_mp(vu0_v4 *position, vu0_v4 *velocity, int color, int a3, int life, int a5, int texture, int blend, float size, float gravity, int h)
{
    Particle *particle;
    FirePuffData *data;

    if (life == 0)
        return 0;
    particle = part_alloc(0x5B);
    if (particle != 0) {
        particle->position = *position;
        particle->color = color;
        particle->position.w = h;
        particle->draw_range = 0xA4;
        if (blend != -1)
            particle->blend = blend;
        else
            particle->blend = 0x48;
        particle->shape = 0;
        particle->size = size;
        particle->spin = mp_rand();
        if (texture == -1)
            particle->texture = (*glow_particle_textures)[0];
        else
            particle->texture = (*glow_particle_textures)[texture];
        particle->timer = life;
        data = &particle->data.fire_puff;
        data->total_life = life;
        data->start_size = size;
        data->start_color = color;
        data->end_color = a3;
        data->sheds = a5;
        data->velocity = *velocity;
        data->velocity.w = gravity * 0.000400000019f;
    }
    return particle;
}
/* localdecomp:end func_L39_005D1AB8 */
