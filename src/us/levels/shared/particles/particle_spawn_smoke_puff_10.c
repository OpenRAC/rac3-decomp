#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00461F70 */
extern s32 timer_tick_short_us(void *);
extern void particle_free_us(void *);

/* Per-frame update of a particle: advances its spin, size and scale, and fades its alpha in over 10
 * frames, then out over 30; frees it with particle_free at the end of the fade-out. */
void particle_dust_update_us(Particle *particle) {
    DustData *data = &particle->data.dust;

    particle->spin += data->spin;
    particle->position.z += data->rise_speed;
    particle->size *= data->growth;
    if (data->fading_out == 0) {
        if (timer_tick_short_us(&particle->timer) != 0) {
            data->fading_out = 1;
            particle->timer = 0x1E;
            particle->color = data->rgb | 0x7F000000;
        } else {
            particle->color = (((s32)((f32)(10 - particle->timer) * 9.6f) + 0x20) << 24) | data->rgb;
        }
    } else {
        if (timer_tick_short_us(&particle->timer) != 0) {
            particle_free_us(particle);
            return;
        }
        particle->color = ((s32)((f32) particle->timer * (254.0f / 60.0f)) << 24) | data->rgb;
    }
}
/* localdecomp:end func_L01_00461F70 */
