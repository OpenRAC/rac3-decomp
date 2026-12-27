#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_00460518 */
extern s32 timer_tick_us(void *);
extern void particle_free_us(Particle *);
extern void vec_copy_unless_flag(void *, void *);

/* Updates a particle: frees it when its timer runs out, otherwise moves it, advances a float field,
 * and fades its alpha over the last 6 frames. */
void particle_grow_fade_platform_update_us(Particle *particle) {
    s32 life;
    GrowFadeData *data = &particle->data.grow_fade;

    if (timer_tick_us(data) != 0) {
        particle_free_us(particle);
        return;
    }
    vec_copy_unless_flag(&particle->position, &particle->position);
    life = particle->data.grow_fade.frames_left;
    particle->size = particle->size + data->size_step;
    if (life < 6) {
        particle->color = (particle->color & 0xFFFFFF) | (((life * 127) / 6) << 24);
    }
}
/* localdecomp:end func_L01_00460518 */
