#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_return_to_start` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10; 0.0024 -> 0.00166667; 0.04 -> 0.0333333; 0.0100531 -> 0.00698132; 0.251327 ->
 * 0.20944.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void nav_goal_update_us(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);

/* localdecomp:start func_L04_00365518 */
extern void nav_goal_set_point(void *, void *, void *);

/* Moves a walker moby toward its target point (state block +0x490): sets walker params, steers and
 * steps, and when within 0.5 of the target sets state 8 and returns 1, else 0. */
s32 tyhrranoid_three_eyed_return_to_start_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    vu0_v4 p;
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
        walker_set_params(a0, 0.00166666671f, 0.0333333351f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        p = pv->unk_490;
        nav_goal_set_point(a0, &p, &pv->nav_goal.waypoint.x);
    }
    if (pv->unk_4E4 == 0) {
        nav_goal_update_us(a0, &pv->nav_goal.waypoint.x, 0, 0);
        walker_step_facing_point(a0, &pv->nav_goal.waypoint.x);
    }
    if (vec_distance_xy_us(&a0->position, &pv->unk_490) < 0.5f) {
        moby_set_state(a0, 8, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00365518 */
