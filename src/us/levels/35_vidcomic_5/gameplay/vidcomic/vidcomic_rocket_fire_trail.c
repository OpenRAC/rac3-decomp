#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L35_003A3590 */
#include "vu0.h"


extern u8 *particle_type_127_textures_vidcomic_l35_us[];
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/*
 * Emits the rocket's fire trail: one orange or pale yellow puff behind it each call and, one time
 * in eight, a second larger one.
 */
void vidcomic_rocket_fire_trail_us(s32 moby) {
    u8 *a0 = (u8 *)moby;
    vu0_v4 pos;
    vu0_v4 vel;
    s32 col;
    s32 idx;
    f32 s;
    struct Particle *p;

    col = 0xFFE361;
    rand_direction_us(&pos, 0.0f, 0.25f);
    vec_add_ba(&pos, &pos, a0 + 0x10);
    rand_direction_us(&vel, 0.0f, 0.00833333377f);
    if (rand_below_us(3)) {
        col = 0xFFF2B3;
    }
    s = rand_range_us(0.5f, 0.7f);
    p = particle_spawn_spinning_sprite(&pos, &vel, 100, rand_int_us(-2, 2), col | 0x7F000000, col & 0xFFFFFF, s * 210000.0f,
                          42000.0f, rand_range_us(0.25f, 3.0f), 0);
    idx = rand_int_us(1, 3);
    if (p != 0) {
        p->texture = particle_type_127_textures_vidcomic_l35_us[0][idx];
        p->blend = rand_below_us(2) ? 0x44 : 0x48;
    }
    if (rand_below_us(8) == 0) {
        col = 0xFFE361;
        if (rand_below_us(3)) {
            col = 0xFFF2B3;
        }
        s = s + s;
        p = particle_spawn_spinning_sprite(&pos, &vel, 0x96, rand_int_us(0, 1), col | 0x20000000, col & 0xFFFFFF, s * 210000.0f,
                              (s - 0.1f) * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p->texture = particle_type_127_textures_vidcomic_l35_us[0][idx];
            p->blend = rand_below_us(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L35_003A3590 */
