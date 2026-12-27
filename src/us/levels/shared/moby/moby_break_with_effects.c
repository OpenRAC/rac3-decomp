#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003CE270 */
#include "vu0.h"
extern f32 zero_vector_us_l01;
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *moby_spawn_replacement(struct Moby *, s32, s32);
/* Destroys a breakable moby: plays its sound 0, throws its debris, optionally spawns a
   replacement moby, and adds any of glint pieces, a particle spray and an explosion at a point
   offset along one axis of its matrix (both offsets scale with the moby). It then drops bolts and
   deletes the moby. */
void moby_break_with_effects_us(struct Moby *m, s32 cls, s32 row, s32 spawn, s32 fx1, s32 fx2, s32 fx3, s32 flip, s32 color, f32 a, f32 b) {
    f32 pos[4];
    f32 off[4];
    s16 r = row;
    f32 *p;
    moby_play_sound_us(0, 0, m);
    crate_debris_spawn_us(m, cls, &zero_vector_us_l01, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (spawn) {
        moby_spawn_replacement(m, spawn, flip);
    }
    p = pos;
    *(vu0_q *)p = *(vu0_q *)&m->position;
    *(vu0_q *)off = ((vu0_q *)m)[r + 12];
    vec_set_length_us(off, off, m->scale / m->pclass->scale * a);
    pos[2] += m->scale / m->pclass->scale * b;
    vec_add_ab(p, p, off);
    if (fx1) {
        glint_pieces_spawn_us(m, p, 0x14, 0, &zero_vector_us_l01, color, 0, 0x5A, 4.0f, 0.1666666716f, 0.7f, 1.3f);
    }
    if (fx2) {
        moby_particle_spray_us(m, p, 1.0f, &zero_vector_us_l01, 0xF, 0, 0.04166666791f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (fx3) {
        explosion_spawn_us(p, 0, 0, 0, 0, 2, 5, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    }
    bolts_drop_level(m, 1, 0.0f);
    moby_remove_us(m);
}
/* localdecomp:end func_L03_003CE270 */
