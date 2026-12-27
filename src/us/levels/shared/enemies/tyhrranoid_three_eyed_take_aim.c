#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_take_aim` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 level_current_us;
extern s32 moby_state_entered();
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_to_angles_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L04_00363C50 */
extern s32 walker_turn_towards(void *, f32);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_asin_us(f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);

/* Per-frame turn step of a moby: blends to anim 4 when done, faces the target by angle, eases a
 * roll angle and rotates its matrix, then switches to state 0xE and returns 2 when its anim flag
 * bit 2 is set, else 0. */
s32 tyhrranoid_three_eyed_take_aim_us(struct Moby *a0) {
    struct TyhrranoidThreeEyed2Vars *pv = a0->pvar;
    vu0_v4 m0[3];
    vu0_v4 d;
    vu0_v4 m1[3];
    vu0_v4 v;
    vu0_v4 w;
    f32 f;
    if (moby_state_entered(a0) != 0) {
        pv->goal = 0;
        if (a0->cur_seq != 4) {
            moby_anim_blend_us(a0, 4, 0, 10);
        }
        if (pv->unk_4E4 != 0) {
            matrix_to_angles_us(a0->matrix, &a0->rotation);
        }
    }
    walker_turn_towards(a0, fast_atan2_us(pv->unk_220.x - a0->position.x, pv->unk_220.y - a0->position.y));
    if (pv->unk_4E4 != 0 && level_current_us == 0x10) {
        matrix_invert_rotation(m0, a0->matrix);
        vec_sub_ab(&d, &pv->unk_220, &a0->position);
        vec_rotate_by_matrix_us(&d, &d, m0);
        d.z = 0.0f;
        vec_set_length_us(&d, &d, 1.0f);
        f = fast_asin_us(d.y);
        {
            f32 y = pv->unk_88;
            f32 z = pv->unk_8C;
            f32 x = pv->unk_84;
            w.x = 0.0f;
            angle_approach(&w, f, &pv->goal, x, y, z, 0);
        }
        qzero(&v);
        v.z = *(f32 *)&pv->goal;
        mat3_from_euler_vu0_us(m1, &v);
        matrix_multiply_us(a0->matrix, a0->matrix, m1);
    }
    if (a0->anim_flags & 2) {
        moby_set_state(a0, 0xE, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00363C50 */
