#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L13_004429F0 */
#include "vu0.h"
extern u8 *particle_texture_lists_holostar_ratchet[];
extern Particle *particle_alloc(s32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
/* Spawns one particle of system 0 at pos, heading along vel. type 0, 1 or 2 picks how far it
   travels, how opaque it is and its texture. */
void particle_spawn_rain_streak(vu0_v4 *pos, s32 type, vu0_v4 *vel, f32 scale) {
    vu0_v4 direction;
    vu0_v4 *direction_ptr;
    vu0_v4 offset;
    vu0_v4 end_pos;
    vu0_v4 end_tmp;
    Particle *particle;
    s32 alpha;
    s32 texture_index;
    f32 start_size;
    f32 travel;
    direction_ptr = &direction;
    direction = *vel;
    particle = particle_alloc(0);
    if (particle == 0) {
        return;
    }
    alpha = 0;
    start_size = 0.0f;
    travel = start_size;
    texture_index = type;
    switch (type) {
    case 0:
        alpha = 0x14;
        start_size = 0.015f;
        travel = rand_range(0.01f, 1.0f);
        break;
    case 1:
        alpha = 0xD;
        start_size = 0.5f;
        travel = rand_range(1.0f, 5.0f);
        break;
    case 2:
        alpha = 0xD;
        texture_index = 1;
        start_size = 1.0f;
        travel = rand_range(20.0f, 30.0f);
        break;
    }
    offset = *direction_ptr;
    vec_set_length(&offset, &offset, travel);
    particle->timer = type;
    particle->color = ((alpha >> 2) << 24) | 0x606060;
    particle->tail_color = (alpha << 24) | 0x907070;
    particle->draw_range = 100;
    particle->blend = 0x44;
    particle->shape = 3;
    particle->texture = particle_texture_lists_holostar_ratchet[0][texture_index];
    particle->position = *pos;
    vec_add_ab(&end_tmp, pos, &offset);
    end_pos = end_tmp;
    particle->data.falling_streak.tail = end_pos;
    particle->position.w = start_size;
    particle->data.falling_streak.tail.w = 1.0f;
    particle->data.falling_streak.velocity = *direction_ptr;
    particle->data.falling_streak.velocity.w = scale;
}
/* localdecomp:end func_L13_004429F0 */
