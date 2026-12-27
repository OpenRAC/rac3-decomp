#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CC9B0 */
#include "vu0.h"

extern int timer_tick_short(void *);
extern void particle_free(void *);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_scale(void *, void *, f32);

/* Updates a type 44 particle: fades its alpha over its life, moves it, accelerates it along the
   up direction, damps its velocity, and advances its roll and size. Frees it when its lifetime
   ends. */
void particle_update_damped_up_accel_mp(Particle *particle) {
    EmberData *data;
    vu0_v4 velocity;
    vu0_v4 up;
    f32 life_frac;

    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    data = &particle->data.ember;
    life_frac = (f32)particle->timer / (f32)data->total_life;
    velocity.x = data->velocity[0];
    velocity.w = 0.0f;
    particle->color = ((s32)(data->start_alpha * life_frac) << 24) | (data->rgb[2] << 16) | (data->rgb[1] << 8) | data->rgb[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    vec_add_ab(&particle->position, &particle->position, &velocity);
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) {
            vec_copy_unless_flag_mp(&particle->position, &particle->position);
        }
        particle->position.w = 2.0f;
    }
    gravity_up_at_mp(&particle->position, &up, 0);
    vec_scale(&up, &up, data->gravity);
    vec_add_ab(&velocity, &velocity, &up);
    vec_scale(&velocity, &velocity, data->drag);
    data->velocity[0] = velocity.x;
    data->velocity[1] = velocity.y;
    data->velocity[2] = velocity.z;
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L39_005CC9B0 */
