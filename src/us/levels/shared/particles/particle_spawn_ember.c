#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

extern Particle *particle_alloc(s32);
extern s32 rand_below_us(s32);

/* localdecomp:start func_L01_00466F98 */

extern u8 *particle_ember_textures_us[];

/*
 * A type 0x2C particle, an ember or spark that fades to nothing over its life, grows a set step a
 * frame, keeps drag of its velocity and falls by gravity; NTSC-U takes the per-frame rates as they
 * come (PAL scales them by 1.2 for 50 Hz).
 */
Particle *particle_spawn_ember_us(vu0_v4 *position, f32 *velocity, s32 life, s32 alpha, s32 rgb, s32 spin_step,
                                   f32 size, f32 size_step, f32 drag, f32 gravity, f32 w) {
    Particle *particle = particle_alloc(0x2C);

    if (particle != 0) {
        EmberData *data;

        particle->position = *position;
        particle->size = size;
        particle->position.w = w;
        particle->shape = 0;
        particle->color = (alpha << 24) | rgb;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->spin = rand_below_us(0xFF);
        particle->texture = *particle_ember_textures_us[0];
        particle->timer = life;
        data = &particle->data.ember;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        data->spin = spin_step;
        data->size_step = size_step;
        data->drag = drag;
        data->rgb[0] = rgb;
        data->rgb[1] = rgb >> 8;
        data->rgb[2] = rgb >> 16;
        data->total_life = life;
        data->start_alpha = alpha;
        data->gravity = gravity;
    }
    return particle;
}
/* localdecomp:end func_L01_00466F98 */
