#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_005CC9B0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    f32 up_accel;
    u8 spin;
    u8 red;
    u8 green;
    u8 blue;
    f32 size_step;
    f32 damping;
    s16 total_life;
    s16 alpha;
} D_005CC9B0;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 b8;
    u8 pad9;
    s16 h0A;
    f32 fC;
    vu0_v4 pos;
    D_005CC9B0 d;
} P_005CC9B0;

extern int func_0038CB00(void *);
extern void func_003CD250(void *);
extern void func_L39_005FFB48(void *, void *);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);

/* Updates a type 44 particle: fades its alpha over its life, moves it, accelerates it along the
   up direction, damps its velocity, and advances its roll and size. Frees it when its lifetime
   ends. */
void func_L39_005CC9B0(P_005CC9B0 *particle) {
    D_005CC9B0 *data;
    vu0_v4 velocity;
    vu0_v4 up;
    f32 life_frac;

    if (func_0038CB00(&particle->h0A)) {
        func_003CD250(particle);
        return;
    }
    data = &particle->d;
    life_frac = (f32)particle->h0A / (f32)data->total_life;
    velocity.x = data->x;
    velocity.w = 0.0f;
    particle->color = ((s32)(data->alpha * life_frac) << 24) | (data->blue << 16) | (data->green << 8) | data->red;
    velocity.y = data->y;
    velocity.z = data->z;
    vec_add_ab(&particle->pos, &particle->pos, &velocity);
    if (particle->pos.w != 0.0f) {
        if (particle->pos.w == 2.0f) {
            func_L39_005FFB48(&particle->pos, &particle->pos);
        }
        particle->pos.w = 2.0f;
    }
    func_L39_005BC330(&particle->pos, &up, 0);
    func_0038CE20(&up, &up, data->up_accel);
    vec_add_ab(&velocity, &velocity, &up);
    func_0038CE20(&velocity, &velocity, data->damping);
    data->x = velocity.x;
    data->y = velocity.y;
    data->z = velocity.z;
    particle->b8 += data->spin;
    particle->fC += data->size_step;
}
/* localdecomp:end func_L39_005CC9B0 */
