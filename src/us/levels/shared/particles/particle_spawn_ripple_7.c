#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_bursting_ember_update` in
 * src/levels/shared/particles/particle_spawn_ripple.c. Constants changed from PAL to NTSC-U: 50 ->
 * 60; 100 -> 120; 0.02 -> 0.0166667; 25 -> 30.
 */
#include "vu0.h"
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_004696F8 */
extern s32 D_L01_001D7F50_004696F8;
__asm__(".extern D_L01_001D7F50_004696F8, 4");
extern s32 rand_int_us(s32, s32);
extern void *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Update of particle type 0x40: moves it, applies gravity once its timer has run out, and when it
   drops below its floor height replaces it with a fire puff thrown back up, now and then a much
   bigger and faster one. */
void particle_bursting_ember_update_us(Particle *particle)
{
    BurstingEmberData *data = &particle->data.bursting_ember;
    vu0_v4 *position;

    if (timer_tick_short_us(&particle->timer)) {
        data->velocity.z -= data->gravity;
    }
    vec_add_ab(&particle->position, &particle->position, &particle->data.bursting_ember.velocity);
    position = &particle->position;
    {
        f32 height = particle->position.z;
        particle->spin += 2;
        if (height < data->floor_z) {
            if (!rand_below_us(D_L01_001D7F50_004696F8 - 1)) {
                particle->position.z = data->floor_z;
                particle->data.bursting_ember.velocity.x *= rand_range_us(1.0f, 3.5f);
                data->velocity.y *= rand_range_us(1.0f, 3.5f);
                data->velocity.z *= rand_range_us(-1.0f, -1.5f);
                particle_spawn_fire_puff_us(position, &data->velocity, particle->color, data->end_color, rand_int_us(60, 120), 0, particle->texture, particle->blend, 0, particle->size * 0.5f);
            } else {
                particle->position.z = data->floor_z;
                particle->data.bursting_ember.velocity.x += rand_range_us(-5.0f, 5.0f) * 0.0166666675f;
                data->velocity.y += rand_range_us(-5.0f, 5.0f) * 0.0166666675f;
                data->velocity.z *= rand_range_us(-0.5f, -1.0f);
                particle_spawn_fire_puff_us(position, &data->velocity, particle->color, data->end_color, rand_int_us(30, 60), 0, particle->texture, particle->blend, 0, particle->size * 0.25f);
            }
            particle_free_us(particle);
        }
    }
}
/* localdecomp:end func_L01_004696F8 */
