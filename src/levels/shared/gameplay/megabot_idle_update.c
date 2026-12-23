#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/megabot_idle_update.h"
#include "vu0.h"
#include "common.h"

/* localdecomp:start func_L06_00354F18 */
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern void moby_anim_blend_with_part(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 t0);
extern s32 moby_substate_entered(void *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
/* Idle update. In mode 2 (pvars +0x26C) during sequences 2 and 0x11 it does the queued-action
   step and returns 1; otherwise picks sequence 1 or 2, snaps the moby to the ground and returns
   0. */
s32 megabot_idle_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 ground_z;
    if (*(s32 *)(pvars + 0x26C) == 2 && (moby[0x43] == 2 || moby[0x43] == 0x11)) {
        if ((moby[0x60] & 2) || moby[0x43] == 2) {
            if (*(s32 *)(pvars + 0x33C) != 0) {
                moby_anim_blend_with_part(moby, pvars, 0x11, 0, 10);
                *(s32 *)(pvars + 0x33C) = 0;
            } else if (0.0f < *(f32 *)(pvars + 0x338)) {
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
    } else if (moby[0x43] == 1 && (moby[0x60] & 2)) {
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
    }
    ground_z = raycast_down_height_front(moby + 0x10, 0, moby, 1.0f);
    if (0.0f < ground_z) {
        *(f32 *)(moby + 0x18) = ground_z;
    }
    return 0;
}
/* localdecomp:end func_L06_00354F18 */

/* localdecomp:start func_L06_003550B0 */
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern void moby_anim_blend_with_part(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 t0);
/* When the animation finishes, goes to state 1 substate 0 and raises the engage range (pvars
   +0x268) to at least midway between the two range values at +0x314 and +0x31C. Returns 1 then. */
s32 megabot_engage_range_after_anim(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    f32 mid_range;
    if (moby[96] & 2) {
        moby_set_state(moby, 1, 0);
        moby_anim_blend_with_part(moby, pvars, 0, 0, 0);
        mid_range = (*(f32 *)(pvars + 788) + *(f32 *)(pvars + 796)) * 0.5f;
        if (*(f32 *)(pvars + 616) < mid_range) {
            *(f32 *)(pvars + 616) = mid_range;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003550B0 */

/* localdecomp:start func_L06_00355148 */
extern void moby_anim_blend_with_part(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 t0);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern int moby_substate_entered(void *a0);
extern void megabot_set_path_distance(float f, void *a0, void *a1);

/* On entering the substate, sets the path distance from the queued value (pvars +0x338) and
   starts state 3. In state 15 it goes back to state 1 substate 5. Returns 1 when it changed
   state. */
int megabot_start_queued_walk(void *moby)
{
    char *pvars = *(char **)((char *)moby + 104);

    if (moby_substate_entered(moby)) {
        megabot_set_path_distance(*(float *)(pvars + 824), moby, pvars);
        *(int *)(pvars + 824) = 0;
        ((void (*)(void *a0, int a1, int a2))moby_set_state)(moby, 3, -1);
        return 1;
    }
    if (*(unsigned char *)((char *)moby + 32) == 15) {
        ((void (*)(void *a0, int a1, int a2))moby_set_state)(moby, 1, 5);
        ((void (*)(void *a0, void *a1, int a2, int a3, int t0))moby_anim_blend_with_part)(moby, pvars, 2, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355148 */

/* localdecomp:start func_L06_003551E8 */
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern s32 megabot_should_wake(u8 *a0, u8 *a1);
extern f32 spline_length_from(void *, f32, f32, f32, s32);
/* Patrol and engage check. Engages (state 1 substate 1) when the hero is in range and the robot
   is on the ground; state 15 goes to 16; otherwise, in states 1 and 4 to 14, sets a distance to
   travel along the path in the patrol direction (pvars +0x27C). */
s32 megabot_patrol_check(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 segment;

    if (*(s32 *)(pvars + 0x350) == 0 && megabot_should_wake(moby, pvars)) {
        moby_set_state(moby, 1, 1);
        return 1;
    }
    if (moby[0x20] == 15) {
        moby_set_state(moby, 16, -1);
        return 1;
    }
    if (moby[0x20] == 1 || (moby[0x20] >= 4 && moby[0x20] <= 14)) {
        segment = *(s32 *)(pvars + 0x344);
        *(f32 *)(pvars + 0x34C) = spline_length_from(*(void **)(pvars + 0x358), 0.0f,
                              segment + *(f32 *)(pvars + 0x348) / *(f32 *)((segment << 4) + *(u8 **)(pvars + 0x358) + 0x1C),
                              20.0f, *(s32 *)(pvars + 0x27C))
                          * *(s32 *)(pvars + 0x27C);
        if (moby[0x20] < 4 || moby[0x20] > 14) {
            moby_set_state(moby, 3, -1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_003551E8 */

/* localdecomp:start func_L06_003552F8 */
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 megabot_choose_path_destination(void *, void *);
extern void path_locate(void *, void *, void *, void *);
extern f32 path_segment_distance(void *, s32, s32, f32, f32);
extern void megabot_set_path_distance(float f, void *a0, void *a1);
extern vu0_v4 camera_vectors_megabot[];

/* Chooses where to move for a gun attack: tries up to 5 path destinations and scores each on
   line of sight, being in front of what is probably the camera, and distance from the target and
   from the robot. Then starts walking there (state 3) with state 0x12 queued. */
void megabot_choose_gun_position(u8 *moby, u8 *pvars, s32 target_segment, s32 target_point) {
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

    if (*(s32 *)(pvars + 0x270) != 0) {
        moby_set_state(moby, 0x12, -1);
        return;
    }
    best_dist = 0.0f;
    best_segment = -1;
    *(s32 *)(pvars + 0x4BC) = target_segment;
    *(s32 *)(pvars + 0x4C0) = target_point;
    best_score = 0;
    i = 0;
    while (i < 5) {
        result = megabot_choose_path_destination(pvars + 0x4B0, pvars + 0x4F0);
        if (result == 0) {
            moby_set_state(moby, 0x12, -1);
            return;
        }
        if (result < 0) {
            break;
        }
        eye = *(vu0_v4 *)(pvars + 0x4A0);
        score = 0;
        eye.z = raycast_down_height_front(&eye, 0, 0, 0.5f) + 5.0f;
        if (coll_line(&eye, pvars + 0x220, 2, moby, 0)) {
            score = 300;
        }
        vec_sub_ab(&to_point, pvars + 0x4A0, &camera_vectors_megabot[0]);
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
        if (*(s16 *)(pvars + 0x23C) != 0) {
            range_frac = (vec_distance_xy(moby + 0x10, pvars + 0x220) - *(f32 *)(pvars + 0x4C4)) /
                (*(f32 *)(pvars + 0x4C8) - *(f32 *)(pvars + 0x4C4));
            if (1.0f < range_frac) {
                range_frac = 1.0f;
            } else if (range_frac < 0.0f) {
                range_frac = 0.0f;
            }
            score += (s32)(range_frac * 100.0f);
        }
        if (5.0f < vec_distance_xy(moby + 0x10, pvars + 0x4A0)) {
            score += 150;
        }
        if (score >= 0x2EF) {
            break;
        }
        if (best_score < score) {
            best_score = score;
            best_pos = *(vu0_v4 *)(pvars + 0x4A0);
            best_dist = *(f32 *)(pvars + 0x368);
            best_segment = *(s32 *)(pvars + 0x364);
        }
        i++;
    }
    if (i == 5) {
        if (best_score <= 0) {
            moby_set_state(moby, 0x12, -1);
            return;
        }
        *(vu0_v4 *)(pvars + 0x4A0) = best_pos;
        *(f32 *)(pvars + 0x368) = best_dist;
        *(s32 *)(pvars + 0x364) = best_segment;
    }
    *(s32 *)(pvars + 0x36C) = 0x12;
    path_locate(*(void **)(pvars + 0x358), moby + 0x10, pvars + 0x344, pvars + 0x348);
    megabot_set_path_distance(path_segment_distance(*(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344), *(s32 *)(pvars + 0x364),
                                        *(f32 *)(pvars + 0x348), *(f32 *)(pvars + 0x368)),
                      moby, pvars);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L06_003552F8 */

/* localdecomp:start func_L06_00355610 */
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 megabot_choose_path_destination(void *, void *);
extern void path_locate(void *, void *, void *, void *);
extern f32 path_segment_distance(void *, s32, s32, f32, f32);
extern void megabot_set_path_distance(float f, void *a0, void *a1);
extern vu0_v4 camera_vectors_megabot[];

/* Like the gun position choice but without the line-of-sight test: scores up to 5 destinations
   on camera view and distances, then walks to the best (state 3) with state 0x17 queued, the
   mortar attack. */
void megabot_choose_mortar_position(u8 *moby, u8 *pvars, s32 target_segment, s32 target_point) {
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

    if (*(s32 *)(pvars + 0x270) != 0) {
        moby_set_state(moby, 0x17, -1);
        return;
    }
    best_dist = 0.0f;
    *(s32 *)(pvars + 0x4DC) = target_segment;
    *(s32 *)(pvars + 0x4E0) = target_point;
    best_score = 0;
    best_segment = 0;
    i = 0;
    while (i < 5) {
        result = megabot_choose_path_destination(pvars + 0x4D0, pvars + 0x4F0);
        if (result == 0) {
            moby_set_state(moby, 0x17, -1);
            return;
        }
        if (result < 0) {
            break;
        }
        vec_sub_ab(&to_point, pvars + 0x4A0, &camera_vectors_megabot[0]);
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
        if (*(s16 *)(pvars + 0x23C) != 0) {
            range_frac = (vec_distance_xy(moby + 0x10, pvars + 0x220) - *(f32 *)(pvars + 0x4C4)) /
                (*(f32 *)(pvars + 0x4C8) - *(f32 *)(pvars + 0x4C4));
            if (1.0f < range_frac) {
                range_frac = 1.0f;
            } else if (range_frac < 0.0f) {
                range_frac = 0.0f;
            }
            score = view_score + (s32)(range_frac * 100.0f);
        }
        if (16.0f < vec_distance_xy(moby + 0x10, pvars + 0x4A0)) {
            score += 150;
        }
        if (score >= 0x2EF) {
            break;
        }
        if (best_score < score) {
            best_score = score;
            best_pos = *(vu0_v4 *)(pvars + 0x4A0);
            best_dist = *(f32 *)(pvars + 0x368);
            best_segment = *(s32 *)(pvars + 0x364);
        }
        i++;
    }
    if (i == 5) {
        if (best_score <= 0) {
            moby_set_state(moby, 0x17, -1);
            return;
        }
        *(vu0_v4 *)(pvars + 0x4A0) = best_pos;
        *(f32 *)(pvars + 0x368) = best_dist;
        *(s32 *)(pvars + 0x364) = best_segment;
    }
    *(s32 *)(pvars + 0x36C) = 0x17;
    path_locate(*(void **)(pvars + 0x358), moby + 0x10, pvars + 0x344, pvars + 0x348);
    megabot_set_path_distance(path_segment_distance(*(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344), *(s32 *)(pvars + 0x364),
                                        *(f32 *)(pvars + 0x348), *(f32 *)(pvars + 0x368)),
                      moby, pvars);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L06_00355610 */

/* localdecomp:start func_L06_003558D0 */
#include "vu0.h"
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern void moby_anim_blend_with_part(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 t0);
extern f32 vec_distance_xy(void *, void *);
extern s32 timer_tick(void *);
extern void megabot_nearest_path_point(u8 *, u8 *, void *, s32 *, f32 *);
extern s32 megabot_mortar_allowed(u8 *, u8 *, s32, f32);
extern void megabot_choose_gun_position(u8 *a0, u8 *v, s32 a2, s32 a3);
extern void megabot_choose_mortar_position(u8 *a0, u8 *v, s32 a2, s32 a3);
extern s32 megabot_gun_volley_tick(u8 *, u8 *);
extern void megabot_set_gun_cooldown(u8 *, u8 *);
extern void megabot_set_turret_anim(u8 *, u8 *, s32, s32, s32);
extern s32 megabot_gun_ready(u8 *, u8 *);
extern void megabot_start_gun_volley(u8 *, u8 *);

/* Decision step. Starts the queued attack after state 15; when its timer expires in states 1,
   0x16 or 0x1D picks a gun or mortar position from the path distance to the target, or waits;
   and runs the gun volley while the part plays sequence 0xB. Returns 1 when it changed state. */
s32 megabot_think(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 target_point;
    s32 target_segment;
    f32 target_off_path;
    f32 target_dist;
    s32 no_position;
    s32 queued_state;

    if (moby[0x20] == 15) {
        queued_state = *(s32 *)(pvars + 0x36C);
        if (queued_state == 0x17) {
            if (vec_distance_xy(moby + 0x10, pvars + 0x220) < *(f32 *)(pvars + 0x318) * 0.75f) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, *(s32 *)(pvars + 0x36C), -1);
            }
            *(s32 *)(pvars + 0x36C) = 0;
            return 1;
        }
        if (queued_state != 0) {
            moby_set_state(moby, queued_state, -1);
            *(s32 *)(pvars + 0x36C) = 0;
            return 1;
        }
        moby_set_state(moby, 1, -1);
    }
    if (moby[0x20] == 1 || moby[0x20] == 0x16 || moby[0x20] == 0x1D) {
        if (!timer_tick(pvars + 0x330)) {
            return 0;
        }
        *(s32 *)(pvars + 0x330) = 0x1E;
        no_position = 0;
        if (*(s16 *)(pvars + 0x23C) == 0) {
            no_position = 1;
        } else {
            target_dist = vec_distance_xy(moby + 0x10, pvars + 0x220);
            megabot_nearest_path_point(moby, pvars, &target_point, &target_segment, &target_off_path);
            if (*(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x304) < target_off_path) {
                no_position = 1;
            } else if (*(f32 *)(pvars + 0x31C) < target_dist) {
                if (target_off_path < *(f32 *)(pvars + 0x314) + *(f32 *)(pvars + 0x304) && !megabot_mortar_allowed(moby, pvars, 0, target_dist)) {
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
            if (*(s32 *)(pvars + 0x334) == 0) {
                *(s32 *)(pvars + 0x334) = 0xF;
            }
            if (timer_tick(pvars + 0x334)) {
                moby_set_state(moby, 1, 2);
                moby_anim_blend_with_part(moby, pvars, 4, 0, 10);
                return 1;
            }
        } else {
            *(s32 *)(pvars + 0x334) = 0;
        }
        if (moby[0x20] == 0x16 || moby[0x20] == 0x1D) {
            moby_set_state(moby, 1, -1);
        }
        if (moby[0x20] == 1) {
            return 1;
        }
    }
    if ((*(s32 *)(pvars + 0x36C) == 0x12 && *(s32 *)(pvars + 0x384) != 0) ||
        (moby[0x20] == 0x12 && (*(u8 **)(pvars + 0x260))[0x43] == 0xB)) {
        if ((*(u8 **)(pvars + 0x260))[0x43] == 0xB) {
            megabot_gun_volley_tick(moby, pvars);
            if (*(s32 *)(pvars + 0x35C) < 0) {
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
extern s32 megabot_path_takeoff_point(u8 *, s32, s32, void *);
/* `path_segment_distance` with its arguments in its own order: segment, t, key, yaw (as L06_00356C80.c calls it) */
extern f32 path_segment_distance_00355C20(void *, s32, f32, s32, f32);

/* Ground movement decisions along the path: handles the change between raised and ground
   stretches, arrival, and whether the next step is a takeoff or landing, and switches state to
   match. Returns 1. */
s32 megabot_path_decide(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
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

    if (*(s32 *)(pvars + 0x36C) != 0x12 && *(s32 *)(pvars + 0x384) != 0) {
        moby_set_state(moby, 0xC, -1);
        return 1;
    }
    if (*(s32 *)(pvars + 0x350) == megabot_path_takeoff_point(pvars, 0, *(s32 *)(pvars + 0x344), &takeoff)) {
        path_locate(*(void **)(pvars + 0x358), moby + 0x10, pvars + 0x344, pvars + 0x348);
    }
    forward = 0.0f <= *(f32 *)(pvars + 0x34C);
    if (0.0f <= *(f32 *)(pvars + 0x34C)) {
        if (*(s32 *)(pvars + 0x344) < **(s32 **)(pvars + 0x358) - 1 &&
            megabot_path_takeoff_point(pvars, forward, *(s32 *)(pvars + 0x344), &takeoff) &&
            !megabot_path_takeoff_point(pvars, forward, *(s32 *)(pvars + 0x344) + 1, &takeoff)) {
            *(f32 *)(pvars + 0x348) = 0.0f;
            *(s32 *)(pvars + 0x344) = *(s32 *)(pvars + 0x344) + 1;
        }
    } else {
        if (*(s32 *)(pvars + 0x344) > 0 &&
            megabot_path_takeoff_point(pvars, forward, *(s32 *)(pvars + 0x344), &takeoff) &&
            !megabot_path_takeoff_point(pvars, forward, *(s32 *)(pvars + 0x344) - 1, &takeoff)) {
            *(f32 *)(pvars + 0x348) = 0.0f;
            *(s32 *)(pvars + 0x344) = *(s32 *)(pvars + 0x344) - 1;
        }
    }
    if (fabs_asm(*(f32 *)(pvars + 0x34C)) < 0.75f) {
        moby_set_state(moby, 0xF, -1);
        return 1;
    }
    if (*(s32 *)(pvars + 0x36C) != 0 && vec_distance_xy(pvars + 0x4A0, moby + 0x10) < *(f32 *)(pvars + 0xA4)) {
        moby_set_state(moby, 0xF, -1);
        return 1;
    }
    if (*(s32 *)(pvars + 0x350) != 0) {
        moby_set_state(moby, 6, -1);
        return 1;
    }
    if (megabot_path_takeoff_point(pvars, forward, *(s32 *)(pvars + 0x344), &takeoff)) {
        megabot_path_takeoff_point(pvars, forward ^ 1, *(s32 *)(pvars + 0x344), &other_takeoff);
        path_locate(*(void **)(pvars + 0x358), &other_takeoff, &other_segment, &other_dist);
        other_distance = path_segment_distance_00355C20(*(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344), *(f32 *)(pvars + 0x348), other_segment, other_dist);
        megabot_path_takeoff_point(pvars, forward, *(s32 *)(pvars + 0x344), &takeoff);
        path_locate(*(void **)(pvars + 0x358), &takeoff, &takeoff_segment, &takeoff_dist);
        takeoff_distance = path_segment_distance_00355C20(*(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344), *(f32 *)(pvars + 0x348), takeoff_segment, takeoff_dist);
        if (fabs_asm(other_distance) < fabs_asm(takeoff_distance)) {
            if (*(s32 *)(pvars + 0x36C) == 0x12 && *(s32 *)(pvars + 0x384) == 0) {
                moby_set_state(moby, 0xB, -1);
                return 1;
            }
            moby_set_state(moby, 4, -1);
        }
        health_frac = *(f32 *)(pvars + 0x30) / *(s16 *)(pvars + 0x34) - 0.001f;
        if (*(s32 *)(pvars + 0x36C) != 0 && *(f32 *)(pvars + 0x308) < health_frac) {
            *(f32 *)(pvars + 0x34C) = 0.0f;
            moby_set_state(moby, 0xF, -1);
            return 1;
        }
        if (*(s32 *)(pvars + 0x384) != 0) {
            moby_set_state(moby, 0xC, -1);
        } else {
            moby_set_state(moby, 5, -1);
        }
    } else {
        if (*(s32 *)(pvars + 0x36C) == 0x12 && *(s32 *)(pvars + 0x384) == 0) {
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
extern f32 megabot_path_marker_value(u8 *, s32);
/* Takeoff onto a raised stretch: on entry marks the robot airborne, takes the height from the
   path marker and plays sequence 6. When that finishes, goes to state 6 and returns 1. */
s32 megabot_takeoff_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0x350) = 1;
        *(f32 *)(pvars + 0x354) = megabot_path_marker_value(pvars, *(s32 *)(pvars + 0x344));
        *(f32 *)(pvars + 0xA4) = 0.15f;
        walker_set_params(moby, 0.004f, 0.20000002f, 0.010053097f, 0.25132743f);
        moby_anim_blend_with_part(moby, pvars, 6, 0, 10);
    }
    megabot_turret_center(moby, pvars);
    if (moby[0x60] & 2) {
        moby_set_state(moby, 6, -1);
        moby_anim_blend_with_part(moby, pvars, 7, 0, 5);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00355F90 */

/* localdecomp:start func_L06_00356088 */
#include "vu0.h"

extern void moby_set_state_00356088(u8 *a0, s32 a1, s32 a2);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern s32 megabot_turret_center_00356088(u8 *, u8 *);
extern s32 spline_advance_00356088(void *, void *, s32 *, f32 *, f32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern s32 megabot_path_landing_point(u8 *, s32, s32, void *, s32 *);
extern f32 path_segment_distance_00356088(void *, s32, s32, f32, f32);
extern f32 angle_approach_00356088(void *, f32, void *, f32, f32, f32, s32);
extern s32 walker_step_with_params_00356088(void *, void *, s32, f32, f32, f32, f32);
extern void path_point_along_00356088(u8 *, s32 *, s32);
extern f32 vec3_dot(void *, void *);

typedef struct {
    s32 k;
    f32 f;
} MegabotFlightMarker;
typedef struct {
    u8 pad[0x280];
    MegabotFlightMarker n[0x18];
    s32 x340;
    s32 key;
    f32 off;
    f32 f;
} MegabotFlightPvars;

/* Flight along a raised stretch of path, turning towards the point ahead. A jump marker (value
   below -2) sets up state 9 and returns 2; on reaching the point it goes to state 3 or 7 and
   returns 1; otherwise returns 0. */
s32 megabot_fly_path_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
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
    segment = ((MegabotFlightPvars *)pvars)->key;
    segment_dist = ((MegabotFlightPvars *)pvars)->off;
    look_ahead = 5.0f;
    if (((MegabotFlightPvars *)pvars)->f < 0.0f) look_ahead = -5.0f;
    path_result = spline_advance_00356088(*(void **)(pvars + 0x358), &ahead_pos, &segment, &segment_dist, look_ahead, *(s32 *)(pvars + 0x340));
    vec_sub_ab(&to_ahead, &ahead_pos, moby + 0x10);
    to_ahead.z = 0.0f;
    vec_set_length(&to_ahead, &to_ahead, 1.0f);
    heading = fast_atan2(to_ahead.x, to_ahead.y);
    if (megabot_path_landing_point(pvars, 0.0f <= *(f32 *)(pvars + 0x34C), segment, &landing, &marker_index)) {
        if (((MegabotFlightPvars *)pvars)->n[marker_index].f < -2.0f) {
            *(f32 *)(pvars + 0x34C) = path_segment_distance_00356088(*(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344), ((MegabotFlightPvars *)pvars)->n[marker_index].k,
                                  *(f32 *)(pvars + 0x348), 0.0f);
            if (*(f32 *)(pvars + 0x34C) < 0.0f) {
                *(f32 *)(pvars + 0x34C) += ((MegabotFlightPvars *)pvars)->n[marker_index].f;
            } else {
                *(f32 *)(pvars + 0x34C) -= ((MegabotFlightPvars *)pvars)->n[marker_index].f;
            }
            segment = *(s32 *)(pvars + 0x344);
            segment_dist = *(f32 *)(pvars + 0x348);
            spline_advance_00356088(*(void **)(pvars + 0x358), &ahead_pos, &segment, &segment_dist, *(f32 *)(pvars + 0x34C), *(s32 *)(pvars + 0x340));
            *(vu0_v4 *)(pvars + 0x4A0) = ahead_pos;
            moby_set_state_00356088(moby, 9, -1);
            return 2;
        }
        ahead_pos = landing;
        ahead_pos.z = raycast_down_height_front(&landing, 0, moby, 0.5f);
    } else {
        ahead_pos.z += *(f32 *)(pvars + 0x354);
    }
    angle_approach_00356088(moby + 0xF8, heading, pvars + 0x124, *(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x88), *(f32 *)(pvars + 0x8C), 0);
    walker_step_with_params_00356088(moby, &ahead_pos, 0x515, heading, -1.0f, -1.0f, -1.0f);
    ((void (*)(void *, void *, s32, f32))path_point_along_00356088)(&path_pos, *(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344),
                                                           *(f32 *)(pvars + 0x348));
    overshoot = vec3_dot(moby + 0x10, &to_ahead) - vec3_dot(&path_pos, &to_ahead);
    if (0.0f <= overshoot) {
        distance_left = *(f32 *)(pvars + 0x34C);
        if (0.0f < distance_left) {
            distance_left = distance_left - overshoot;
            *(f32 *)(pvars + 0x34C) = distance_left;
            if (distance_left < 0.375f) *(f32 *)(pvars + 0x34C) = 0.375f;
        } else {
            distance_left = distance_left + overshoot;
            *(f32 *)(pvars + 0x34C) = distance_left;
            if (-0.375f < distance_left) *(f32 *)(pvars + 0x34C) = -0.375f;
            overshoot = -overshoot;
        }
        spline_advance_00356088(*(void **)(pvars + 0x358), &ahead_pos, (s32 *)(pvars + 0x344), (f32 *)(pvars + 0x348),
                          overshoot, *(s32 *)(pvars + 0x340));
    }
    if (*(f32 *)(pvars + 0x13C) < *(f32 *)(pvars + 0xA4)) {
        if (0.0f < *(f32 *)(pvars + 0x34C)) {
            if (0.0f < *(f32 *)(pvars + 0x348)) {
                *(s32 *)(pvars + 0x344) += 1;
                last_segment = **(s32 **)(pvars + 0x358) - 1;
                if (last_segment < *(s32 *)(pvars + 0x344)) *(s32 *)(pvars + 0x344) = last_segment;
                *(f32 *)(pvars + 0x348) = 0.0f;
            }
        } else if (0.0f < *(f32 *)(pvars + 0x348)) {
            *(s32 *)(pvars + 0x344) -= 1;
            if (*(s32 *)(pvars + 0x344) < 0) *(s32 *)(pvars + 0x344) = 0;
            *(f32 *)(pvars + 0x348) = 0.0f;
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
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_step_in_place(u8 *);
/* Landing state: marks the robot as on the ground, plays sequence 8 and, when it finishes, goes
   to state 3 and returns 1. While still above the height at pvars +0x100 it steps in place. */
s32 megabot_land_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0x350) = 0;
        *(f32 *)(pvars + 0xA4) = 0.5f;
        walker_set_params(moby, 0.0056000003f, 0.10000001f, 0.010053097f, 0.25132743f);
    }
    if (moby[0x43] == 8 && (moby[0x60] & 2)) {
        moby_set_state(moby, 3, -1);
        moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
        return 1;
    }
    if (*(f32 *)(pvars + 0x100) < *(f32 *)(moby + 0x18)) {
        walker_step_in_place(moby);
        return 0;
    }
    if (moby[0x43] != 8) {
        moby_anim_blend_with_part(moby, pvars, 8, 0, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_003564A0 */

/* localdecomp:start func_L06_003565B8 */
extern void walker_set_params(void *, f32, f32, f32, f32);
/* Takeoff for a jump: on entry disarms, marks the robot airborne at height 2 and plays sequence
   6. When that finishes, goes to state 9 and returns 1. */
s32 megabot_jump_takeoff_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0x384) = 0;
        *(s32 *)(pvars + 0x350) = 1;
        *(f32 *)(pvars + 0x354) = 2.0f;
        *(f32 *)(pvars + 0xA4) = 0.15f;
        walker_set_params(moby, 0.004f, 0.20000002f, 0.010053097f, 0.25132743f);
        moby_anim_blend_with_part(moby, pvars, 6, 0, 10);
    }
    megabot_turret_center(moby, pvars);
    if (moby[0x60] & 2) {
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
s32 megabot_jump_update(u8 *moby) {
    extern f32 path_segment_distance_003566B0(void *, s32, f32, s32, f32);
    extern s32 spline_advance(void *, void *, s32 *, f32 *, f32, s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
    extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
    extern f32 vec_distance(void *, void *);
    extern void vec_clamp_length(void *, f32);
    extern f32 vec_length(void *);
    extern void path_point_along(void *, void *, s32, f32);
    u8 *pvars = *(u8 **)(moby + 0x68);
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

    start_pos = *(vu0_v4 *)(moby + 0x10);
    segment = ((MegabotFlightPvars *)pvars)->key;
    segment_dist = ((MegabotFlightPvars *)pvars)->off;
    if (((MegabotFlightPvars *)pvars)->f < 0.0f) {
        step = -5.0f;
        if (-5.0f < ((MegabotFlightPvars *)pvars)->f) {
            step = ((MegabotFlightPvars *)pvars)->f;
        }
    } else {
        step = 5.0f;
        if (((MegabotFlightPvars *)pvars)->f < 5.0f) {
            step = ((MegabotFlightPvars *)pvars)->f;
        }
    }
    spline_advance(*(void **)(pvars + 0x358), &ahead_pos, &segment, &segment_dist, step, *(s32 *)(pvars + 0x340));
    vec_sub_ab(&to_ahead, &ahead_pos, moby + 0x10);
    to_ahead.z = 0.0f;
    vec_set_length(&to_ahead, &to_ahead, 1.0f);
    heading = fast_atan2(to_ahead.x, to_ahead.y);
    near_takeoff = megabot_path_takeoff_point(pvars, 0.0f <= *(f32 *)(pvars + 0x34C), segment, &takeoff);
    if (near_takeoff) {
        ahead_pos = takeoff;
    } else if (*(s32 *)(pvars + 0x36C) != 0) {
        f = fabs_asm(*(f32 *)(pvars + 0x34C));
        if (f < 20.0f) {
            if (f < 10.0f) {
                ahead_pos = *(vu0_v4 *)(pvars + 0x4A0);
            } else {
                h = (f - 10.0f) / 10.0f;
                if (1.0f < h) {
                    h = 1.0f;
                } else if (h < 0.0f) {
                    h = 0.0f;
                }
                vec3_lerp(&ahead_pos, pvars + 0x4A0, &ahead_pos, h);
                if (vec_distance_xy(moby + 0x10, &ahead_pos) < 0.75f) {
                    ahead_pos = *(vu0_v4 *)(pvars + 0x4A0);
                    path_locate(*(void **)(pvars + 0x358), moby + 0x10, pvars + 0x344, pvars + 0x348);
                    *(f32 *)(pvars + 0x34C) = path_segment_distance_003566B0(*(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344),
                                                            *(f32 *)(pvars + 0x348), *(s32 *)(pvars + 0x364),
                                                            *(f32 *)(pvars + 0x368));
                }
            }
        }
    }
    if (fabs_asm(step) < 5.001f) {
        ahead_pos.z += *(f32 *)(pvars + 0x354);
    }
    angle_approach(moby + 0xF8, heading, pvars + 0x124, *(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x88), *(f32 *)(pvars + 0x8C), 0);
    if (ahead_pos.z < *(f32 *)(moby + 0x18)) {
        walker_step_with_params(moby, &ahead_pos, 0x515, heading, -1.0f, -1.0f, -1.0f);
    } else {
        f = vec_distance(moby + 0x10, &ahead_pos);
        *(f32 *)(pvars + 0x13C) = f;
        g = *(f32 *)(pvars + 0xA4);
        if (f <= g) {
            qzero(&wanted_vel);
        } else {
            h = sqrt_asm((f - g) * 2.0f * *(f32 *)(pvars + 0x94));
            if (*(f32 *)(pvars + 0x98) < h) {
                h = *(f32 *)(pvars + 0x98);
            }
            vec_sub_ab(&wanted_vel, &ahead_pos, moby + 0x10);
            vec_set_length(&wanted_vel, &wanted_vel, h);
        }
        vec_sub_ab(&accel, &wanted_vel, pvars + 0x110);
        if (0.0f < vec3_dot(&wanted_vel, pvars + 0x110)) {
            vec_clamp_length(&accel, *(f32 *)(pvars + 0x90));
        } else {
            vec_clamp_length(&accel, *(f32 *)(pvars + 0x94));
        }
        vec_add_ba(pvars + 0x110, pvars + 0x110, &accel);
        *(f32 *)(pvars + 0x120) = vec_length(pvars + 0x110);
        vec_add_ab(moby + 0x10, moby + 0x10, pvars + 0x110);
        *(f32 *)(pvars + 0x13C) = vec_distance(moby + 0x10, &ahead_pos);
    }
    path_point_along(&path_pos, *(void **)(pvars + 0x358), *(s32 *)(pvars + 0x344), *(f32 *)(pvars + 0x348));
    h = vec3_dot(moby + 0x10, &to_ahead) - vec3_dot(&path_pos, &to_ahead);
    if (0.0f <= h) {
        f = *(f32 *)(pvars + 0x34C);
        if (0.0f < f) {
            f = f - h;
            *(f32 *)(pvars + 0x34C) = f;
            if (f < 0.375f) {
                *(f32 *)(pvars + 0x34C) = 0.375f;
            }
        } else {
            f = f + h;
            *(f32 *)(pvars + 0x34C) = f;
            if (-0.375f < f) {
                *(f32 *)(pvars + 0x34C) = -0.375f;
            }
            h = -h;
        }
        spline_advance(*(void **)(pvars + 0x358), &ahead_pos, (s32 *)(pvars + 0x344), (f32 *)(pvars + 0x348), h,
                          *(s32 *)(pvars + 0x340));
    }
    if (*(f32 *)(pvars + 0x13C) < *(f32 *)(pvars + 0xA4)) {
        if (0.0f < *(f32 *)(pvars + 0x34C)) {
            if (0.0f < *(f32 *)(pvars + 0x348)) {
                segment_now = ++*(s32 *)(pvars + 0x344);
                last_segment = **(s32 **)(pvars + 0x358) - 1;
                if (last_segment < segment_now) {
                    *(s32 *)(pvars + 0x344) = last_segment;
                }
                *(f32 *)(pvars + 0x348) = 0.0f;
            }
        } else if (0.0f < *(f32 *)(pvars + 0x348)) {
            segment_now = --*(s32 *)(pvars + 0x344);
            if (segment_now < 0) {
                *(s32 *)(pvars + 0x344) = 0;
            }
            *(f32 *)(pvars + 0x348) = 0.0f;
        }
        if (near_takeoff != 0 && 0.75f < fabs_asm(*(f32 *)(pvars + 0x34C))) {
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 10, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_003566B0 */
