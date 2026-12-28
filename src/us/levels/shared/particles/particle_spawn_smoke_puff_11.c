#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_004620A8 */
extern vu0_v4 D_L01_001E2A40_004620A8;
/* Update for particle type 14: while its phase is 0 it sits just in front of the moby it follows,
   towards the camera; afterwards it fades out and is freed. */
void particle_moby_front_glow_update_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern void vec_set_length_us(void *, void *, f32);
    MobyFrontGlowData *data = &particle->data.moby_front_glow;
    vu0_v4 delta;
    particle->spin += data->spin;
    if (data->fading_out == 0) {
        particle->position = data->moby->position;
        vec_sub_ba(&delta, &D_L01_001E2A40_004620A8, &particle->position);
        vec_set_length_us(&delta, &delta, 0.01f);
        vec_add_ab(&particle->position, &particle->position, &delta);
    } else if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else {
        particle->color = ((s32)(particle->timer * (1270.0f / 60.0f)) << 24) | 0xFFFFFF;
    }
}
/* localdecomp:end func_L01_004620A8 */
