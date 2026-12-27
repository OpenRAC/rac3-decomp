#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_spawn_spark` in
 * src/levels/shared/particles/particle_update_fire_puff.c. Constants changed from PAL to NTSC-U:
 * 67 -> 80.
 */
extern Particle *particle_alloc(s32);

/* localdecomp:start func_L01_00463938 */

extern u8 *particle_spark_textures_us[];
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
extern f32 func_003824E0_00463938(f32 low, f32 high);

/*
 * A type 0x19 particle, a drop or spark at position moving at velocity that falls by gravity,
 * shrinks and stops where it meets the world: white at alpha 0.6 going to red, or to green if
 * green is set; a negative size is a random 5000-30000.
 */
void particle_spawn_spark_us(vu0_v4 *position, vu0_v4 *velocity, s32 green, f32 size, f32 gravity) {
    Particle *particle = particle_alloc(0x19);

    if (particle != 0) {
        CoolingDropData *data;

        particle->position = *position;
        data = &particle->data.cooling_drop;
        if (!green) {
            particle->color = colour_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            data->red = 1.0f;
            data->green = 1.0f;
            data->blue = 1.0f;
        } else {
            particle->color = colour_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            data->red = -1.0f;
            data->green = -1.0f;
            data->blue = -1.0f;
        }
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->shape = 0;
        if (size < 0.0f) particle->size = func_003824E0_00463938(5000.0f, 30000.0f);
        else particle->size = size;
        particle->spin = 0;
        particle->texture = *particle_spark_textures_us[0];
        data->alpha = 0.6f;
        particle->timer = 0x50;
        data->velocity = *velocity;
        data->velocity.w = gravity;
    }
}
/* localdecomp:end func_L01_00463938 */
