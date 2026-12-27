#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_U_L01_0046ACD0 */

extern f32 vec_length_xy_us(void *);
extern s32 timer_tick_short_us(s16 *);
extern s32 decrement_packed_countdown(s32 *, s32);
extern void particle_free_us(void *);

/* Update of particle type 0x4B: rolls and moves it under gravity with sideways drag. While its
   timer runs the size changes, with a floor of 15000; afterwards it fades out and is freed. */
void particle_gravity_drag_update_us(Particle *particle) {
    GravityDragData *data = &particle->data.gravity_drag;
    f32 len;
    f32 scale;
    f32 t;
    particle->spin += data->spin;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z = data->velocity.z - 0.003f;
    len = vec_length_xy_us(&data->velocity);
    scale = (len * 0.97f) / len;
    data->velocity.x = data->velocity.x * scale;
    data->velocity.y = data->velocity.y * scale;
    if (timer_tick_short_us(&particle->timer) == 0) {
        t = particle->size + (data->half_growth + data->half_growth);
        particle->size = t;
        if (t < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else if (decrement_packed_countdown(particle->rgba, data->fade_step) != 0) {
        particle->size = 0;
        particle_free_us(particle);
    }
}
/* localdecomp:end func_U_L01_0046ACD0 */
