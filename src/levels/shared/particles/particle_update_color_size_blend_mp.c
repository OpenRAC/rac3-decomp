#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CD408 */
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 colour_lerp(s32, s32, f32);
/* Updates a type 52 particle: blends its color and size from the start values to the end values
   as its lifetime runs down, then frees it. */
void particle_update_color_size_blend_mp(Particle *particle) {
    GasCloudData *data;
    f32 life_frac;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.gas_cloud;
    life_frac = (f32)particle->timer * data->inverse_life;
    particle->color = colour_lerp(data->end_color, data->start_color, life_frac);
    particle->size = ((particle->data.gas_cloud.start_size - data->end_size) * life_frac + data->end_size) * 210000.0f;
}
/* localdecomp:end func_L39_005CD408 */
