#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_004437E8 */

extern u8 *fading_sprite_particle_textures[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);

/* Spawns a type 0x7D sprite particle whose size goes from size to end over its life, with a
   start and an end color and a random spin. Returns it, or 0. */
Particle *particle_spawn_fading_sprite(vu0_v4 *position, s32 color, s32 end_color, s32 life, f32 size, f32 end_size) {
    Particle *particle = particle_alloc(0x7D);
    FadingSpriteData *data;

    if (particle != 0) {
        particle->position = *position;
        particle->color = color;
        data = &particle->data.fading_sprite;
        particle->draw_range = 0x44;
        particle->shape = 0;
        particle->blend = 0x44;
        particle->texture = *fading_sprite_particle_textures[0];
        particle->timer = life;
        particle->size = size * 210000.0f;
        particle->spin = rand_below(0xFF);
        data->start_color = color;
        data->end_color = end_color;
        data->size_step = (end_size - size) / (f32)life * 210000.0f;
        data->inverse_life = 1.0f / (f32)life;
    }
    return particle;
}
/* localdecomp:end func_L30_004437E8 */
