#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0045FE28 */
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);
extern u8 *particle_fading_anim_textures_us[];

/* Fades a particle by its timer: sets the alpha byte of its colour from the timer and its +0x20
 * value, picks a texture byte from a table by timer, and frees it with particle_free when
 * timer_tick_short expires. */
void particle_update_fading_anim_us(Particle *particle) {
    s32 alpha = particle->timer * particle->data.fading_anim.start_alpha / 27;
    particle->color = (particle->color & 0xFFFFFFu) | (alpha << 24);
    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else {
        particle->texture = particle_fading_anim_textures_us[0][(27 - particle->timer) * 9 / 27];
    }
}
/* localdecomp:end func_L01_0045FE28 */
