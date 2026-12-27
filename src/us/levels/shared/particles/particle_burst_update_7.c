#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* declared by `particle_glow_update` in L01_00470A28.c, which this file was cut from */
extern void vec_scale_us(void *, void *, f32);
extern void func_L01_004C6EC8_0046F008(void *, void *);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);

extern int timer_tick_short_us(s16 *);
typedef struct {
    f32 x, y, z;
    f32 unk_0C;
    f32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 pad16[6];
    void (*fn)(void);
} GeSub;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    f32 unk_0C;
    vu0_q unk_10;
    GeSub sub;
} GeSpr;
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 float_squared(f32);

/* localdecomp:start func_L01_0046F008 */


/* Update of particle type 0x6B: first changes color and size while its speed goes from the start
   to the end value, then fades out over 20 frames. It moves along its velocity until it has gone
   its full distance. */
void particle_ranged_ember_smoke_update_us(Particle *particle) {
    RangedEmberData *data;
    vu0_v4 v;
    vu0_v4 tmp;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fd;
    f32 t;
    f32 f;
    f32 s;

    data = &particle->data.ranged_ember;
    v.x = data->velocity[0];
    fa = (f32)data->start_speed * 0.0078125f;
    v.w = 0.0f;
    fc = (f32)data->end_speed * 0.0078125f;
    fb = (f32)data->max_distance * 0.0078125f;
    fd = (f32)data->travelled * 0.0078125f;
    v.y = data->velocity[1];
    v.z = data->velocity[2];
    func_L01_004C6EC8_0046F008(&particle->position, &particle->position);
    t = 1.0f - (f32)particle->timer / (f32)data->total_life;
    if ((data->flags & 1) == 0) {
        particle->color = colour_lerp_us(0x103080, data->end_color, t) | (data->alpha << 24);
        s = fa + (fc - fa) * t;
        particle->size = data->start_size + (data->end_size - data->start_size) * t;
    } else {
        f = float_squared(t);
        s = fc;
        particle->color = data->end_color | ((s32)((f32)data->alpha - (f32)data->alpha * f) << 24);
    }
    if ((data->flags & 2) == 0) {
        vec_scale_us(&tmp, &v, s);
        fd = fd + s;
        vec_add_ab(&particle->position, &particle->position, &tmp);
        if (fd <= fb) {
            data->travelled = (s32)(fd * 128.0f);
        } else {
            data->flags = data->flags | 2;
            vec_scale_us(&tmp, &v, fb - fd);
            vec_add_ab(&particle->position, &tmp, &particle->position);
        }
    }
    particle->spin = particle->spin + data->spin;
    if (timer_tick_short_us(&particle->timer) != 0) {
        if ((data->flags & 1) == 0) {
            data->flags = data->flags | 1;
            data->total_life = 20;
            particle->timer = 20;
        } else {
            particle_free_us(particle);
        }
    }
}
/* localdecomp:end func_L01_0046F008 */
