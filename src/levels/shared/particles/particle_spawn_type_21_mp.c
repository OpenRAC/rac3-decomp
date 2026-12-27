#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_spawn_type_21_mp.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C8990 */
extern Particle *part_alloc(int);
extern int mp_rand(void);
extern unsigned char *particle_type_21_texture_mp[];

/* Spawns a type 21 particle with a position, velocity, color, lifetime and size. Returns the
   particle, or 0 if the lifetime is 0 or none is free. */
Particle *particle_spawn_type_21_mp(vu0_v4 *position, vu0_v4 *velocity, int color, int a3, int life, int a5, float size)
{
    Particle *particle;
    FirePuffData *data;

    if (life == 0)
        return 0;
    particle = part_alloc(0x15);
    if (particle != 0) {
        particle->position = *position;
        particle->color = color;
        particle->shape = 0;
        particle->size = size;
        particle->draw_range = 0xA4;
        particle->blend = 0x48;
        particle->spin = mp_rand();
        data = &particle->data.fire_puff;
        particle->texture = **particle_type_21_texture_mp;
        particle->timer = life;
        data->total_life = life;
        data->start_size = size;
        data->start_color = color;
        data->end_color = a3;
        data->sheds = a5;
        data->velocity = *velocity;
    }
    return particle;
}
/* localdecomp:end func_L39_005C8990 */
