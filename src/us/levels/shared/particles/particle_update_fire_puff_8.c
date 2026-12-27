#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_update_fading_puff` in
 * src/levels/shared/particles/particle_update_fire_puff.c. Constants changed from PAL to NTSC-U:
 * 0.012 -> 0.01; 0.976 -> 0.98.
 */
#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);
#include "structs/hero.h"

/* localdecomp:start func_L01_004659C0 */
void particle_update_fading_puff_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern void vec_scale_us(void *, void *, f32);
    FadingSmokeData *data = &particle->data.fading_smoke;
    if (timer_tick_short_us(&particle->timer)) goto destroy;
    particle->size += data->size_step;
    particle->spin++;
    data->alpha -= 0.00999999978f;
    data->alpha = data->alpha < 0.0f ? 0.0f : data->alpha;
    particle->color &= 0xFFFFFF;
    particle->color |= (s32)(data->alpha * 255.0f) << 24;
    if (data->alpha <= 0.0f) {
destroy:
        particle_free_us(particle);
    } else {
        vec_add_ab(&particle->position, &particle->position, &particle->data.fading_smoke.velocity);
        vec_scale_us(&data->velocity, &data->velocity, 0.980000019f);
    }
}
/* localdecomp:end func_L01_004659C0 */
