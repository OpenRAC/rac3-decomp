#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C9A00 */
extern u8 *particle_spark_textures[];
extern Particle *part_alloc(s32);
extern s32 mp_rand(void);
/* Spawns a type 27 particle with a position, velocity, color and size; `val` is stored twice in
   its data. Returns the particle, or 0 if none is free. */
Particle *particle_spawn_spark_mp(vu0_v4 *position, vu0_v4 *velocity, s32 color, s32 val, float size) {
    Particle *particle = part_alloc(0x1B);
    LinearFadeData *data;
    if (particle != 0) {
        particle->position = *position;
        data = &particle->data.linear_fade;
        particle->spin = mp_rand();
        particle->draw_range = 0x74;
        particle->blend = 0x48;
        particle->size = size;
        particle->color = color;
        particle->shape = 0;
        particle->texture = *particle_spark_textures[0];
        data->start_alpha = color >> 24;
        particle->data.linear_fade.velocity = *velocity;
        data->frames_left = val;
        data->total_life = val;
    }
    return particle;
}
/* localdecomp:end func_L39_005C9A00 */
