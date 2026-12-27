#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C8CA8 */
/* from rac2-decomp's func_002BDBC0 */
extern Particle *part_alloc(s32);
extern s32 mp_rand(void);
extern u8 *particle_type_22_textures_mp[];

/* Spawns a type 22 particle that starts at a fifth of `size` and is given the per-frame step
   that grows it to `size` over `frames` frames. */
void particle_spawn_growing_mp(vu0_v4 *pos, vu0_v4 *velocity, s32 color, s32 flags, s32 frames, f32 size) {
    Particle *particle;
    GrowingPuffData *data;
    f32 size_gain;

    particle = part_alloc(0x16);
    if (particle != 0) {
        particle->color = color;
        particle->size = size * 0.2f;
        particle->shape = 0;
        particle->draw_range = 0x74;
        particle->blend = 0x44;
        particle->spin = mp_rand();
        data = &particle->data.growing_puff;
        particle->texture = *particle_type_22_textures_mp[0];
        particle->timer = frames;
        data->total_life = frames;
        size_gain = size - particle->size;
        data->start_color = color;
        data->end_color = flags;
        data->size_step = size_gain / (f32)frames;
        data->velocity = *velocity;
        particle->position = *pos;
        data->velocity.w = 0.00049600005f;
    }
}
/* localdecomp:end func_L39_005C8CA8 */
