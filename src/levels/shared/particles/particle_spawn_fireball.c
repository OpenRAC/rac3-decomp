#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C6E90 */
#include "vu0.h"

extern f32 frame_time_fraction_mp;
extern f32 render_time_fraction_mp;
extern u8 *fireball_texture_mp[];
extern s32 rand_below_mp(s32);
extern Particle *part_alloc(s32);
extern s32 mp_rand(void);
extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
/* Spawns a type 11 particle whose velocity is `vel` plus a random offset of length `jitter`.
   Returns 0 when `life` is 0 or no particle is free; when the frame time runs high it also skips
   spawns at random, and spawns none above 1.0 of `frame_time_fraction_mp` or `render_time_fraction_mp`. */
Particle *particle_spawn_fireball_mp(vu0_v4 *pos, vu0_v4 *vel, s32 color, s32 endcolor, s32 life, s32 a,
                        s32 b, f32 size, f32 jitter, s32 c) {
    Particle *particle;
    FireballData *data;
    vu0_v4 offset;
    vu0_v4 random_dir;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < frame_time_fraction_mp || 0.85f < render_time_fraction_mp) && rand_below_mp(3) == 0) {
        return 0;
    }
    if ((0.9f < frame_time_fraction_mp || 0.9f < render_time_fraction_mp) && rand_below_mp(2) == 0) {
        return 0;
    }
    /* BUG: a random number below 1 is always 0. */
    if ((1.0f < frame_time_fraction_mp || 1.0f < render_time_fraction_mp) && rand_below_mp(1) == 0) {
        return 0;
    }
    particle = part_alloc(0xB);
    if (particle != 0) {
        particle->position = *pos;
        particle->color = color;
        particle->draw_range = 0xA4;
        particle->blend = rand_below_mp(100) < 20 ? 0x44 : 0x48;
        particle->shape = 0;
        particle->size = 0;
        particle->spin = mp_rand();
        particle->texture = *fireball_texture_mp[0];
        data = &particle->data.fireball;
        random_dir = (vu0_v4){0};
        random_dir.x = rand_range_mp(-1.0f, 1.0f);
        random_dir.y = rand_range_mp(-1.0f, 1.0f);
        random_dir.z = rand_range_mp(-1.0f, 1.0f);
        offset = random_dir;
        vec_set_length(&offset, &offset, jitter);
        vec_add_ab(&data->velocity, vel, &offset);
        data->velocity.w = jitter * 0.75f;
        particle->timer = life;
        data->total_life = life;
        data->spin = a;
        data->size = size;
        data->start_color = color;
        data->end_color = endcolor;
        data->generation = b;
        data->flags = c;
    }
    return particle;
}
/* localdecomp:end func_L39_005C6E90 */
