#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `spawn_blue_burst` in
 * src/levels/03_starship_phoenix/gameplay/challenge_spawner_dust.c. Constants changed from PAL to
 * NTSC-U: 0.02 -> 0.0166667; 0.00392 -> 0.00272222.
 */
#include "vu0.h"
extern u8 *particle_texture_lists_l03_us[];
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
#include "vu0.h"
extern u8 D_L03_001D66B0_003990A0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003990A0 */
typedef BurstParticle *(*Spawn_0039A780)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);

/* -1 or 1 at random */
static __inline__ s32 rsign_0039A780(void) {
    return rand_below_us(2) ? -1 : 1;
}

/* Spawns a flash and twenty pairs of blue sparks at a point. */
void spawn_blue_burst_us(void *point) {
    BurstParticle *o;
    s32 col = 0;
    s32 i;

    o = ((Spawn_0039A780)particle_spawn_flame)(point, &D_L03_001D66B0_003990A0, 15, 0xFFFFFF, 1, 0x7F, 0x7F, 420000.0f, 210000.0f, 0.0f, 0);
    if (o != 0) {
        col = o->unk_08 + 0x20;
        o->unk_02 = *particle_texture_lists_l03_us[89];
    }
    o = ((Spawn_0039A780)particle_spawn_flame)(point, &D_L03_001D66B0_003990A0, 15, 0x802020, 1, 0x40, 0x20, 630000.0f, 630000.0f, 0.0f, 0);
    if (o != 0) {
        o->unk_02 = *particle_texture_lists_l03_us[89];
        o->unk_08 = col;
    }
    for (i = 0; i < 20; i++) {
        f32 vec[4];
        s32 id;
        f32 r;
        BurstParticle *p;

        {
            f32 s = (rand_range_us(-1.0f, 1.0f) + 4.0f) * 0.0166666675f;
            f32 x = rand_angle_us();
            f32 y = rand_angle_us();
            dir_from_angles_us(vec, s, x, y);
        }
        id = rand_int_us(-10, 10) + 30;
        r = rand_range_us(-0.4f, 0.4f) + 0.8f;
        {
            s32 sign = rsign_0039A780();

            p = ((Spawn_0039A780)particle_spawn_flame)(point, vec, id, 0x802020, sign, 0x40, 0x20, r * 210000.0f, r * 210000.0f, 0.00272222236f, 0);
            if (p != 0) {
                col = p->unk_08 + 0x20;
                p->unk_02 = *particle_texture_lists_l03_us[89];
            }
        }
        {
            s32 sign = rsign_0039A780();

            p = ((Spawn_0039A780)particle_spawn_flame)(point, vec, id, 0xF7F7F7, sign, 0x30, 0x30, r * 0.6f * 210000.0f, r * 0.6f * 210000.0f, 0.00272222236f, 0);
            if (p != 0) {
                p->unk_02 = *particle_texture_lists_l03_us[89];
                p->unk_08 = col;
            }
        }
    }
}
/* localdecomp:end func_L03_003990A0 */
