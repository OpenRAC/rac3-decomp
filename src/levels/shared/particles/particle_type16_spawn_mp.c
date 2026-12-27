#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_type16_spawn_mp.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C7F38 */

extern f32 frame_time_fraction_mp;
extern u8 *particle_type16_textures_mp[];
extern s32 rand_below(s32);
extern Particle *part_alloc(s32);
extern u8 mp_rand(void);

/* Spawns a type 16 particle with a position, velocity, color, lifetime, texture variant and
   size, and records a height 0.5 below the start. Returns 0 if the lifetime is 0 or none is
   free; when the frame time runs high it also skips spawns at random. */
Particle *particle_type16_spawn_mp(vu0_v4 *position, vu0_v4 *velocity, s32 color, s32 a3, s32 life, s32 variant, f32 size) {
    Particle *particle;
    FallingDropData *data;
    u8 *texture_ptr;

    if (life == 0) {
        return 0;
    }
    {
        if (0.9f < frame_time_fraction_mp) {
            if (rand_below(3) == 0) {
                return 0;
            }
        }
        if (0.95f < frame_time_fraction_mp) {
            if (rand_below(2) == 0) {
                return 0;
            }
        }
        if (1.0f < frame_time_fraction_mp) {
            /* BUG: a random number below 1 is always 0. */
            if (rand_below(1) == 0) {
                return 0;
            }
        }
    }
    particle = part_alloc(16);
    if (particle != 0) {
        particle->position = *position;
        particle->color = color;
        particle->shape = 0;
        particle->size = size;
        particle->draw_range = 68;
        particle->blend = 68;
        particle->spin = mp_rand();
        texture_ptr = particle_type16_textures_mp[0] + variant;
        if (variant == 3) {
            texture_ptr = particle_type16_textures_mp[0];
        }
        data = &particle->data.falling_drop;
        particle->texture = *texture_ptr;
        particle->timer = life;
        data->total_life = life;
        data->start_size = size;
        data->start_color = color;
        data->end_color = a3;
        data->kind = variant;
        data->velocity = *velocity;
        data->velocity.w = ((vu0_v4 *) position)->z - 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C7F38 */
