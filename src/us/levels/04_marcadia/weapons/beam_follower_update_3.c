#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `sparking_breakable_destroy` in
 * src/levels/04_marcadia/weapons/beam_follower_update.c. Constants changed from PAL to NTSC-U:
 * 0.14 -> 0.116667; 0.18 -> 0.15.
 */
#include "vu0.h"
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_scale_us(f32 *, void *, f32);
extern void sparking_breakable_destroy_us(void *);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L04_00366158 */
extern u8 D_L04_001D66B0_00366158[8];
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void moby_scaled_point_world(void *, f32 *, f32, f32, f32);
extern void blast_pieces_spawn_us(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);

/* Sets off a destruction effect for the moby: crate debris, a spawned moby (class 0x1C77),
 * shockwave and blast pieces, a sound and a bolt drop, and hides the moby (clears its +0x31 byte
 * and sets flag bit 1). */
void sparking_breakable_destroy_us(void *o) {
    struct Moby *a0 = o;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 a;
    vu0_v4 d;
    struct Moby *e;

    crate_debris_spawn_us(a0, 0x3F, D_L04_001D66B0_00366158, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    e = moby_spawn_at_moby(a0, 0x1C77, 0);
    a0->collision = 0;
    a0->in_view = 0;
    a0->mode_flags |= 1;
    if (e != 0) {
        e->collision = e->pclass->collision;
    }
    *(vu0_q *)&b = 0;
    b.z = 1.0f;
    vec_scale_us(&c.x, &b, 4.0f);
    vec_add_ab(&b, &c, &a0->position);
    glint_pieces_spawn_us(a0, &b, 7, 1, D_L04_001D66B0_00366158, 0x500092D6, 0, 0xB4, 0.25f, 3.0f, 0.5f, 0.75f);
    moby_play_sound_us(0, 0, a0);
    *(vu0_q *)&c = 0;
    *(vu0_q *)&a = 0;
    c.z = 18.0f;
    a.z = 0.116666675f;
    moby_particle_spray_us(a0, &c, 0.1f, &a, 0x50, 3, 0, 0.150000006f, 1.0f, 20.0f, 1.0f);
    *(vu0_q *)&d = 0;
    moby_scaled_point_world(a0, &c.x, 0.0f, 0.0f, 18.0f);
    blast_pieces_spawn_us(a0, &d, &c, 10, 3, 5, -1, 0, 0, -1, 0, 0x1010001, 0.0f, 0.0f, 0.0f, 1.0f, 9.0f, 0.5f, 0.0f);
    bolts_drop_level(a0, 1, 0.0f);
}
/* localdecomp:end func_L04_00366158 */
