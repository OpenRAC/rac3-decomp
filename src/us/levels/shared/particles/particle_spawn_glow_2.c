#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CF660 */
extern Particle *part_alloc_us(s32);
extern int mp_rand_us(void);
extern unsigned char *glow_particle_textures_mp_us[];

/* from this file's neighbour `particle_spawn_type_21_mp` (same effect-spawn shape) */
Particle *particle_spawn_glow_mp_us(vu0_v4 *a0, vu0_v4 *a1, int a2, int a3, int a4, int a5, int a6, int a7, float f, float g, int h)
{
    Particle *particle;
    FirePuffData *data;

    if (a4 == 0)
        return 0;
    particle = part_alloc_us(0x5B);
    if (particle != 0) {
        particle->position = *a0;
        particle->color = a2;
        particle->position.w = h;
        particle->draw_range = 0xA4;
        if (a7 != -1)
            particle->blend = a7;
        else
            particle->blend = 0x48;
        particle->shape = 0;
        particle->size = f;
        particle->spin = mp_rand_us();
        if (a6 == -1)
            particle->texture = (*glow_particle_textures_mp_us)[0];
        else
            particle->texture = (*glow_particle_textures_mp_us)[a6];
        particle->timer = a4;
        data = &particle->data.fire_puff;
        data->total_life = a4;
        data->start_size = f;
        data->start_color = a2;
        data->end_color = a3;
        data->sheds = a5;
        data->velocity = *a1;
        data->velocity.w = g * 0.0002777777845f;
    }
    return particle;
}
/* localdecomp:end func_L39_005CF660 */
