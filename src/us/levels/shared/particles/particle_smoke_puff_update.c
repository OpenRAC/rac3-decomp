#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_smoke_puff_update` in
 * src/levels/shared/particles/particle_spawn_smoke_puff.c: drag factor 0.98 (PAL 0.976).
 */
/* localdecomp:start func_L01_00460418 */
extern vu0_v4 D_L01_001D7EA0_00460418 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EA0_00460418, 0");
/* Update for the smoke puff (type 4): grows it, damps and applies its drift plus a constant
   offset, spins it and blends its color over its life, then frees it. */
void particle_smoke_puff_update_us(Particle *particle) {
    extern void vec_scale_us(void *, void *, f32);
    extern s32 func_L01_00444338_00460418(s32, s32, f32);
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    SmokePuffData *data = &particle->data.smoke_puff;
    vu0_v4 position;
    particle->size = (data->size_growth * (data->total_life - particle->timer) / data->total_life + data->base_size) * 1000.0f;
    vec_scale_us(&data->velocity, &data->velocity, 0.98f);
    vec_add_ba(&particle->position, &particle->position, &data->velocity);
    {
        vu0_q a, b;
        __asm__("lqc2 %1, %4\n\tlqc2 %0, %5\n\tvadd.xyz %1, %1, %0\n\tsqc2 %1, %2\n\tsqc2 %1, %3"
                : "=&j"(a), "=&j"(b), "=m"(particle->position), "=m"(position)
                : "m"(particle->position), "m"(D_L01_001D7EA0_00460418));
    }
    particle->spin++;
    particle->color = func_L01_00444338_00460418(data->end_color, data->start_color, (f32)particle->timer / (f32)data->total_life);
    if (timer_tick_short_us(&particle->timer)) particle_free_us(particle);
}
/* localdecomp:end func_L01_00460418 */
