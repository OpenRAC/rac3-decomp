#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_enemies_records.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_melee` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 5 -> 6.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered();

/* localdecomp:start func_L04_003641D0 */
extern f32 moby_anim_frame_number(void *);
extern void moby_point_position_us(void *, s32, void *);
extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Plays animation 0x16 and, while the animation frame number is between 14 and 19, applies
 * ball_damage_pushed at two attached points; when the animation ends calls moby_set_state 13 and
 * returns 2, else returns 0. */
s32 tyhrranoid_three_eyed_melee_us(struct TyhrranoidThreeEyedRecord *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    vu0_v4 b;
    vu0_v4 a;
    f32 d;
    if (moby_state_entered(a0) != 0 && a0->cur_seq != 0x16) {
        moby_anim_blend_us(a0, 0x16, 0, 6);
    }
    d = moby_anim_frame_number(a0);
    if (14.0f <= d && d < 19.0f && a0->prev_seq == 0x16) {
        moby_point_position_us(pv->gun, 0, &a);
        moby_point_position_us(a0, 0, &b);
        ball_damage_pushed(a0, 0.5f, &a, 1, pv->damage.damage2, 1.0f, 0, 1, 0);
        ball_damage_pushed(a0, 0.5f, &b, 1, pv->damage.damage2, 1.0f, 0, 1, 0);
    }
    if (a0->anim_flags & 2) {
        moby_set_state(a0, 0xD, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003641D0 */
