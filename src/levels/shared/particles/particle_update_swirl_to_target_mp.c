#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"

/* localdecomp:start func_L39_005CFDC8 */
#include "vu0.h"


extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern f32 D_001D7E74_sda;

/* Copies a 3-float vector into a 4-float one and sets w to 0. */
static __inline__ void v3to4_005CFDC8(vu0_v4 *dest, Vec3f *src) {
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
    dest->w = 0.0f;
}

__asm__(".extern D_001D7E74_sda, 4");

/* Updates a type 78 particle: grows its size and fades its alpha over its life and moves it.
   Within 2 units of its target moby (in x and y) it swirls around it and steers toward it. Frees
   it when its lifetime ends. */
void particle_update_swirl_to_target_mp(Particle *particle) {
    HomingSparkData *data = &particle->data.homing_spark;
    vu0_v4 velocity;
    vu0_v4 to_target;
    vu0_v4 swirl;
    vu0_v4 up;
    s32 life;
    s32 alpha;
    f32 t;

    particle->spin += data->spin;
    life = particle->timer;
    if (data->total_life - life < 6) {
        t = (f32)(data->total_life - life) / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * t;
        {
            u32 fade = data->start_alpha;
            s32 start = fade;
            fade >>= 1;
            alpha = start + (s32)(fade - start) * t;
        }
    } else {
        t = (f32)life / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * t;
        alpha = 0.0f + (data->start_alpha >> 1) * t;
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    v3to4_005CFDC8(&velocity, data->velocity);
    vec_add_ab(&particle->position, &particle->position, &velocity);
    vec_copy_unless_flag_mp(&particle->position, &particle->position);
    if (data->target != 0) {
        vec_sub_ab(&to_target, &data->target->position, &particle->position);
        if (fabs_asm(to_target.x) <= 2.0f && fabs_asm(to_target.y) <= 2.0f) {
            gravity_up_at_mp(&up, &up, 0);
            vec3_cross(&swirl, &to_target, &up);
            vec_set_length(&swirl, &swirl, D_001D7E74_sda);
            vec_add_ab(&particle->position, &particle->position, &swirl);
            if (to_target.x <= 0.5f && to_target.y <= 0.5f) {
                vec_set_length(&velocity, &to_target, 0.03f);
            } else {
                vec_set_length(&velocity, &to_target, vec_length(&velocity));
            }
            velocity.z += 0.02f;
            {
                Vec3f *vel = data->velocity;
                vel->x = velocity.x;
                vel->y = velocity.y;
                vel->z = velocity.z;
            }
        }
    }
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005CFDC8 */
