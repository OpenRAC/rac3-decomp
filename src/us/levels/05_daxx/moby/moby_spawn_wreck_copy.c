#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `breakable_wreck_1e42_destroy`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 0.04 -> 0.0333333; 0.1 -> 0.0833333.
 */
#include "vu0.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L05_003D8EC0 */
extern f32 D_L05_001DF190_003D8EC0;
__asm__(".extern D_L05_001DF190_003D8EC0, 4");
extern f32 D_L05_001DF194;
__asm__(".extern D_L05_001DF194, 4");
extern u8 D_L05_001D66B0_003D8EC0[8];
__asm__(".extern D_L05_001D66B0_003D8EC0, 16");
extern void vec_scale_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, f32, s32, s32, f32, f32, f32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Destroys a crate-like moby: plays a sound, spawns `crate_debris_spawn_us` (probably crate_debris_spawn)
 * pieces, a child moby and ten small debris particles with random directions, an effect burst,
 * drops bolts and removes it. */
void daxx_breakable_destroy_us(struct Moby *o) {
    vu0_v4 c;
    vu0_v4 b;
    vu0_v4 d;
    vu0_v4 *cp;
    struct Moby *r;
    s32 i;

    cp = &c;
    c = o->matrix[0];
    vec_scale_us(&c, &c, D_L05_001DF190_003D8EC0 * 0.0166666675f);
    moby_play_sound_us(0, 0, o);
    crate_debris_spawn_us(o, 0x1FF, cp, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    r = moby_spawn_wreck_copy(o, 0x1E42, 0);
    o->collision = 0;
    o->in_view = 0;
    o->mode_flags |= 1;
    if (r != 0) {
        r->collision = r->pclass->collision;
    }
    *(vu0_q *)&b = 0;
    b.x = 1.0f;
    for (i = 0; i < 10; i++) {
        rand_direction_us(&c, 0.0166666675f, 0.0333333351f);
        vec_scale_us(&d, &b, 0.0833333358f);
        vec_add_ab(&c, &d, &c);
        moby_particle_spray_us(o, D_L05_001D66B0_003D8EC0, 0.0f, &c, rand_int_us(3, 6), 0.0f, 3, 0, 1.5f, 20.0f, 1.0f);
    }
    explosion_spawn_us(&o->position, 0, 0, 0, 0, 2, 5, 0, D_L05_001DF194, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0,
                      0x7F60A0FF, 0x280000FF, 0, 0);
    bolts_drop_level(o, 1, 0.0f);
    moby_remove_us(o);
}
/* localdecomp:end func_L05_003D8EC0 */
