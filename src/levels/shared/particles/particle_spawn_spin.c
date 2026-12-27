#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_00458A70 */
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern u8 *particle_spin_textures_phoenix[];

/* Spawns a type 0x30 particle at pos moving at vel, with a life in frames, size, color (it
   starts transparent) and spin. Returns it, or 0. */
Particle *particle_spawn_spin(vu0_v4 *pos, vu0_v4 *vel, s32 life, s32 spin, s32 color, f32 size) {
    Particle *particle = particle_alloc(0x30);
    if (particle != 0) {
        s32 rgb = color & 0xFFFFFF;
        ColorPulseData *data;
        particle->position = *pos;
        particle->draw_range = 0x12;
        particle->blend = 0x44;
        particle->color = rgb;
        particle->shape = 0;
        particle->texture = *particle_spin_textures_phoenix[0];
        particle->size = size * 210000.0f;
        particle->spin = rand_below(0x100);
        data = &particle->data.color_pulse;
        particle->data.color_pulse.velocity = *vel;
        data->blend_rate = 2.0f / (f32)life;
        particle->timer = life;
        data->spin = spin;
        data->start_color = rgb;
        data->middle_color = color;
    }
    return particle;
}
/* localdecomp:end func_L03_00458A70 */
