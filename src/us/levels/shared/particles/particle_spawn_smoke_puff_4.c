#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_update_warm_spark` in
 * src/levels/shared/particles/particle_types_init.c: the fade-out takes 6 frames (PAL 5).
 */
/* localdecomp:start func_L01_00460D98 */
extern u8 *particle_animated_puff_textures_us[];
/* Update for particle type 8: moves and grows it, blends its color, fades it over the last 6
   frames and steps through 10 texture frames. */
void particle_animated_puff_update_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern u32 colour_lerp_us(u32, u32, f32);
    AnimatedPuffData *data = &particle->data.animated_puff;
    u32 color;
    s32 life;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else {
        particle->size += data->size_step;
        color = colour_lerp_us(data->end_color, data->start_color,
                             (f32)particle->timer / (f32)data->total_life);
        particle->color = color;
        life = particle->timer;
        if (life < 6) {
            particle->color = (color & 0xFFFFFF) | ((life * (s32)(color >> 24) / 6) << 24);
        }
        particle->texture = particle_animated_puff_textures_us[0][(data->total_life - particle->timer) * 10 / data->total_life];
    }
}
/* localdecomp:end func_L01_00460D98 */
