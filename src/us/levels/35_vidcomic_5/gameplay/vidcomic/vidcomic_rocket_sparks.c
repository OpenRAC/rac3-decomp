#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
#include "vu0.h"
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* localdecomp:start func_L35_003A37E8 */
#include "vu0.h"
extern u8 *particle_type_91_textures_vidcomic_l35_us[];

/* Emits one spark particle of the rocket's trail, yellow or cyan at random. */
void vidcomic_rocket_sparks_us(s32 moby) {
    u8 *o = (u8 *)moby;
    vu0_v4 pos;
    vu0_v4 vel;
    s32 color;
    f32 r;
    struct Particle *p;

    rand_direction_us(&pos, 0.0f, 0.25f);
    vec_add_ba(&pos, &pos, o + 0x10);
    rand_direction_us(&vel, 0.0f, 0.008333333767950535f);
    color = rand_below_us(3) ? 0xFFED74 : 0x59F9FF;
    r = rand_range_us(0.8f, 1.2f);
    p = particle_spawn_spinning_sprite(&pos, &vel, 0x46, rand_int_us(-2, 2), color | 0x50000000, color,
                          r * 210000.0f, 105000.0f, -1.0f, 0);
    if (p != 0) {
        p->texture = particle_type_91_textures_vidcomic_l35_us[0][2];
        p->blend = rand_below_us(2) ? 0x44 : 0x48;
    }
}
/* localdecomp:end func_L35_003A37E8 */
