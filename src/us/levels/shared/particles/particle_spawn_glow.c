#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_spawn_glow`. Constants changed from PAL to NTSC-U: 0.0004 ->
 * 0.000277778.
 */
extern Particle *particle_alloc(int);
extern int random_next_us(void);
extern u8 *glow_particle_textures_us[];
__asm__(".extern D_L01_00221284, 16");

/* localdecomp:start func_L01_0046D1D0 */
Particle *particle_spawn_glow_us(vu0_v4 *pos, vu0_v4 *vec, int type, int value,
                                 int count, int extra, int index, int color, int frame,
                                 float duration, float scale)
{
    Particle *particle;
    FirePuffData *data;

    if (!count) {
        return 0;
    }
    particle = particle_alloc(0x5b);
    if (particle) {
        particle->position = *pos;
        particle->position.w = (float)frame;
        particle->color = type;
        particle->draw_range = 0xa4;
        if (color != -1) {
            particle->blend = color;
        } else {
            particle->blend = 0x48;
        }
        particle->shape = 0;
        particle->size = duration;
        particle->spin = random_next_us();
        if (index == -1) {
            particle->texture = glow_particle_textures_us[0][0];
        } else {
            particle->texture = glow_particle_textures_us[0][index];
        }
        particle->timer = count;
        data = &particle->data.fire_puff;
        data->total_life = count;
        data->start_size = duration;
        data->start_color = type;
        data->end_color = value;
        data->sheds = extra;
        data->velocity = *vec;
        data->velocity.w = scale * 0.000277777785f;
    }
    return particle;
}
/* localdecomp:end func_L01_0046D1D0 */
