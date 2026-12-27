#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* NTSC-U version of `particle_spawn_fireball_mp`: calls `mp_rand_us`, NTSC-U data addresses. */
/* localdecomp:start func_L39_005C4B80 */
#include "vu0.h"

extern f32 frame_time_fraction_mp_us;
extern f32 render_time_fraction_mp_us;
extern u8 *fireball_texture_mp_us[];
extern s32 rand_below_mp_us(s32);
extern Particle *part_alloc_us(s32);
extern s32 mp_rand_us(void);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
Particle *particle_spawn_fireball_mp_us(vu0_v4 *pos, vu0_v4 *vel, s32 color, s32 endcolor, s32 life, s32 a,
                        s32 b, f32 size, f32 jitter, s32 c) {
    Particle *particle;
    FireballData *data;
    vu0_v4 u;
    vu0_v4 t;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < frame_time_fraction_mp_us || 0.85f < render_time_fraction_mp_us) && rand_below_mp_us(3) == 0) {
        return 0;
    }
    if ((0.9f < frame_time_fraction_mp_us || 0.9f < render_time_fraction_mp_us) && rand_below_mp_us(2) == 0) {
        return 0;
    }
    /* BUG: a random number below 1 is always 0. */
    if ((1.0f < frame_time_fraction_mp_us || 1.0f < render_time_fraction_mp_us) && rand_below_mp_us(1) == 0) {
        return 0;
    }
    particle = part_alloc_us(0xB);
    if (particle != 0) {
        particle->position = *pos;
        particle->color = color;
        particle->draw_range = 0xA4;
        particle->blend = rand_below_mp_us(100) < 20 ? 0x44 : 0x48;
        particle->shape = 0;
        particle->size = 0;
        particle->spin = mp_rand_us();
        particle->texture = *fireball_texture_mp_us[0];
        data = &particle->data.fireball;
        t = (vu0_v4){0};
        t.x = rand_range_mp_us(-1.0f, 1.0f);
        t.y = rand_range_mp_us(-1.0f, 1.0f);
        t.z = rand_range_mp_us(-1.0f, 1.0f);
        u = t;
        vec_set_length_us(&u, &u, jitter);
        vec_add_ab(&data->velocity, vel, &u);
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
/* localdecomp:end func_L39_005C4B80 */
