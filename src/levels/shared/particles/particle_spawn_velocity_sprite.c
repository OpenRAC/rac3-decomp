#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_velocity_sprite.h"
#include "structs/particle.h"

/* localdecomp:start func_L04_00477498 */
extern Particle *particle_alloc(int);
extern int random_next(void);
extern unsigned char *particle_type_1b_textures_marcadia[];

/* Spawns a particle of type 0x1B at pos with velocity dir, the given color and size, and a3
   stored twice (probably its lifetime). Returns the particle, or 0 if none is free. */
Particle *particle_spawn_velocity_sprite(vu0_v4 *pos, vu0_v4 *dir, int color, int duration, float size)
{
    Particle *particle;
    LinearFadeData *data;

    particle = particle_alloc(0x1B);
    if (particle != 0) {
        particle->position = *pos;
        data = &particle->data.linear_fade;
        particle->spin = random_next();
        particle->draw_range = 0x74;
        particle->blend = 0x48;
        particle->size = size;
        particle->color = color;
        particle->shape = 0;
        particle->texture = **particle_type_1b_textures_marcadia;
        data->start_alpha = color >> 24;
        data->velocity = *dir;
        data->frames_left = duration;
        data->total_life = duration;
    }
    return particle;
}
/* localdecomp:end func_L04_00477498 */
