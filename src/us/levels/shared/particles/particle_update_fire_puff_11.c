#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "structs/particle.h"
/* localdecomp:start func_U_L01_004642F0 */
#include "vu0.h"
/*
 * Update of a fire puff particle: fades it in, then out more slowly, while it grows, spins and
 * moves. Frees it when it is almost clear or its timer ends.
 */
void particle_update_fire_puff_11_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    WarmSparkData *data = &particle->data.warm_spark;
    if (data->alpha_step > 0.0f) {
        data->alpha += data->alpha_step * 0.00700000022f;
    } else if (data->alpha > 0.03f) {
        data->alpha += data->alpha_step * 0.00700000022f;
    } else {
        data->alpha += data->alpha_step * 0.00700000022f * 0.2f;
        particle->size += 5460.0f;
    }
    if (data->alpha <= 0.024399999529123306f || timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else {
        if (data->alpha >= 0.12f) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step * 0.00700000022f;
        }
        particle->size += 5460.0f;
        particle->color = (particle->color & 0xFFFFFFu) | ((s32)(data->alpha * 255.0f) << 24);
        data->spin_phase += 0.00200000009f;
        if (data->spin_phase > 1.0f) {
            data->spin_phase -= 1.0f;
        }
        particle->spin = (s32)(data->spin_phase * 255.0f);
        vec_add_ba(&particle->position, &particle->position, &data->velocity.x);
    }
}
/* localdecomp:end func_U_L01_004642F0 */
