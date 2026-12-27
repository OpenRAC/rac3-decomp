#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_005C7158 */
extern vu0_q coll_hit_point_mp_us;
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");

/* Updates a type 25 particle: moves it by its velocity, stops it and doubles its size if a line
   test hits the world, otherwise applies its pull to the velocity, and fades its color channels.
   Frees it once its alpha, lifetime or size runs out or it leaves the positive side of the world.
   */
void particle_update_stick_on_hit_mp_us(Particle *particle) {
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void gravity_up_at_mp(void *, void *, s32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(void *);
    extern s32 colour_from_floats(f32, f32, f32, f32);
    CoolingDropData *data;
    f32 *p;
    f32 a, b, c;
    s32 neg;
    f32 newpos[4] __attribute__((aligned(16)));
    f32 tmp[4] __attribute__((aligned(16)));

    if (particle != 0) {
        data = &particle->data.cooling_drop;
        a = data->red;
        b = data->green;
        c = data->blue;
        neg = 0;
        if (a < 0.0f || b < 0.0f || c < 0.0f) {
            a = -a;
            neg = 1;
            b = -b;
            c = -c;
        }
        particle->position.z = particle->position.z - data->velocity.w;
        data->alpha = data->alpha + 0.0f;
        particle->size = particle->size + -100.0f;
        vec_add_ab(newpos, &particle->position.x, &data->velocity);
        if (data->velocity.x != 0.0f || data->velocity.y != 0.0f || data->velocity.z != 0.0f) {
            p = &particle->position.x;
            if (coll_line_us(p, newpos, 6, 0, 0) != 0) {
                *(vu0_q *)&particle->position = coll_hit_point_mp_us;
                qzero(&data->velocity);
                particle->size = particle->size + particle->size;
            } else {
                s32 flag = non_flat_gravity_mp_us;
                *(vu0_q *)&particle->position = *(vu0_q *)newpos;
                if (flag != 0) {
                    gravity_up_at_mp(p, tmp, 0);
                    if (data->velocity.w != 0.0f) {
                        vec_scale_us(tmp, tmp, -data->velocity.w);
                        vec_add_ab(&data->velocity, &data->velocity, tmp);
                    } else {
                        vec_scale_us(tmp, tmp, 0.00630000001f);
                        vec_add_ab(&data->velocity, &data->velocity, tmp);
                    }
                } else {
                    f32 k = data->velocity.w;
                    if (k != 0.0f) {
                        data->velocity.z = data->velocity.z + k;
                    } else {
                        data->velocity.z = data->velocity.z + -0.00630000001f;
                    }
                }
            }
        }
        if (data->alpha <= 0.0f || timer_tick_short_us(&particle->timer) != 0 || particle->size < 0.0f || newpos[0] < 0.01f ||
            newpos[1] < 0.01f || newpos[2] < 0.01f) {
            particle_free_us(particle);
            return;
        }
        if (neg == 0) {
            a += -0.00999999978f;
            if (a < 0.0f) {
                a = 0.0f;
            }
            b += -0.0300099999f;
            if (b < 0.0f) {
                b = 0.0f;
            }
        } else {
            b += -0.00999999978f;
            if (b < 0.0f) {
                b = 0.0f;
            }
            a += -0.0300099999f;
            if (a < 0.0f) {
                a = 0.0f;
            }
        }
        c += -0.0500000007f;
        if (c < 0.0f) {
            c = 0.0f;
        }
        data->alpha = data->alpha + 0.0f;
        if (data->alpha < 0.0f) {
            data->alpha = 0.0f;
        }
        particle->color = colour_from_floats(a, b, c, data->alpha);
        if (neg > 0) {
            data->red = -a;
            data->green = -b;
            data->blue = -c;
        } else {
            data->red = a;
            data->green = b;
            data->blue = c;
        }
        particle->spin = particle->spin - 1;
    }
}
/* localdecomp:end func_L39_005C7158 */
