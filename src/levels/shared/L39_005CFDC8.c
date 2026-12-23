#include "common.h"

/* localdecomp:start func_L39_005CFDC8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_005CFDC8;

typedef struct {
    f32 x, y, z;
} V3_005CFDC8;

typedef struct {
    u8 pad0[0x10];
    V4_005CFDC8 pos;
} T_005CFDC8;

typedef struct {
    f32 end_size;
    f32 start_size;
    s16 total_life;
    u8 spin;
    u8 max_alpha;
    V3_005CFDC8 velocity;
    T_005CFDC8 *target;
} Sub_005CFDC8;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    V4_005CFDC8 pos;
    Sub_005CFDC8 sub;
} O_005CFDC8;

extern void func_L39_005FFB48(void *, void *);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CB00(void *);
extern void func_003CD250(void *);
extern f32 D_001D7E74_sda;

/* Copies a 3-float vector into a 4-float one and sets w to 0. */
static __inline__ void v3to4_005CFDC8(V4_005CFDC8 *dest, V3_005CFDC8 *src) {
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
    dest->w = 0.0f;
}

__asm__(".extern D_001D7E74_sda, 4");

/* Updates a type 78 particle: grows its size and fades its alpha over its life and moves it.
   Within 2 units of its target moby (in x and y) it swirls around it and steers toward it. Frees
   it when its lifetime ends. */
void func_L39_005CFDC8(O_005CFDC8 *particle) {
    Sub_005CFDC8 *data = &particle->sub;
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
    func_L39_005FFB48(&particle->pos, &particle->pos);
    if (data->target != 0) {
        vec_sub_ab(&to_target, &data->target->pos, &particle->pos);
        if (fabs_asm(to_target.x) <= 2.0f && fabs_asm(to_target.y) <= 2.0f) {
            func_L39_005BC330(&up, &up, 0);
            func_0038CE90(&swirl, &to_target, &up);
            func_0038CF68(&swirl, &swirl, D_001D7E74_sda);
            vec_add_ab(&particle->pos, &particle->pos, &swirl);
            if (to_target.x <= 0.5f && to_target.y <= 0.5f) {
                func_0038CF68(&velocity, &to_target, 0.03f);
            } else {
                func_0038CF68(&velocity, &to_target, func_0038CEA8(&velocity));
            }
            velocity.z += 0.02f;
            {
                V3_005CFDC8 *vel = &data->velocity;
                vel->x = velocity.x;
                vel->y = velocity.y;
                vel->z = velocity.z;
            }
        }
    }
    if (func_0038CB00(&particle->life)) {
        func_003CD250(particle);
    }
}
/* localdecomp:end func_L39_005CFDC8 */
