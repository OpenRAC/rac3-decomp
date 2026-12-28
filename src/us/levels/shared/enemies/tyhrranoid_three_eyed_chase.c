#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);

/* localdecomp:start func_L04_00363900 */
extern void nav_goal_set_moby(void *, s32, void *);
extern void nav_goal_update_us(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern f32 angle_between_us(f32, f32);

/* Walker chase step: when an animation ends it sets walker params and blends to animation 3 with a
 * random speed, and updates its path; returns 1 after calling moby_set_state 13 when it is within
 * 15 units of its target and facing it, else 0. */
s32 tyhrranoid_three_eyed_chase_us(struct Moby *a0) {
    struct TyhrranoidThreeEyed2Vars *pv = a0->pvar;
    if (moby_state_entered(a0) != 0) {
        walker_set_params(a0, 0.004444444552063942f, 0.10000000894069672f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, rand_int_us(8, 14));
        }
        nav_goal_set_moby(a0, pv->target, &pv->nav_goal.waypoint.x);
    }
    if (pv->unk_4E4 == 0) {
        pv->nav_goal.goal_moby = pv->target;
        nav_goal_update_us(a0, &pv->nav_goal.waypoint.x, 0, 0);
        walker_step_facing_point(a0, &pv->nav_goal.waypoint.x);
    }
    if (pv->unk_120 < pv->unk_98 * 0.8f) {
        (pv->nav_goal.stuck_frames)++;
    }
    if (pv->target != pv->nav_goal.goal_moby) {
        nav_goal_set_moby(a0, pv->target, &pv->nav_goal.waypoint.x);
    }
    if (vec_distance_xy_us(&a0->position, &pv->unk_220) < 15.0f
        && angle_between_us(a0->rotation.z, fast_atan2_us(pv->unk_220.x - a0->position.x, pv->unk_220.y - a0->position.y)) < DEG_TO_RAD(10.0f)) {
        moby_set_state(a0, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363900 */
