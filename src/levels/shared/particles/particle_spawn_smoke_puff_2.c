#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C5FC8 */
extern Particle *part_alloc(s32);
extern s32 mp_rand();
extern u8 *smoke_puff_textures_mp[];
/* Spawns a type 4 particle at a position with a second vector (probably its velocity), color and
   lifetime; the last argument picks blend 0x48 over 0x44. Returns the particle, or 0 if none is
   free. */
Particle *particle_spawn_smoke_puff_mp(vu0_v4 *position, vu0_v4 *velocity, s32 color, s32 d, s32 life, s32 f, s32 g, s32 additive) {
    Particle *particle = part_alloc(4);
    SmokePuffData *data;
    if (particle != 0) {
        particle->position = *position;
        particle->draw_range = 0xA4;
        particle->color = color;
        particle->blend = additive ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = smoke_puff_textures_mp[0][0];
        particle->spin = mp_rand();
        data = &particle->data.smoke_puff;
        particle->size = 0;
        particle->position = *position;
        particle->data.smoke_puff.velocity = *velocity;
        particle->timer = life;
        data->total_life = life;
        data->start_color = color;
        data->end_color = d;
        data->size_growth = g;
        data->base_size = f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C5FC8 */
