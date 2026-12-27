#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"

/*
 * NTSC-U version of `exhibit_fighter_beam_damage` in
 * src/levels/24_insomniac_museum/gameplay/exhibit_fighter_melee_damage.c. Constants changed from
 * PAL to NTSC-U: 5 -> 6; 8 -> 10.
 */
#include "vu0.h"
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L24_003A63F0 */

extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);

/* Spawns a particle trail for a moby: takes the position of its joint 0, offsets it, calls
 * `coll_line_damage` to fill a record at a1+0x970, then emits a 6 to 10 count effect at a random
 * point between the two positions. */
void exhibit_fighter_beam_damage_us(void *a0, struct ExhibitFighterVars *a1) {
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 d[16] __attribute__((aligned(16)));
    f32 f[4] __attribute__((aligned(16)));
    f32 zero = 0.0f;
    moby_joint_matrix_us(a0, 0, d);
    *(vu0_q *)a = *(vu0_q *)d;
    vec_set_length_us(a, a, 0.1f);
    vec_add_ab(a, a, &d[12]);
    coll_line_damage(a0, a, &a1->unk_970, 0x10000, 0, 1, 0, (f32)(a1->charge + 4), zero);
    *(vu0_q *)f = *(vu0_q *)&a1->unk_970;
    math_lerp_vec4_us(b, a, f, rand_range_us(zero, 1.0f));
    *(vu0_q *)c = *(vu0_q *)d;
    vec_set_length_us(c, c, 0.02f);
    particle_spawn_trailing_spark(b, c, 0x40000FFF, 0x10000FF, rand_int_us(6, 10), 1, 25000.0f);
}
/* localdecomp:end func_L24_003A63F0 */
