#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/megabot_idle_update.h"
#include "structs/moby.h"
#include "vu0.h"
#include "common.h"
#include "pvars/shared_gameplay.h"

/* localdecomp:start func_L06_00354F18 */
extern void moby_set_state(struct Moby *a0, s32 a1, s32 a2);
extern void moby_anim_blend_with_part(struct Moby *a0, void *a1, s32 a2, s32 a3, s32 t0);
extern s32 moby_substate_entered(void *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
/* Idle update. In mode 2 (pvars +0x26C) during sequences 2 and 0x11 it does the queued-action
   step and returns 1; otherwise picks sequence 1 or 2, snaps the moby to the ground and returns
   0. */
s32 megabot_idle_update(struct Moby *moby) {
    struct MegabotIdleVars *pvars = moby->pvar;
    f32 ground_z;
    if (pvars->unk_26C == 2 && (moby->cur_seq == 2 || moby->cur_seq == 0x11)) {
        if ((moby->anim_flags & 2) || moby->cur_seq == 2) {
            if (pvars->unk_33C != 0) {
                moby_anim_blend_with_part(moby, pvars, 0x11, 0, 10);
                pvars->unk_33C = 0;
            } else if (0.0f < pvars->unk_338) {
                moby_set_state(moby, 1, 3);
                moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
            } else {
                moby_set_state(moby, 1, 5);
                moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
            }
        }
        return 1;
    }
    if (moby_substate_entered(moby)) {
        moby_anim_blend_with_part(moby, pvars, 1, 0, 10);
    } else if (moby->cur_seq == 1 && (moby->anim_flags & 2)) {
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
    }
    ground_z = raycast_down_height_front(&moby->position, 0, moby, 1.0f);
    if (0.0f < ground_z) {
        moby->position.z = ground_z;
    }
    return 0;
}
/* localdecomp:end func_L06_00354F18 */

/* localdecomp:start func_L06_003550B0 */
/*
 * When the animation finishes, goes to state 1 substate 0 and raises the engage range (pvars
 * +0x268) to at least midway between the two range values. Returns 1 then.
 */
s32 megabot_engage_range_after_anim(struct Moby *moby) {
    struct MegabotEngageRangeAfterAnimVars *pvars = moby->pvar;
    f32 mid_range;
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 1, 0);
        moby_anim_blend_with_part(moby, pvars, 0, 0, 0);
        mid_range = (pvars->unk_314 + pvars->unk_31C) * 0.5f;
        if (pvars->mid_range < mid_range) {
            pvars->mid_range = mid_range;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003550B0 */

/* localdecomp:start func_L06_00355148 */
extern int moby_substate_entered(void *a0);
extern void megabot_set_path_distance(float f, void *a0, void *a1);

/* On entering the substate, sets the path distance from the queued value (pvars +0x338) and
   starts state 3. In state 15 it goes back to state 1 substate 5. Returns 1 when it changed
   state. */
int megabot_start_queued_walk(struct Moby *moby)
{
    struct MegabotStartQueuedWalkVars *pvars = moby->pvar;

    if (moby_substate_entered(moby)) {
        megabot_set_path_distance(pvars->moby, moby, pvars);
        *(int *)&pvars->moby = 0;
        ((void (*)(void *a0, int a1, int a2))moby_set_state)(moby, 3, -1);
        return 1;
    }
    if (moby->state == 15) {
        ((void (*)(void *a0, int a1, int a2))moby_set_state)(moby, 1, 5);
        ((void (*)(void *a0, void *a1, int a2, int a3, int t0))moby_anim_blend_with_part)(moby, pvars, 2, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355148 */

/* localdecomp:start func_L06_003551E8 */
extern s32 megabot_should_wake(struct Moby *a0, struct MegabotPatrolVars *a1);
extern f32 spline_length_from(void *, f32, f32, f32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} MegabotIdleUpdateSpline;

/* Patrol and engage check. Engages (state 1 substate 1) when the hero is in range and the robot
   is on the ground; state 15 goes to 16; otherwise, in states 1 and 4 to 14, sets a distance to
   travel along the path in the patrol direction (pvars +0x27C). */
s32 megabot_patrol_check(struct Moby *moby) {
    struct MegabotPatrolVars *pvars = moby->pvar;
    s32 segment;

    if (pvars->unk_350 == 0 && megabot_should_wake(moby, pvars)) {
        moby_set_state(moby, 1, 1);
        return 1;
    }
    if (moby->state == 15) {
        moby_set_state(moby, 16, -1);
        return 1;
    }
    if (moby->state == 1 || (moby->state >= 4 && moby->state <= 14)) {
        segment = pvars->segment;
        pvars->unk_34C = spline_length_from(pvars->spline, 0.0f,
                              segment + pvars->unk_348 / ((MegabotIdleUpdateSpline *)((segment << 4) + (u8 *)pvars->spline))->unk_1C,
                              20.0f, pvars->limit)
                          * pvars->limit;
        if (moby->state < 4 || moby->state > 14) {
            moby_set_state(moby, 3, -1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_003551E8 */

/* localdecomp:start func_L06_003552F8 */
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 megabot_choose_path_destination(void *, void *);
extern void path_locate(void *, void *, void *, void *);
extern f32 path_segment_distance(void *, s32, s32, f32, f32);
extern vu0_v4 camera_vectors_megabot[];

/* Chooses where to move for a gun attack: tries up to 5 path destinations and scores each on
   line of sight, being in front of what is probably the camera, and distance from the target and
   from the robot. Then starts walking there (state 3) with state 0x12 queued. */
void megabot_choose_gun_position(struct Moby *moby, struct MegabotVars *pvars, s32 target_segment, s32 target_point) {
    vu0_v4 eye;
    vu0_v4 best_pos;
    vu0_v4 to_point;
    f32 camera_dot;
    f32 range_frac;
    f32 best_dist;
    s32 best_segment;
    s32 best_score;
    s32 score;
    s32 i;
    s32 result;

    if (pvars->unk_270 != 0) {
        moby_set_state(moby, 0x12, -1);
        return;
    }
    best_dist = 0.0f;
    best_segment = -1;
    pvars->target_segment_4BC = target_segment;
    pvars->target_point_4C0 = target_point;
    best_score = 0;
    i = 0;
    while (i < 5) {
        result = megabot_choose_path_destination(pvars->unk_4B0, pvars->unk_4F0);
        if (result == 0) {
            moby_set_state(moby, 0x12, -1);
            return;
        }
        if (result < 0) {
            break;
        }
        eye = pvars->best_pos;
        score = 0;
        eye.z = raycast_down_height_front(&eye, 0, 0, 0.5f) + 5.0f;
        if (coll_line(&eye, &pvars->unk_220, 2, moby, 0)) {
            score = 300;
        }
        vec_sub_ab(&to_point, &pvars->best_pos, &camera_vectors_megabot[0]);
        vec_set_length(&to_point, &to_point, 1.0f);
        camera_dot = vec3_dot(&to_point, &camera_vectors_megabot[2]);
        if (camera_dot < 0.0f) {
            camera_dot *= 0.25f;
        } else if (camera_dot < 0.5f) {
            camera_dot = camera_dot * camera_dot;
        } else {
            camera_dot *= 1.5f;
        }
        score += (s32)(camera_dot * 250.0f);
        if (pvars->unk_23C != 0) {
            range_frac = (vec_distance_xy(&moby->position, &pvars->unk_220) - pvars->unk_4C4) /
                (pvars->unk_4C8 - pvars->unk_4C4);
            if (1.0f < range_frac) {
                range_frac = 1.0f;
            } else if (range_frac < 0.0f) {
                range_frac = 0.0f;
            }
            score += (s32)(range_frac * 100.0f);
        }
        if (5.0f < vec_distance_xy(&moby->position, &pvars->best_pos)) {
            score += 150;
        }
        if (score >= 0x2EF) {
            break;
        }
        if (best_score < score) {
            best_score = score;
            best_pos = pvars->best_pos;
            best_dist = pvars->best_dist;
            best_segment = pvars->best_segment;
        }
        i++;
    }
    if (i == 5) {
        if (best_score <= 0) {
            moby_set_state(moby, 0x12, -1);
            return;
        }
        pvars->best_pos = best_pos;
        pvars->best_dist = best_dist;
        pvars->best_segment = best_segment;
    }
    pvars->queued_state = 0x12;
    path_locate(pvars->path, &moby->position, &pvars->segment, &pvars->offset);
    megabot_set_path_distance(path_segment_distance(pvars->path, pvars->segment, pvars->best_segment,
                                        pvars->offset, pvars->best_dist),
                      moby, pvars);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L06_003552F8 */

/* localdecomp:start func_L06_00355610 */

/* Like the gun position choice but without the line-of-sight test: scores up to 5 destinations
   on camera view and distances, then walks to the best (state 3) with state 0x17 queued, the
   mortar attack. */
void megabot_choose_mortar_position(struct Moby *moby, struct MegabotVars *pvars, s32 target_segment, s32 target_point) {
    vu0_v4 best_pos;
    vu0_v4 to_point;
    f32 camera_dot;
    f32 range_frac;
    f32 best_dist;
    s32 best_segment;
    s32 best_score;
    s32 score;
    s32 view_score;
    s32 i;
    s32 result;

    if (pvars->unk_270 != 0) {
        moby_set_state(moby, 0x17, -1);
        return;
    }
    best_dist = 0.0f;
    pvars->target_segment_4DC = target_segment;
    pvars->target_point_4E0 = target_point;
    best_score = 0;
    best_segment = 0;
    i = 0;
    while (i < 5) {
        result = megabot_choose_path_destination(pvars->unk_4D0, pvars->unk_4F0);
        if (result == 0) {
            moby_set_state(moby, 0x17, -1);
            return;
        }
        if (result < 0) {
            break;
        }
        vec_sub_ab(&to_point, &pvars->best_pos, &camera_vectors_megabot[0]);
        vec_set_length(&to_point, &to_point, 1.0f);
        camera_dot = vec3_dot(&to_point, &camera_vectors_megabot[2]);
        if (camera_dot < 0.0f) {
            camera_dot *= 0.25f;
        } else if (camera_dot < 0.5f) {
            camera_dot = camera_dot * camera_dot;
        } else {
            camera_dot *= 1.5f;
        }
        view_score = (s32)(camera_dot * 250.0f);
        score = view_score;
        if (pvars->unk_23C != 0) {
            range_frac = (vec_distance_xy(&moby->position, &pvars->unk_220) - pvars->unk_4C4) /
                (pvars->unk_4C8 - pvars->unk_4C4);
            if (1.0f < range_frac) {
                range_frac = 1.0f;
            } else if (range_frac < 0.0f) {
                range_frac = 0.0f;
            }
            score = view_score + (s32)(range_frac * 100.0f);
        }
        if (16.0f < vec_distance_xy(&moby->position, &pvars->best_pos)) {
            score += 150;
        }
        if (score >= 0x2EF) {
            break;
        }
        if (best_score < score) {
            best_score = score;
            best_pos = pvars->best_pos;
            best_dist = pvars->best_dist;
            best_segment = pvars->best_segment;
        }
        i++;
    }
    if (i == 5) {
        if (best_score <= 0) {
            moby_set_state(moby, 0x17, -1);
            return;
        }
        pvars->best_pos = best_pos;
        pvars->best_dist = best_dist;
        pvars->best_segment = best_segment;
    }
    pvars->queued_state = 0x17;
    path_locate(pvars->path, &moby->position, &pvars->segment, &pvars->offset);
    megabot_set_path_distance(path_segment_distance(pvars->path, pvars->segment, pvars->best_segment,
                                        pvars->offset, pvars->best_dist),
                      moby, pvars);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L06_00355610 */

/* localdecomp:start func_L06_003558D0 */
#include "vu0.h"
extern s32 timer_tick(void *);
extern void megabot_nearest_path_point(struct Moby *, struct MegabotVars *, void *, s32 *, f32 *);
extern s32 megabot_mortar_allowed(struct Moby *, struct MegabotVars *, s32, f32);
extern void megabot_choose_gun_position(struct Moby *a0, struct MegabotVars *v, s32 a2, s32 a3);
extern void megabot_choose_mortar_position(struct Moby *a0, struct MegabotVars *v, s32 a2, s32 a3);
extern s32 megabot_gun_volley_tick(struct Moby *, struct MegabotVars *);
extern void megabot_set_gun_cooldown(struct Moby *, struct MegabotVars *);
extern void megabot_set_turret_anim(struct Moby *, struct MegabotVars *, s32, s32, s32);
extern s32 megabot_gun_ready(struct Moby *, struct MegabotVars *);
extern void megabot_start_gun_volley(struct Moby *, struct MegabotVars *);

/* Decision step. Starts the queued attack after state 15; when its timer expires in states 1,
   0x16 or 0x1D picks a gun or mortar position from the path distance to the target, or waits;
   and runs the gun volley while the part plays sequence 0xB. Returns 1 when it changed state. */
s32 megabot_think(struct Moby *moby) {
    struct MegabotVars *pvars = moby->pvar;
    vu0_v4 target_point;
    s32 target_segment;
    f32 target_off_path;
    f32 target_dist;
    s32 no_position;
    s32 queued_state;

    if (moby->state == 15) {
        queued_state = pvars->queued_state;
        if (queued_state == 0x17) {
            if (vec_distance_xy(&moby->position, &pvars->unk_220) < pvars->unk_318 * 0.75f) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, pvars->queued_state, -1);
            }
            pvars->queued_state = 0;
            return 1;
        }
        if (queued_state != 0) {
            moby_set_state(moby, queued_state, -1);
            pvars->queued_state = 0;
            return 1;
        }
        moby_set_state(moby, 1, -1);
    }
    if (moby->state == 1 || moby->state == 0x16 || moby->state == 0x1D) {
        if (!timer_tick(&pvars->timer_330)) {
            return 0;
        }
        pvars->timer_330 = 0x1E;
        no_position = 0;
        if (pvars->unk_23C == 0) {
            no_position = 1;
        } else {
            target_dist = vec_distance_xy(&moby->position, &pvars->unk_220);
            megabot_nearest_path_point(moby, pvars, &target_point, &target_segment, &target_off_path);
            if (pvars->unk_31C + pvars->unk_304 < target_off_path) {
                no_position = 1;
            } else if (pvars->unk_31C < target_dist) {
                if (target_off_path < pvars->unk_314 + pvars->unk_304 && !megabot_mortar_allowed(moby, pvars, 0, target_dist)) {
                    megabot_choose_gun_position(moby, pvars, target_segment, (s32)&target_point);
                } else {
                    megabot_choose_mortar_position(moby, pvars, target_segment, (s32)&target_point);
                }
            } else if (megabot_mortar_allowed(moby, pvars, 1, target_dist)) {
                megabot_choose_mortar_position(moby, pvars, target_segment, (s32)&target_point);
            } else {
                megabot_choose_gun_position(moby, pvars, target_segment, (s32)&target_point);
            }
        }
        if (no_position) {
            if (pvars->timer_334 == 0) {
                pvars->timer_334 = 0xF;
            }
            if (timer_tick(&pvars->timer_334)) {
                moby_set_state(moby, 1, 2);
                moby_anim_blend_with_part(moby, pvars, 4, 0, 10);
                return 1;
            }
        } else {
            pvars->timer_334 = 0;
        }
        if (moby->state == 0x16 || moby->state == 0x1D) {
            moby_set_state(moby, 1, -1);
        }
        if (moby->state == 1) {
            return 1;
        }
    }
    if ((pvars->queued_state == 0x12 && pvars->unk_384 != 0) ||
        (moby->state == 0x12 && ((u8 *)pvars->part)[0x43] == 0xB)) {
        if (((u8 *)pvars->part)[0x43] == 0xB) {
            megabot_gun_volley_tick(moby, pvars);
            if (pvars->unk_35C < 0) {
                megabot_set_gun_cooldown(moby, pvars);
                megabot_set_turret_anim(moby, pvars, 10, 0, 10);
            }
            return 0;
        }
        if (megabot_gun_ready(moby, pvars)) {
            megabot_set_turret_anim(moby, pvars, 0xB, 6, 0xA);
            megabot_start_gun_volley(moby, pvars);
        }
    }
    return 0;
}
/* localdecomp:end func_L06_003558D0 */

/* localdecomp:start func_L06_00355C20 */
extern s32 megabot_path_takeoff_point(void *, s32, s32, void *);
/* `path_segment_distance` with its arguments in its own order: segment, t, key, yaw (as L06_00356C80.c calls it) */
extern f32 path_segment_distance_00355C20(void *, s32, f32, s32, f32);

/* Ground movement decisions along the path: handles the change between raised and ground
   stretches, arrival, and whether the next step is a takeoff or landing, and switches state to
   match. Returns 1. */
s32 megabot_path_decide(struct Moby *moby) {
    struct MegabotPathDecideVars *pvars = moby->pvar;
    vu0_v4 takeoff;
    vu0_v4 other_takeoff;
    s32 other_segment;
    f32 other_dist;
    s32 takeoff_segment;
    f32 takeoff_dist;
    s32 forward;
    f32 other_distance;
    f32 takeoff_distance;
    f32 health_frac;

    if (pvars->unk_36C != 0x12 && pvars->unk_384 != 0) {
        moby_set_state(moby, 0xC, -1);
        return 1;
    }
    if (pvars->unk_350 == megabot_path_takeoff_point(pvars, 0, pvars->segment, &takeoff)) {
        path_locate(pvars->path, &moby->position, &pvars->segment, &pvars->to_segment);
    }
    forward = 0.0f <= pvars->unk_34C;
    if (0.0f <= pvars->unk_34C) {
        if (pvars->segment < *(s32 *)pvars->path - 1 &&
            megabot_path_takeoff_point(pvars, forward, pvars->segment, &takeoff) &&
            !megabot_path_takeoff_point(pvars, forward, pvars->segment + 1, &takeoff)) {
            pvars->to_segment = 0.0f;
            pvars->segment = pvars->segment + 1;
        }
    } else {
        if (pvars->segment > 0 &&
            megabot_path_takeoff_point(pvars, forward, pvars->segment, &takeoff) &&
            !megabot_path_takeoff_point(pvars, forward, pvars->segment - 1, &takeoff)) {
            pvars->to_segment = 0.0f;
            pvars->segment = pvars->segment - 1;
        }
    }
    if (fabs_asm(pvars->unk_34C) < 0.75f) {
        moby_set_state(moby, 0xF, -1);
        return 1;
    }
    if (pvars->unk_36C != 0 && vec_distance_xy(&pvars->unk_4A0, &moby->position) < pvars->unk_A4) {
        moby_set_state(moby, 0xF, -1);
        return 1;
    }
    if (pvars->unk_350 != 0) {
        moby_set_state(moby, 6, -1);
        return 1;
    }
    if (megabot_path_takeoff_point(pvars, forward, pvars->segment, &takeoff)) {
        megabot_path_takeoff_point(pvars, forward ^ 1, pvars->segment, &other_takeoff);
        path_locate(pvars->path, &other_takeoff, &other_segment, &other_dist);
        other_distance = path_segment_distance_00355C20(pvars->path, pvars->segment, pvars->to_segment, other_segment, other_dist);
        megabot_path_takeoff_point(pvars, forward, pvars->segment, &takeoff);
        path_locate(pvars->path, &takeoff, &takeoff_segment, &takeoff_dist);
        takeoff_distance = path_segment_distance_00355C20(pvars->path, pvars->segment, pvars->to_segment, takeoff_segment, takeoff_dist);
        if (fabs_asm(other_distance) < fabs_asm(takeoff_distance)) {
            if (pvars->unk_36C == 0x12 && pvars->unk_384 == 0) {
                moby_set_state(moby, 0xB, -1);
                return 1;
            }
            moby_set_state(moby, 4, -1);
        }
        health_frac = pvars->unk_30 / pvars->unk_34 - 0.001f;
        if (pvars->unk_36C != 0 && pvars->unk_308 < health_frac) {
            pvars->unk_34C = 0.0f;
            moby_set_state(moby, 0xF, -1);
            return 1;
        }
        if (pvars->unk_384 != 0) {
            moby_set_state(moby, 0xC, -1);
        } else {
            moby_set_state(moby, 5, -1);
        }
    } else {
        if (pvars->unk_36C == 0x12 && pvars->unk_384 == 0) {
            moby_set_state(moby, 0xB, -1);
            return 1;
        }
        moby_set_state(moby, 4, -1);
    }
    return 1;
}
/* localdecomp:end func_L06_00355C20 */

/* localdecomp:start func_L06_00355F90 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 megabot_path_marker_value(struct Megabot4Vars *, s32);
/* Takeoff onto a raised stretch: on entry marks the robot airborne, takes the height from the
   path marker and plays sequence 6. When that finishes, goes to state 6 and returns 1. */
s32 megabot_takeoff_update(struct Moby *moby) {
    struct Megabot4Vars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        pvars->unk_350 = 1;
        pvars->unk_354 = megabot_path_marker_value(pvars, pvars->segment);
        pvars->unk_A4 = 0.15f;
        walker_set_params(moby, 0.004f, 0.20000002f, 0.010053097f, 0.25132743f);
        moby_anim_blend_with_part(moby, pvars, 6, 0, 10);
    }
    megabot_turret_center(moby, pvars);
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 6, -1);
        moby_anim_blend_with_part(moby, pvars, 7, 0, 5);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355F90 */

/* localdecomp:start func_L06_00356088 */
#include "vu0.h"

extern void moby_set_state_00356088(struct Moby *a0, s32 a1, s32 a2);
extern s32 megabot_turret_center_00356088(struct Moby *, struct MegabotFlyPathVars *);
extern s32 spline_advance_00356088(void *, void *, s32 *, f32 *, f32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 megabot_path_landing_point(struct MegabotFlyPathVars *, s32, s32, void *, s32 *);
extern f32 path_segment_distance_00356088(void *, s32, s32, f32, f32);
extern f32 angle_approach_00356088(void *, f32, void *, f32, f32, f32, s32);
extern s32 walker_step_with_params_00356088(void *, void *, s32, f32, f32, f32, f32);
extern void path_point_along_00356088(u8 *, s32 *, s32);

typedef struct {
    s32 k;
    f32 f;
} MegabotFlightMarker;
typedef struct {
    u8 pad[0x280];
    MegabotFlightMarker n[0x18];
    s32 unk_340;
    s32 key;
    f32 off;
    f32 f;
} MegabotFlightPvars;

/* Flight along a raised stretch of path, turning towards the point ahead. A jump marker (value
   below -2) sets up state 9 and returns 2; on reaching the point it goes to state 3 or 7 and
   returns 1; otherwise returns 0. */
s32 megabot_fly_path_update(struct Moby *moby) {
    struct MegabotFlyPathVars *pvars = moby->pvar;
    vu0_v4 ahead_pos;
    vu0_v4 to_ahead;
    vu0_v4 landing;
    vu0_v4 path_pos;
    s32 segment;
    f32 segment_dist;
    s32 marker_index;
    f32 heading;
    f32 overshoot;
    f32 distance_left;
    f32 look_ahead;
    s32 path_result;
    s32 last_segment;

    megabot_turret_center_00356088(moby, pvars);
    segment = pvars->key;
    segment_dist = pvars->segment_dist;
    look_ahead = 5.0f;
    if (pvars->distance_left < 0.0f) look_ahead = -5.0f;
    path_result = spline_advance_00356088(pvars->spline, &ahead_pos, &segment, &segment_dist, look_ahead, pvars->distance);
    vec_sub_ab(&to_ahead, &ahead_pos, &moby->position);
    to_ahead.z = 0.0f;
    vec_set_length(&to_ahead, &to_ahead, 1.0f);
    heading = fast_atan2(to_ahead.x, to_ahead.y);
    if (megabot_path_landing_point(pvars, 0.0f <= pvars->distance_left, segment, &landing, &marker_index)) {
        if (((MegabotFlightPvars *)pvars)->n[marker_index].f < -2.0f) {
            pvars->distance_left = path_segment_distance_00356088(pvars->spline, pvars->key, ((MegabotFlightPvars *)pvars)->n[marker_index].k,
                                  pvars->segment_dist, 0.0f);
            if (pvars->distance_left < 0.0f) {
                pvars->distance_left += ((MegabotFlightPvars *)pvars)->n[marker_index].f;
            } else {
                pvars->distance_left -= ((MegabotFlightPvars *)pvars)->n[marker_index].f;
            }
            segment = pvars->key;
            segment_dist = pvars->segment_dist;
            spline_advance_00356088(pvars->spline, &ahead_pos, &segment, &segment_dist, pvars->distance_left, pvars->distance);
            pvars->ahead_pos = ahead_pos;
            moby_set_state_00356088(moby, 9, -1);
            return 2;
        }
        ahead_pos = landing;
        ahead_pos.z = raycast_down_height_front(&landing, 0, moby, 0.5f);
    } else {
        ahead_pos.z += pvars->unk_354;
    }
    angle_approach_00356088(&moby->rotation.z, heading, pvars->angle, pvars->slew, pvars->accel, pvars->top, 0);
    walker_step_with_params_00356088(moby, &ahead_pos, 0x515, heading, -1.0f, -1.0f, -1.0f);
    ((void (*)(void *, void *, s32, f32))path_point_along_00356088)(&path_pos, pvars->spline, pvars->key,
                                                           pvars->segment_dist);
    overshoot = vec3_dot(&moby->position, &to_ahead) - vec3_dot(&path_pos, &to_ahead);
    if (0.0f <= overshoot) {
        distance_left = pvars->distance_left;
        if (0.0f < distance_left) {
            distance_left = distance_left - overshoot;
            pvars->distance_left = distance_left;
            if (distance_left < 0.375f) pvars->distance_left = 0.375f;
        } else {
            distance_left = distance_left + overshoot;
            pvars->distance_left = distance_left;
            if (-0.375f < distance_left) pvars->distance_left = -0.375f;
            overshoot = -overshoot;
        }
        spline_advance_00356088(pvars->spline, &ahead_pos, &pvars->key, &pvars->segment_dist,
                          overshoot, pvars->distance);
    }
    if (pvars->unk_13C < pvars->unk_A4) {
        if (0.0f < pvars->distance_left) {
            if (0.0f < pvars->segment_dist) {
                pvars->key += 1;
                last_segment = *(s32 *)pvars->spline - 1;
                if (last_segment < pvars->key) pvars->key = last_segment;
                pvars->segment_dist = 0.0f;
            }
        } else if (0.0f < pvars->segment_dist) {
            pvars->key -= 1;
            if (pvars->key < 0) pvars->key = 0;
            pvars->segment_dist = 0.0f;
        }
        if (path_result) {
            moby_set_state_00356088(moby, 3, -1);
        } else {
            moby_set_state_00356088(moby, 7, -1);
        }
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00356088 */

/* localdecomp:start func_L06_003564A0 */
extern s32 walker_step_in_place(struct Moby *);
/* Landing state: marks the robot as on the ground, plays sequence 8 and, when it finishes, goes
   to state 3 and returns 1. While still above the height at pvars +0x100 it steps in place. */
s32 megabot_land_update(struct Moby *moby) {
    struct MegabotLandVars *pvars = moby->pvar;

    if (moby_state_entered(moby)) {
        pvars->unk_350 = 0;
        pvars->unk_A4 = 0.5f;
        walker_set_params(moby, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
    }
    if (moby->cur_seq == 8 && (moby->anim_flags & 2)) {
        moby_set_state(moby, 3, -1);
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
        return 1;
    }
    if (pvars->unk_100 < moby->position.z) {
        walker_step_in_place(moby);
        return 0;
    }
    if (moby->cur_seq != 8) {
        moby_anim_blend_with_part(moby, pvars, 8, 0, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_003564A0 */

/* localdecomp:start func_L06_003565B8 */
/* Takeoff for a jump: on entry disarms, marks the robot airborne at height 2 and plays sequence
   6. When that finishes, goes to state 9 and returns 1. */
s32 megabot_jump_takeoff_update(struct Moby *moby) {
    struct MegabotJumpVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        pvars->unk_384 = 0;
        pvars->unk_350 = 1;
        pvars->unk_354 = 2.0f;
        pvars->unk_A4 = 0.15f;
        walker_set_params(moby, 0.004f, 0.20000002f, 0.010053097f, 0.25132743f);
        moby_anim_blend_with_part(moby, pvars, 6, 0, 10);
    }
    megabot_turret_center(moby, pvars);
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 9, -1);
        moby_anim_blend_with_part(moby, pvars, 7, 0, 5);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003565B8 */

/* localdecomp:start func_L06_003566B0 */
/* Jump flight: accelerates a velocity (pvars +0x110) towards a point ahead on the path, or the
   destination when nearly there. On arrival advances the segment, goes to state 3 or 10 and
   returns 1. */
s32 megabot_jump_update(struct Moby *moby) {
    extern f32 path_segment_distance_003566B0(void *, s32, f32, s32, f32);
    extern s32 spline_advance(void *, void *, s32 *, f32 *, f32, s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
    extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
    extern f32 vec_distance(void *, void *);
    extern void vec_clamp_length(void *, f32);
    extern f32 vec_length(void *);
    extern void path_point_along(void *, void *, s32, f32);
    struct MegabotJumpVars *pvars = moby->pvar;
    vu0_v4 to_ahead;
    vu0_v4 ahead_pos;
    vu0_v4 takeoff;
    vu0_v4 path_pos;
    vu0_v4 start_pos;
    vu0_v4 wanted_vel;
    vu0_v4 accel;
    s32 segment;
    f32 segment_dist;
    s32 near_takeoff;
    s32 segment_now;
    s32 last_segment;
    f32 heading;
    f32 f;
    f32 g;
    f32 h;
    f32 step;

    start_pos = moby->position;
    segment = pvars->key;
    segment_dist = pvars->offset_x;
    if (pvars->step < 0.0f) {
        step = -5.0f;
        if (-5.0f < pvars->step) {
            step = pvars->step;
        }
    } else {
        step = 5.0f;
        if (pvars->step < 5.0f) {
            step = pvars->step;
        }
    }
    spline_advance(pvars->path, &ahead_pos, &segment, &segment_dist, step, pvars->distance);
    vec_sub_ab(&to_ahead, &ahead_pos, &moby->position);
    to_ahead.z = 0.0f;
    vec_set_length(&to_ahead, &to_ahead, 1.0f);
    heading = fast_atan2(to_ahead.x, to_ahead.y);
    near_takeoff = megabot_path_takeoff_point(pvars, 0.0f <= pvars->step, segment, &takeoff);
    if (near_takeoff) {
        ahead_pos = takeoff;
    } else if (pvars->unk_36C != 0) {
        f = fabs_asm(pvars->step);
        if (f < 20.0f) {
            if (f < 10.0f) {
                ahead_pos = pvars->ahead_pos;
            } else {
                h = (f - 10.0f) / 10.0f;
                if (1.0f < h) {
                    h = 1.0f;
                } else if (h < 0.0f) {
                    h = 0.0f;
                }
                vec3_lerp(&ahead_pos, &pvars->ahead_pos, &ahead_pos, h);
                if (vec_distance_xy(&moby->position, &ahead_pos) < 0.75f) {
                    ahead_pos = pvars->ahead_pos;
                    path_locate(pvars->path, &moby->position, &pvars->key, &pvars->offset_x);
                    pvars->step = path_segment_distance_003566B0(pvars->path, pvars->key,
                                                            pvars->offset_x, pvars->from_offset,
                                                            pvars->to_offset);
                }
            }
        }
    }
    if (fabs_asm(step) < 5.001f) {
        ahead_pos.z += pvars->unk_354;
    }
    angle_approach(&moby->rotation.z, heading, pvars->goal, pvars->slew, pvars->accel, pvars->top, 0);
    if (ahead_pos.z < moby->position.z) {
        walker_step_with_params(moby, &ahead_pos, 0x515, heading, -1.0f, -1.0f, -1.0f);
    } else {
        f = vec_distance(&moby->position, &ahead_pos);
        pvars->distance2 = f;
        g = pvars->unk_A4;
        if (f <= g) {
            qzero(&wanted_vel);
        } else {
            h = sqrt_asm((f - g) * 2.0f * pvars->max_length2);
            if (pvars->unk_98 < h) {
                h = pvars->unk_98;
            }
            vec_sub_ab(&wanted_vel, &ahead_pos, &moby->position);
            vec_set_length(&wanted_vel, &wanted_vel, h);
        }
        vec_sub_ab(&accel, &wanted_vel, &pvars->unk_110);
        if (0.0f < vec3_dot(&wanted_vel, &pvars->unk_110)) {
            vec_clamp_length(&accel, pvars->max_length);
        } else {
            vec_clamp_length(&accel, pvars->max_length2);
        }
        vec_add_ba(&pvars->unk_110, &pvars->unk_110, &accel);
        pvars->length = vec_length(&pvars->unk_110);
        vec_add_ab(&moby->position, &moby->position, &pvars->unk_110);
        pvars->distance2 = vec_distance(&moby->position, &ahead_pos);
    }
    path_point_along(&path_pos, pvars->path, pvars->key, pvars->offset_x);
    h = vec3_dot(&moby->position, &to_ahead) - vec3_dot(&path_pos, &to_ahead);
    if (0.0f <= h) {
        f = pvars->step;
        if (0.0f < f) {
            f = f - h;
            pvars->step = f;
            if (f < 0.375f) {
                pvars->step = 0.375f;
            }
        } else {
            f = f + h;
            pvars->step = f;
            if (-0.375f < f) {
                pvars->step = -0.375f;
            }
            h = -h;
        }
        spline_advance(pvars->path, &ahead_pos, &pvars->key, &pvars->offset_x, h,
                          pvars->distance);
    }
    if (pvars->distance2 < pvars->unk_A4) {
        if (0.0f < pvars->step) {
            if (0.0f < pvars->offset_x) {
                segment_now = ++pvars->key;
                last_segment = *(s32 *)pvars->path - 1;
                if (last_segment < segment_now) {
                    pvars->key = last_segment;
                }
                pvars->offset_x = 0.0f;
            }
        } else if (0.0f < pvars->offset_x) {
            segment_now = --pvars->key;
            if (segment_now < 0) {
                pvars->key = 0;
            }
            pvars->offset_x = 0.0f;
        }
        if (near_takeoff != 0 && 0.75f < fabs_asm(pvars->step)) {
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 10, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003566B0 */
