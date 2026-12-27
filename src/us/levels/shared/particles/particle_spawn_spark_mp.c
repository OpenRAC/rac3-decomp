#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C7680 */
extern u8 *particle_spark_textures_mp_us[];
extern Particle *func_003CD108_005C7680(s32);
extern s32 mp_rand_us(void);

/* Allocates an effect record of type 0x1B and fills it with the given position, vector, colour,
 * value and float. Returns the record, or 0 when none is free. */
Particle *particle_spawn_spark_mp_us(vu0_v4 *pos, vu0_v4 *vec, s32 color, s32 val, float f) {
    Particle *particle = func_003CD108_005C7680(0x1B);
    LinearFadeData *data;
    if (particle != 0) {
        particle->position = *pos;
        data = &particle->data.linear_fade;
        particle->spin = mp_rand_us();
        particle->draw_range = 0x74;
        particle->blend = 0x48;
        particle->size = f;
        particle->color = color;
        particle->shape = 0;
        particle->texture = *particle_spark_textures_mp_us[0];
        data->start_alpha = color >> 24;
        particle->data.linear_fade.velocity = *vec;
        data->frames_left = val;
        data->total_life = val;
    }
    return particle;
}
/* localdecomp:end func_L39_005C7680 */
