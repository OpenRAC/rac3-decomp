#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short_us(s16 *);
extern int timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_0046EC60 */
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 quad_ease_out(f32);
extern f32 float_squared(f32);

/* Update of particle type 0x6A: in its first phase it changes color and grows while its movement
   eases out; when that timer ends it gets 20 more frames to fade out, then it is freed. */
void particle_ember_smoke_update_us(Particle *particle)
{
    EmberSmokeData *data = &particle->data.ember_smoke;
    vu0_v4 a;
    vu0_v4 b;
    f32 t;
    f32 k;

    b.w = 0.0f;
    b.x = particle->data.ember_smoke.velocity[0];
    b.y = data->velocity[1];
    b.z = data->velocity[2];
    vec_copy_unless_flag(&particle->position, &particle->position);
    t = (f32)particle->timer / (f32)data->total_life;
    k = 1.0f - t;
    if (data->fading_out == 0) {
        particle->color = colour_lerp_us(0x103080, data->end_color, k) | (data->alpha << 24);
        particle->size = data->start_size + (data->end_size - data->start_size) * k;
        vec_scale_us(&a, &b, data->speed_scale * quad_ease_out(k));
    } else {
        f32 x = float_squared(k);
        f32 al = (f32)data->alpha;
        particle->color = data->end_color | ((s32)(al - al * x) << 24);
        vec_scale_us(&a, &b, data->speed_scale);
    }
    vec_add_ba(&particle->position, &a, &particle->position);
    particle->spin = particle->spin + data->spin;
    if (timer_tick_short_us(&particle->timer) != 0) {
        if (data->fading_out == 0) {
            data->fading_out = 1;
            data->total_life = 0x14;
            particle->timer = 0x14;
        } else {
            particle_free_us(particle);
        }
    }
}
/* localdecomp:end func_L01_0046EC60 */
