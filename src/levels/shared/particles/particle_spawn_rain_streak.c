#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_004429F0 */
#include "vu0.h"
typedef struct {
    u8 type;        /* 0x00 */
    s8 flags;       /* 0x01 */
    u8 texture;     /* 0x02 */
    u8 render;      /* 0x03 */
    u32 rgba;       /* 0x04 */
    u8 spin;        /* 0x08 */
    u8 render2;     /* 0x09 */
    s16 life;       /* 0x0A */
    u32 end_rgba;   /* 0x0C */
    vu0_v4 pos;     /* 0x10 */
    vu0_v4 end;     /* 0x20 */
    vu0_v4 vel;     /* 0x30 */
} RainStreakParticle;
extern u8 *particle_texture_lists_holostar_ratchet[];
extern RainStreakParticle *particle_alloc(s32);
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
    RainStreakParticle *particle;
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
    particle->life = type;
    particle->rgba = ((alpha >> 2) << 24) | 0x606060;
    particle->end_rgba = (alpha << 24) | 0x907070;
    particle->render2 = 100;
    particle->render = 0x44;
    particle->flags = 3;
    particle->texture = particle_texture_lists_holostar_ratchet[0][texture_index];
    particle->pos = *pos;
    vec_add_ab(&end_tmp, pos, &offset);
    end_pos = end_tmp;
    particle->end = end_pos;
    particle->pos.w = start_size;
    particle->end.w = 1.0f;
    particle->vel = *direction_ptr;
    particle->vel.w = scale;
}
/* localdecomp:end func_L13_004429F0 */
