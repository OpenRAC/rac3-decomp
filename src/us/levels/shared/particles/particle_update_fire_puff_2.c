#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_004629D8 */
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);

/* Per-frame update of a fading particle: steps its fade value, frees it with particle_free when the
 * fade runs out or timer_tick_short expires, else flips the fade direction at 0.22, moves it up and
 * sets its alpha, frame and size. */
void particle_update_sinking_flicker_us(Particle *particle)
{
    SinkingFlickerData *data = &particle->data.sinking_flicker;
    f32 f;
    f32 y;

    f = data->alpha + data->alpha_step * 0.0130000003f;
    data->alpha = f;
    if (f <= 0.0f || timer_tick_short_us(&particle->timer) != 0) {
        particle_free_us(particle);
    } else {
        f = data->alpha;
        if (0.22f <= f) {
            y = data->alpha_step;
            y = -y;
            data->alpha_step = y;
            data->alpha = f + y * 0.0130000003f;
        }
        particle->size = particle->size + 8190.0f;
        particle->color = (particle->color & 0xFFFFFFu) | ((s32)(data->alpha * 255.0f) << 24);
        data->spin_phase = data->spin_phase + 0.0120000001f;
        if (data->spin_phase > 1.0f)
            data->spin_phase = data->spin_phase - 1.0f;
        particle->spin = (u8)(data->spin_phase * 255.0f);
        particle->position.z = particle->position.z - 0.02f;
    }
}
/* localdecomp:end func_L01_004629D8 */
