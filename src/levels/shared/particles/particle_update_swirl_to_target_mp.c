#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005CFDC8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_005CFDC8;

typedef struct {
    f32 x, y, z;
} SwirlVelocity;

typedef struct {
    u8 pad0[0x10];
    V4_005CFDC8 pos;
} SwirlTargetMoby;

typedef struct {
    f32 end_size;
    f32 start_size;
    s16 total_life;
    u8 spin;
    u8 max_alpha;
    SwirlVelocity velocity;
    SwirlTargetMoby *target;
} SwirlParticleData;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    V4_005CFDC8 pos;
    SwirlParticleData sub;
} SwirlParticle;

extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern f32 D_001D7E74_sda;

/* Copies a 3-float vector into a 4-float one and sets w to 0. */
static __inline__ void v3to4_005CFDC8(V4_005CFDC8 *dest, SwirlVelocity *src) {
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
    dest->w = 0.0f;
}

__asm__(".extern D_001D7E74_sda, 4");

/* Updates a type 78 particle: grows its size and fades its alpha over its life and moves it.
   Within 2 units of its target moby (in x and y) it swirls around it and steers toward it. Frees
   it when its lifetime ends. */
void particle_update_swirl_to_target_mp(SwirlParticle *particle) {
    SwirlParticleData *data = &particle->sub;
    V4_005CFDC8 velocity;
    V4_005CFDC8 to_target;
    V4_005CFDC8 swirl;
    V4_005CFDC8 up;
    s32 life;
    s32 alpha;
    f32 t;

    particle->roll += data->spin;
    life = particle->life;
    if (data->total_life - life < 6) {
        t = (f32)(data->total_life - life) / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * t;
        {
            u32 fade = data->max_alpha;
            s32 start = fade;
            fade >>= 1;
            alpha = start + (s32)(fade - start) * t;
        }
    } else {
        t = (f32)life / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * t;
        alpha = 0.0f + (data->max_alpha >> 1) * t;
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    v3to4_005CFDC8(&velocity, &data->velocity);
    vec_add_ab(&particle->pos, &particle->pos, &velocity);
    vec_copy_unless_flag_mp(&particle->pos, &particle->pos);
    if (data->target != 0) {
        vec_sub_ab(&to_target, &data->target->pos, &particle->pos);
        if (fabs_asm(to_target.x) <= 2.0f && fabs_asm(to_target.y) <= 2.0f) {
            gravity_up_at_mp(&up, &up, 0);
            vec3_cross(&swirl, &to_target, &up);
            vec_set_length(&swirl, &swirl, D_001D7E74_sda);
            vec_add_ab(&particle->pos, &particle->pos, &swirl);
            if (to_target.x <= 0.5f && to_target.y <= 0.5f) {
                vec_set_length(&velocity, &to_target, 0.03f);
            } else {
                vec_set_length(&velocity, &to_target, vec_length(&velocity));
            }
            velocity.z += 0.02f;
            {
                SwirlVelocity *vel = &data->velocity;
                vel->x = velocity.x;
                vel->y = velocity.y;
                vel->z = velocity.z;
            }
        }
    }
    if (timer_tick_short(&particle->life)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005CFDC8 */
