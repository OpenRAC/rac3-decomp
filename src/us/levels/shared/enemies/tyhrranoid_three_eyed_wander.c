#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tyhrranoid_three_eyed_wander` in
 * src/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.c. Constants changed from PAL to
 * NTSC-U: 8 -> 10; 0.0024 -> 0.00166667; 0.04 -> 0.0333333; 0.0100531 -> 0.00698132; 0.251327 ->
 * 0.20944; 0.00181514 -> 0.00126052; 0.0349066 -> 0.0290888.
 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L04_00362C58 */
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 timer_tick_us(void *);

/* Walker wander step: on arrival it blends to animation 2, picks a random point 2 to 6 units from
 * home (kept if reachable), and sets walker params. Moves toward it; when near or timer ends, calls
 * moby_set_state 3 and returns 1. */
s32 tyhrranoid_three_eyed_wander_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    f32 a;
    f32 r;
    u8 *p;
    u8 *t;
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
        p = &pv->wander_point;
        a = rand_angle_us();
        r = rand_range_us(2.0f, 6.0f);
        qzero(&pv->wander_point);
        pv->wander_point.x = fast_cos_us(a) * r;
        pv->wander_point.y = fast_sin_us(a) * r;
        vec_add_ab(&pv->wander_point, &pv->wander_point, &pv->start_position);
        if (pv->zone != -1 && point_in_shape_group(p, pv->zone) == 0) {
            pv->wander_point = pv->start_position;
        }
        pv->timer_360 = rand_int_us(0x12C, 0x212);
        walker_set_params(a0, 0.00166666671f, 0.0333333351f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    }
    if (pv->unk_4E4 == 0) {
        t = &pv->wander_point;
        walker_step(a0, t, a0->rotation.z);
        angle_approach(&a0->rotation.z, fast_atan2_us(pv->wander_point.x - a0->position.x, pv->wander_point.y - a0->position.y), pv->unk_370, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, 0);
        if (vec_distance_xy_us(&a0->position, t) < 0.75f) {
            a = rand_angle_us();
            r = rand_range_us(2.0f, 6.0f);
            qzero(&pv->wander_point);
            pv->wander_point.x = fast_cos_us(a) * r;
            pv->wander_point.y = fast_sin_us(a) * r;
            vec_add_ab(&pv->wander_point, &pv->wander_point, &pv->start_position);
            if (pv->zone != -1 && point_in_shape_group(t, pv->zone) == 0) {
                pv->wander_point = pv->start_position;
            }
        }
        if (timer_tick_us(&pv->timer_360) == 0) {
            return 0;
        }
    }
    moby_set_state(a0, 3, -1);
    return 1;
}
/* localdecomp:end func_L04_00362C58 */
