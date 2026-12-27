#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00460C20 */

extern s32 timer_tick_us(void *);
extern void particle_free_us(void *);

/* Update for particle type 7: grows it and fades it out over its last 6 frames, then frees it. */
void particle_grow_fade_update_us(Particle *particle) {
    GrowFadeData *data = &particle->data.grow_fade;
    if (timer_tick_us(data) != 0) {
        particle_free_us(particle);
        return;
    }
    particle->size += data->size_step;
    if (particle->data.grow_fade.frames_left < 6) {
        particle->color = (particle->color & 0xFFFFFF) | (((particle->data.grow_fade.frames_left * 127) / 6) << 24);
    }
}
/* localdecomp:end func_L01_00460C20 */
