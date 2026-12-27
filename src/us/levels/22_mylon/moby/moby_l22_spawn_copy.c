#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003E8060 */
#include "vu0.h"

extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_l22_spawn_copy(struct Moby *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void glint_pieces_spawn_us(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern u8 zero_vector_mylon_us[8];
__asm__(".extern D_L22_001D66B0, 16");

/* Breaks an object apart: plays its sound, throws debris, glints, particles and an explosion,
   drops its bolts, optionally spawns a replacement moby and removes it. */
void moby_l22_break_apart_us(struct Moby *a0, s32 a1, s16 a2, s32 a3, s32 a4, f32 f1, f32 f2, f32 f3) {
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 *pv;
    moby_play_sound_us(0, 0, a0);
    crate_debris_spawn_us(a0, a1, zero_vector_mylon_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (a3 != 0) {
        moby_l22_spawn_copy(a0, a3);
    }
    v = a0->position;
    *(vu0_q *)&w = ((vu0_q *)a0->matrix)[a2];
    pv = &v;
    vec_set_length_us(&w, &w, a0->scale / a0->pclass->scale * f1);
    v.z += a0->scale / a0->pclass->scale * f2;
    vec_add_ab(pv, pv, &w);
    glint_pieces_spawn_us(a0, pv, 0.5f, 20, 0, zero_vector_mylon_us, 20.0f, 0.3f, 0.6f, a4, 0, 90);
    moby_particle_spray_us(a0, pv, 1.0f, zero_vector_mylon_us, 15, 0, 1, 0.041666668f, 2.5f, 5.0f, 1.0f);
    explosion_spawn_us(pv, a0->scale / a0->pclass->scale * f3, 1, 15, 0, 0, 3, 5, 0, 0.0f, 0.0f, 0.0f,
        1, 1, 1, 0, 0, 1, 0x1000000, 0, 0x20408F, 0x5080, 0x3060, 0x202060, 0, 0, 0x7F2080FF, 0x280000FF, 0x5070, 0);
    bolts_drop_level(a0, 1, 0.0f);
    moby_remove_us(a0);
}
/* localdecomp:end func_L22_003E8060 */
