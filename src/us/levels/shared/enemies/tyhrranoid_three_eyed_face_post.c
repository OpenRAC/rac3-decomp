#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_face_post` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 5 -> 6.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern s32 walker_turn_towards(void *, f32);

/* localdecomp:start func_L04_00364710 */
extern f32 vec3_dot_us(void *, void *);

/* Turns the moby toward its target heading; once reached, picks the left or right turn state via
 * moby_set_state (0x13 or 0x16) and returns 2, else returns 0. */
s32 tyhrranoid_three_eyed_face_post_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    vu0_v4 d;
    s32 t;
    if (moby_state_entered(a0) != 0 && a0->cur_seq != 3) {
        moby_anim_blend_us(a0, 3, 0, 6);
    }
    walker_turn_towards(a0, pv->yaw);
    if (a0->rotation.z == pv->yaw) {
        t = pv->unk_308;
        if (t == 2) {
            vec_sub_ab(&d, &pv->target_info.position, &pv->start_position);
            t = 0.0f < vec3_dot_us(&d, &pv->unk_330) ? -1 : 1;
        }
        if (t == 1) {
            moby_set_state(a0, 0x13, -1);
        } else {
            moby_set_state(a0, 0x16, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364710 */
