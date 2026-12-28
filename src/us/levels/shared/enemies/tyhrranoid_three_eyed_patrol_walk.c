#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_patrol_walk` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 0.0024 -> 0.00166667; 0.04 -> 0.0333333; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944; 8
 * -> 10.
 */
#include "vu0.h"
#include "structs/moby.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L04_00362A20 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);

/* If `moby_state_entered` passes, sets walker_set_params and switches the animation to 2 via
 * moby_anim_blend; when `walker_follow_path_by_index` finishes it, sets moby state 3 and returns 1, else 0. */
s32 tyhrranoid_three_eyed_patrol_walk_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.00166666671f, 0.0333333351f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
    }
    if (walker_follow_path_by_index(a0, pv->path_index) != 0) {
        moby_set_state(a0, 3, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362A20 */
