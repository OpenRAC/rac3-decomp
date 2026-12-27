#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0046FE70 */

extern u8 *ray_particle_textures_us[];
/* func_L01_004618E0, under an alias: a later block declares it with its own particle type */
extern Particle *func_L01_0045E438_0046FE70(s32 type);

/*
 * A type 0x6F particle, a ray from head to tail for life frames: white at 0x64 at scale 1, else
 * blue (0x20, 0x20, 0xFF), added, half width scale x 0.013.
 */
Particle *particle_spawn_ray_us(vu0_v4 *head, vu0_v4 *tail, s32 life, f32 scale) {
    Particle *particle = func_L01_0045E438_0046FE70(0x6F);

    if (particle != 0) {
        if (scale != 1.0f) particle->color = 0x64FF2020;
        else particle->color = 0x64FFFFFF;
        particle->tail_color = particle->color;
        particle->draw_range = 0x22;
        particle->blend = 0x48;
        particle->shape = 3;
        particle->texture = *ray_particle_textures_us[0];
        particle->data.ray.velocity = *tail;
        particle->data.ray.velocity.w = scale;
        particle->position = *head;
        particle->timer = life;
        particle->position.w = scale * 0.013f;
        particle->data.ray.drag = 1.0f;
        particle->spin = particle->timer - 15;
    }
    return particle;
}
/* localdecomp:end func_L01_0046FE70 */
