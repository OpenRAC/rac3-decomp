#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/variants/levels/shared/gameplay/navigation/nav_find_waypoint.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

LINKER_REMNANT("asm/levels", func_L01_00457F00);

/* localdecomp:start func_L01_00457F20 */
extern s32 hero_moby_l01[];
extern u8 coll_result[];
extern s32 coll_hit_moby[];
extern vu0_v4 coll_hit_point_l01;

extern struct DamageRecord *moby_damage_record(s32);
extern f32 vec_length_xy(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
/* Declared without a prototype: the file's later functions prototype it with their own GatlingVec4 / moby types. */
extern s32 coll_line();
extern s32 collision_hit_material();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NavFindWaypointNavProfile;


typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ void *profile;
} ProbeVars;

/* Finds a waypoint towards the goal that avoids walls: keeps the direct line when it is clear,
   else tries headings 10 to 90 degrees to either side, optionally requiring suitable ground
   below. If none is clear it may fall back to the best point found. */
void nav_find_waypoint(struct Moby *moby, struct NavGoal *goal, s32 require_ground, s32 require_material, f32 min_step) {
    vu0_v4 from_point;
    vu0_v4 goal_point;
    vu0_v4 candidate;
    vu0_v4 sp30;
    vu0_v4 sp40;
    vu0_v4 coll_hit_point_l;
    vu0_v4 sp60;
    vu0_v4 sp70;
    vu0_v4 sp80;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 length;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 distance;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f20_7;
    f32 temp_f20_8;
    f32 swing;
    f32 swing_other;
    f32 goal_yaw;
    f32 step_length;
    f32 swing_degrees;
    s16 oclass;
    s32 temp_a0_2;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 direct_ok;
    long var_s0_2; /* the miss blocks' ok flags are long: retail sets them with addiu/movz, an int folds into sltu */
    s32 var_s0_3;
    long var_s0_4;
    s32 var_s0_5;
    s32 blocked;
    NavFindWaypointNavProfile *nav_profile;
    struct DamageRecord *var_a1;
    struct CollResult *hit_info;

    nav_profile = ((ProbeVars *)moby->pvar)->profile;
    if (nav_profile != 0) {
        goal_point = goal->goal;
        goal->waypoint = goal_point;
        from_point = moby->position;
        oclass = moby->oclass;
        if (oclass == 0x16E4 || oclass == 0x16BD) {
            from_point.z += 0.25f;
            goal_point.z += 0.25f;
        } else {
            from_point.z += nav_profile->unk_08;
            goal_point.z += nav_profile->unk_08;
        }
        temp_a0_2 = goal->goal_moby;
        var_a1 = 0;
        if (temp_a0_2 != 0) {
            var_a1 = moby_damage_record(temp_a0_2);
        }
        if ((goal->goal_moby != hero_moby_l01[0]) && (var_a1 != 0)) {
            goal_point.z += var_a1->aim_height;
        }
        if ((coll_line(&from_point, &goal_point, 0x10, moby, 0) == 0) || ((temp_v1 = coll_hit_moby[0], (temp_v1 != 0)) && (temp_v1 == (s32)goal->goal_moby))) {
            direct_ok = 1;
            if (require_ground != 0) {
                candidate = moby->matrix[0];
                vec_set_length(&candidate, &candidate, 3.0f);

                vec_add_ab(&candidate, &candidate, &moby->position);
                sp30 = candidate;
                sp40 = candidate;
                sp30.z += 1.0f;
                sp40.z -= 3.0f;
                direct_ok = (coll_line(&sp30, &sp40, 0x20, moby, 0) == 0) ? 0 : direct_ok;
            }
            if (require_material != 0) {
                candidate = moby->matrix[0];
                vec_set_length(&candidate, &candidate, 3.0f);

                vec_add_ab(&candidate, &candidate, &moby->position);
                sp30 = candidate;
                sp40 = candidate;
                sp30.z += 1.0f;
                sp40.z -= 3.0f;
                if (coll_line(&sp30, &sp40, 0, moby, 0) != 0) {
                    direct_ok = (collision_hit_material() == 0) ? 0 : direct_ok;
                }
            }
            if (direct_ok != 0) {
                return;
            }
        }

        hit_info = coll_result;

        for (swing_degrees = 10.0f; swing_degrees <= 90.0f; swing_degrees += 10.0f) {
            vec_sub_ab(&sp30, &goal_point, &from_point);
            goal_yaw = fast_atan2(sp30.x, sp30.y);
            step_length = vec_length_xy(&sp30);
            if (step_length < min_step) {
                step_length = min_step;
            }

            swing = swing_degrees * 0.017453292f;
            temp_f0 = fast_cos(angle_add(swing, goal_yaw)) * step_length;
            candidate.x = temp_f0;
            temp_f0_2 = fast_sin(angle_add(swing, goal_yaw)) * step_length;
            candidate.z = 0.0f;
            candidate.y = temp_f0_2;

            vec_add_ab(&candidate, &from_point, &candidate);
            if (candidate.x < 0.0f) {
                candidate.x = 0.5f;
            }
            if (candidate.y < 0.0f) {
                candidate.y = 0.5f;
            }
            if (candidate.z < 0.0f) {
                candidate.z = 0.5f;
            }
            blocked = 1;
            if (coll_line(&from_point, &candidate, 0x10, moby, 0) == 0) {
                blocked = 0;
                var_s0_2 = 0;
                if (require_ground != 0) {
                    var_s0_2 = 1;
                    temp_f20 = step_length * 0.5f;
                    sp40.x = fast_cos(angle_add(swing, goal_yaw)) * temp_f20;
                    temp_f0_3 = fast_sin(angle_add(swing, goal_yaw)) * temp_f20;
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_3;

                    vec_add_ab(&sp40, &from_point, &sp40);
                    coll_hit_point_l = candidate;
                    sp60 = candidate;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_2 = (coll_line(&coll_hit_point_l, &sp60, 0x20, moby, 0) == 0) ? 0 : var_s0_2;
                    coll_hit_point_l = sp40;
                    sp60 = sp40;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_2 = (coll_line(&coll_hit_point_l, &sp60, 0x20, moby, 0) == 0) ? 0 : var_s0_2;
                }
                if (require_material != 0) {
                    sp40.x = 2.0f * fast_cos(angle_add(swing, goal_yaw));
                    temp_f0_4 = 2.0f * fast_sin(angle_add(swing, goal_yaw));
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_4;

                    vec_add_ab(&sp40, &from_point, &sp40);
                    coll_hit_point_l = candidate;
                    sp60 = candidate;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (coll_line(&coll_hit_point_l, &sp60, 0, moby, 0) != 0) {
                        var_s0_2 = (collision_hit_material() != 0) ? 1 : var_s0_2;
                    }
                    coll_hit_point_l = sp40;
                    sp60 = sp40;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (coll_line(&coll_hit_point_l, &sp60, 0, moby, 0) != 0) {
                        var_s0_2 = (collision_hit_material() == 0) ? 0 : var_s0_2;
                    }
                }
                if (!require_ground && !require_material) {
                    var_s0_2 = 1;
                }
                if (var_s0_2 != 0) {
                    goal->waypoint = candidate;
                    return;
                }
            } else {
                temp_v1_3 = (s32)hit_info->moby;
                if ((temp_v1_3 != 0) && (temp_v1_3 == (s32)goal->goal_moby)) {
                    goal->waypoint = candidate;
                }
            }
            if (blocked != 0) {
                var_s0_3 = 1;
                vec_sub_ab(&sp40, &moby->position, &coll_hit_point_l01);
                coll_hit_point_l = coll_hit_point_l01;
                if (require_ground != 0) {
                    temp_f20_2 = step_length * 0.5f;
                    sp60.x = fast_cos(angle_add(swing, goal_yaw)) * temp_f20_2;
                    temp_f0_5 = fast_sin(angle_add(swing, goal_yaw)) * temp_f20_2;
                    sp60.z = 0;
                    sp60.y = temp_f0_5;

                    vec_add_ab(&sp60, &from_point, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    var_s0_3 = (coll_line(&sp70, &sp80, 0x20, moby, 0) == 0) ? 0 : var_s0_3;
                }
                if (require_material != 0) {
                    temp_f20_3 = step_length * 0.5f;
                    sp60.x = fast_cos(angle_add(swing, goal_yaw)) * temp_f20_3;
                    temp_f0_6 = fast_sin(angle_add(swing, goal_yaw)) * temp_f20_3;
                    sp60.z = 0.0f;
                    sp60.y = temp_f0_6;

                    vec_add_ab(&sp60, &from_point, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    if (coll_line(&sp70, &sp80, 0, moby, 0) != 0) {
                        var_s0_3 = (collision_hit_material() == 0) ? 0 : var_s0_3;
                    }
                }
                if (var_s0_3 != 0) {
                    temp_f0_7 = vec_length_xy(&sp40);
                    if ((goal->best_length < temp_f0_7) && (swing_degrees < 60.0f)) {
                        distance = vec_distance_xy(&coll_hit_point_l01, &goal->goal);
                        if (distance < vec_distance_xy(&goal->best_point, &goal->goal)) {
                            goal->best_length = temp_f0_7;
                            goal->best_point = coll_hit_point_l;
                        }
                    }
                }
            }
            swing_other = -(swing_degrees * 0.017453292f);
            temp_f0_8 = fast_cos(angle_add(swing_other, goal_yaw)) * step_length;
            candidate.x = temp_f0_8;
            temp_f0_9 = fast_sin(angle_add(swing_other, goal_yaw)) * step_length;
            candidate.z = 0.0f;
            candidate.y = temp_f0_9;

            vec_add_ab(&candidate, &from_point, &candidate);
            if (candidate.x < 0.0f) {
                candidate.x = 0.5f;
            }
            if (candidate.y < 0.0f) {
                candidate.y = 0.5f;
            }
            if (candidate.z < 0.0f) {
                candidate.z = 0.5f;
            }
            blocked = 1;
            if (coll_line(&from_point, &candidate, 0x10, moby, 0) == 0) {
                blocked = 0;
                var_s0_4 = 0;
                if (require_ground != 0) {
                    var_s0_4 = 1;
                    temp_f20_5 = step_length * 0.5f;
                    sp40.x = fast_cos(angle_add(swing_other, goal_yaw)) * temp_f20_5;
                    temp_f0_10 = fast_sin(angle_add(swing_other, goal_yaw)) * temp_f20_5;
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_10;

                    vec_add_ab(&sp40, &from_point, &sp40);
                    coll_hit_point_l = candidate;
                    sp60 = candidate;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_4 = (coll_line(&coll_hit_point_l, &sp60, 0x20, moby, 0) == 0) ? 0 : var_s0_4;
                    coll_hit_point_l = sp40;
                    sp60 = sp40;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_4 = (coll_line(&coll_hit_point_l, &sp60, 0x20, moby, 0) == 0) ? 0 : var_s0_4;
                }
                if (require_material != 0) {
                    sp40.x = 2.0f * fast_cos(angle_add(swing_other, goal_yaw));
                    temp_f0_11 = 2.0f * fast_sin(angle_add(swing_other, goal_yaw));
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_11;

                    vec_add_ab(&sp40, &from_point, &sp40);
                    coll_hit_point_l = candidate;
                    sp60 = candidate;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (coll_line(&coll_hit_point_l, &sp60, 0, moby, 0) != 0) {
                        var_s0_4 = (collision_hit_material() != 0) ? 1 : var_s0_4;
                    }
                    coll_hit_point_l = sp40;
                    sp60 = sp40;
                    coll_hit_point_l.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (coll_line(&coll_hit_point_l, &sp60, 0, moby, 0) != 0) {
                        var_s0_4 = (collision_hit_material() == 0) ? 0 : var_s0_4;
                    }
                }
                if (!require_ground && !require_material) {
                    var_s0_4 = 1;
                }
                if (var_s0_4 != 0) {
                    goal->waypoint = candidate;
                    return;
                }
            } else {
                temp_v1_5 = (s32)hit_info->moby;
                if ((temp_v1_5 != 0) && (temp_v1_5 == (s32)goal->goal_moby)) {
                    goal->waypoint = candidate;
                }
            }
            if (blocked != 0) {
                var_s0_5 = 1;
                vec_sub_ab(&sp40, &moby->position, &coll_hit_point_l01);
                coll_hit_point_l = coll_hit_point_l01;
                if (require_ground != 0) {
                    temp_f20_6 = step_length * 0.5f;
                    sp60.x = fast_cos(angle_add(swing_other, goal_yaw)) * temp_f20_6;
                    temp_f0_12 = fast_sin(angle_add(swing_other, goal_yaw)) * temp_f20_6;
                    sp60.z = 0;
                    sp60.y = temp_f0_12;

                    vec_add_ab(&sp60, &from_point, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    var_s0_5 = (coll_line(&sp70, &sp80, 0x20, moby, 0) == 0) ? 0 : var_s0_5;
                }
                if (require_material != 0) {
                    temp_f20_7 = step_length * 0.5f;
                    sp60.x = fast_cos(angle_add(swing_other, goal_yaw)) * temp_f20_7;
                    temp_f0_13 = fast_sin(angle_add(swing_other, goal_yaw)) * temp_f20_7;
                    sp60.z = 0;
                    sp60.y = temp_f0_13;

                    vec_add_ab(&sp60, &from_point, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    if (coll_line(&sp70, &sp80, 0, moby, 0) != 0) {
                        var_s0_5 = (collision_hit_material() == 0) ? 0 : var_s0_5;
                    }
                }
                if (var_s0_5 != 0) {
                    length = vec_length_xy(&sp40);
                    if ((goal->best_length < length) && (swing_degrees < 60.0f)) {
                        temp_f20_8 = vec_distance_xy(&coll_hit_point_l01, &goal->goal);
                        if (temp_f20_8 < vec_distance_xy(&goal->best_point, &goal->goal)) {
                            goal->best_length = length;
                            goal->best_point = coll_hit_point_l;
                        }
                    }
                }
            }
        }
        /* do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes make flow count
         * require_ground's and require_material's refs here at a deeper loop level, so global allocates both before the loop's
         * hit flag blocked (retail $s5/$s6/$s7). */
        do {
            if ((require_ground != 0) || (require_material != 0)) {
                goal->waypoint = goal->best_point;
                if (vec_distance_xy(&moby->position, &goal->best_point) < 1.0f) {
                    sp30 = moby->matrix[0];
                    vec_set_length(&sp30, &sp30, min_step / 1.25f);

                    vec_add_ba(&sp30, &sp30, &moby->position);
                    goal->waypoint = sp30;
                }
            }
        } while (0);
    }
}
/* localdecomp:end func_L01_00457F20 */

/* localdecomp:start func_L01_00458C98 */


extern s32 coll_line(GatlingVec4 *a, GatlingVec4 *b, s32 flags, NavFindWaypointMoby *moby, s32 e);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NavFindWaypointGroundProbe;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *ground_probe;
} NavFindWaypointMobyPvars;


/* When the line to the goal is clear, or meets only the goal moby, makes the goal itself the
   waypoint. */
void nav_try_direct_goal(NavFindWaypointMoby *moby, NavFindWaypointMoby *goal) {
    GatlingVec4 v[2];
    NavFindWaypointGroundProbe *ground_probe = ((NavFindWaypointMobyPvars *)moby->pvars)->ground_probe;
    if (ground_probe == 0) {
        return;
    }
    v[0].q = moby->pos.q;
    v[1].q = goal->pos.q;
    v[0].f[2] += 0.1f;
    v[0].f[2] += ground_probe->unk_08;
    v[1].f[2] += ground_probe->unk_08;
    if (coll_line(&v[0], &v[1], 16, moby, 0) != 0) {
        if (coll_hit_moby[0] == 0) {
            return;
        }
        if (coll_hit_moby[0] != goal->w80) {
            return;
        }
    }
    goal->unk_00.q = goal->pos.q;
    goal->v32.q = goal->pos.q;
}
/* localdecomp:end func_L01_00458C98 */

/* localdecomp:start func_L01_00458D50 */
extern s32 coll_hit_moby_00458D50[];
#include "vu0.h"
extern GatlingVec4 coll_hit_normal;

extern f32 raycast_down_height_front(GatlingVec4 *, s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} NavFindWaypointData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *ground_probe;
} Moby_4559A8Pvars;


/* Looks ahead for a drop. Returns 0 when there is none, 1 when the ground 9 units ahead is flat
   and at most 2 lower (probably a safe place to jump to), and 2 when it is not. */
s32 nav_check_drop_ahead(void *moby, void *goal) {
    NavFindWaypointMoby *m = moby;
    struct NavGoal *o = goal;
    struct NavCheckDropAheadGroundProbe *ground_probe = ((Moby_4559A8Pvars *)m->pvars)->ground_probe;
    GatlingVec4 a, b, end, start, up;
    f32 ground_z, lowest_z, slope;

    if (ground_probe == 0) {
        return 0;
    }
    if (ground_probe->unk_90 == 0.0f) {
        return 0;
    }
    a.q = m->pos.q;
    b.f[0] = fast_cos(((NavFindWaypointData *)m)->angle);
    b.f[1] = fast_sin(((NavFindWaypointData *)m)->angle);
    b.f[2] = 0.0f;
    vec_add_ab(&a, &a, &b);
    start.q = m->pos.q;
    end.q = m->pos.q;
    start.f[2] += 3.0f;
    end.f[2] = 0.01f;
    if (coll_line(&start, &end, 0, m, 0)) {
        o->floor_moby = coll_hit_moby_00458D50[0];
    }
    ground_z = raycast_down_height_front(&a, 0x22, 0, 0.5f);
    if (!(ground_z < m->pos.f[2])) {
        return 0;
    }
    if (ground_probe->unk_0C < fabs_asm(ground_z - m->pos.f[2])) {
    b.f[0] = fast_cos(((NavFindWaypointData *)m)->angle) * 9.0f;
    b.f[1] = fast_sin(((NavFindWaypointData *)m)->angle) * 9.0f;
    b.f[2] = 0.0f;
    vec_add_ba(&a, &m->pos, &b);
    *(vu0_q *)&o->drop_point = a.q;
    ground_z = raycast_down_height_front(&a, 0x22, 0, 6.0f);
    lowest_z = m->pos.f[2] - 2.0f;
    up = coll_hit_normal;
    slope = fast_atan2(up.f[2], vec_length_xy(&up));
    if (lowest_z < ground_z && slope < 0.17453292f) {
        o->drop_ground_z = ground_z;
        return 1;
    }
    return 2;
    }
    return 0;
}
/* localdecomp:end func_L01_00458D50 */

/* localdecomp:start func_L01_00458F78 */
extern s32 nav_check_drop_ahead(void *, void *);
extern void nav_find_waypoint(struct Moby *a0, struct NavGoal *a1, s32 a2, s32 a3, f32 f12);


/* Runs one frame of a moby's way to its goal: checks for a drop, follows a goal moby, and
   searches for a new waypoint when the goal has moved, the waypoint is reached or it has gone
   stale. */
void nav_goal_update(struct Moby *moby, struct NavGoal *goal, s32 a2, s32 a3) {
    vu0_q tmp;
    struct Moby *goal_moby;
    u8 *s2;

    goal->drop_ahead = nav_check_drop_ahead(moby, goal);
    if (a2 == 0 && a3 == 0) {
        nav_try_direct_goal((NavFindWaypointMoby *)moby, (NavFindWaypointMoby *)goal);
    }
    goal_moby = goal->goal_moby;
    if (goal_moby != 0) {
        goal->goal = goal_moby->position;
        tmp = *(vu0_q *)&goal_moby->position;
    } else {
        tmp = *(vu0_q *)&goal->goal;
    }
    if (goal->goal.x == 0.0f && goal->goal.y == 0.0f) {
        return;
    }
    if (vec_distance_xy(&goal->searched_goal, &tmp) > 1.0f) {
        *(vu0_q *)goal = *(vu0_q *)&goal->goal;
        goal->searched_goal = goal->goal;
        nav_find_waypoint(moby, goal, a2, a3, 12.0f);
        goal->search_position = moby->position;
        goal->stuck_frames = 0;
    }
    s2 = &moby->position;
    if (vec_distance_xy(s2, goal) < 0.75f) {
        *(vu0_q *)goal = *(vu0_q *)&goal->goal;
        goal->searched_goal = goal->goal;
        nav_find_waypoint(moby, goal, a2, a3, 12.0f);
        goal->search_position = moby->position;
        goal->stuck_frames = 0;
    }
    if (vec_distance_xy(s2, &goal->search_position) > 8.0f) {
        *(vu0_q *)goal = *(vu0_q *)&goal->goal;
        goal->searched_goal = goal->goal;
        nav_find_waypoint(moby, goal, a2, a3, 12.0f);
        goal->search_position = moby->position;
        goal->stuck_frames = 0;
    }
    if (goal->stuck_frames >= 7) {
        *(vu0_q *)goal = *(vu0_q *)&goal->goal;
        goal->searched_goal = goal->goal;
        nav_find_waypoint(moby, goal, a2, a3, 12.0f);
        goal->search_position = moby->position;
        goal->stuck_frames = 0;
    }
}
/* localdecomp:end func_L01_00458F78 */

/* localdecomp:start func_L01_00459188 */

/* Makes another moby the navigation goal. */
void nav_goal_set_moby(struct Moby *moby, struct Moby *target, struct NavGoal *goal) {
    goal->goal_moby = target;
    *(vu0_q *)&goal->goal = *(vu0_q *)&target->position;
    *(vu0_q *)&goal->waypoint = *(vu0_q *)&target->position;
    *(vu0_q *)&goal->searched_goal = *(vu0_q *)&target->position;
    goal->search_position = moby->position;
    goal->stuck_frames = 0;
}
/* localdecomp:end func_L01_00459188 */

/* localdecomp:start func_L01_004591B8 */
typedef unsigned int Q __attribute__((mode(TI)));
/* Makes a fixed point the navigation goal and looks for the first waypoint. */
void nav_goal_set_point(struct Moby *moby, Q *point, struct NavGoal *goal) {
    Q v = *point;
    Q tmp[1];
    goal->goal_moby = 0;
    *(vu0_q *)&goal->searched_goal = v;
    *(vu0_q *)&goal->goal = v;
    *(vu0_q *)&goal->waypoint = v;
    tmp[0] = v;
    goal->search_position = moby->position;
    nav_find_waypoint(moby, goal, 0, 0, 12.0f);
    goal->stuck_frames = 0;
}
/* localdecomp:end func_L01_004591B8 */

/* localdecomp:start func_L01_00459218 */
extern u8 *moby_array_00459218;
extern u8 *moby_array_end;

/* Collects up to max mobys of class 0x1BE0 into out and counts them in count. */
void path_node_collect(s32 unused, u8 **out, s32 max, s32 *count) {
    struct Moby *moby;
    s32 i;
    *count = 0;
    for (i = 0; i < max; i++) {
        out[i] = 0;
    }
    for (moby = moby_array_00459218; moby < moby_array_end; moby++) {
        if (moby->oclass == 0x1BE0) {
            out[*count] = moby;
            (*count)++;
            if (*count > max - 1) {
                break;
            }
        }
    }
}
/* localdecomp:end func_L01_00459218 */

/* localdecomp:start func_L01_004592A8 */

/* Clears the visited list and returns the nearest node moby, counting one more than 3 higher or
   lower as 100 farther. */
u8 *path_node_nearest(struct Moby *moby, u8 **nodes, s32 count, s32 *visited) {
    s32 i;
    s32 j;
    struct PathNodeNearestNode *node;
    u8 *best;
    f32 best_distance;
    f32 distance;

    for (i = 0; i < count; i++) {
        visited[i] = 0;
    }
    best_distance = 9999.0f;
    best = 0;
    for (j = 0; j < count; j++) {
        node = (struct PathNodeNearestNode *)nodes[j];
        distance = 0.0f;
        distance += vec_distance_xy(&moby->position, node->unk_10);
        if (fabs_asm(node->unk_18 - moby->position.z) > 3.0f) {
            distance += 100.0f;
        }
        if (distance < best_distance) {
            best = (u8 *)node;
            best_distance = distance;
        }
    }
    return best;
}
/* localdecomp:end func_L01_004592A8 */

/* localdecomp:start func_L01_004593B8 */
#include "vu0.h"
typedef int Q_004593B8 __attribute__((mode(TI)));
extern u8 *moby_array;
extern f32 vec_distance_xy_l01(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 moby_index;
} NavFindWaypointDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} NavFindWaypointNextB;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} NavFindWaypointNextA;


static __inline__ s32 inlist_004593B8(u8 *x, u8 **list, s32 n) {
    s32 i;
    s32 found = 0;
    for (i = 0; i < n; i++) {
        if (x == list[i]) {
            found = 1;
        }
    }
    return found;
}

/* Adds a path node to the visited list and returns the next one from the node's two links: the
   only one if not yet visited, or of two the one nearer the given point. Returns 0 when there is
   none. */
u8 *path_node_next(s32 unused, struct PathNodeNearestNode *node, u8 **visited, s32 *visited_count, vu0_v4 *goal_point) {
    vu0_v4 p;
    vu0_v4 *pp;
    u8 *next_a;
    u8 *next_b;
    NavFindWaypointDataView *v;
    u8 *r;
    f32 da;
    f32 db;
    pp = &p;
    next_b = 0;
    next_a = 0;
    r = 0;
    p = *goal_point;
    visited[*visited_count] = (u8 *)node;
    (*visited_count)++;
    v = node->unk_68;
    if (*(s32 *)v != -1) {
        next_a = moby_array + (*(s32 *)v << 8);
    }
    if (v->moby_index != -1) {
        next_b = moby_array + (v->moby_index << 8);
    }
    if (next_a != 0 && next_b == 0) {
        if (!inlist_004593B8(next_a, visited, *visited_count)) {
            r = next_a;
        }
    } else if (next_b != 0 && next_a == 0) {
        if (!inlist_004593B8(next_b, visited, *visited_count)) {
            r = next_b;
        }
    } else {
        db = 0.0f;
        db += vec_distance_xy_l01(next_b + 0x10, pp);
        if (3.0f < fabs_asm(((NavFindWaypointNextB *)next_b)->unk_18 - pp->z)) {
            db += 100.0f;
        }
        da = 0.0f;
        da += vec_distance_xy_l01(next_a + 0x10, pp);
        if (3.0f < fabs_asm(((NavFindWaypointNextA *)next_a)->unk_18 - pp->z)) {
            da += 100.0f;
        }
        r = next_b;
        if (da < db) {
            r = next_a;
        }
    }
    return r;
}
/* localdecomp:end func_L01_004593B8 */

/* localdecomp:start func_L01_00459590 */
extern u8 view_camera_position[];
extern s32 sphere_frustum_classify(void *);
extern f32 vec_distance_squared(void *, void *);

/* Tests a sphere against the view and returns -1 outside, 0 across an edge or 1 inside. out
   receives the squared distance to the camera, or 1048576 when outside. */
s32 sphere_in_view(void *sphere, f32 *out_dist2) {
    f32 best_dist_sq = 1048576.0f;
    s32 result;
    f32 t;

    result = sphere_frustum_classify(sphere);
    if (result != -1) {
        t = vec_distance_squared(sphere, view_camera_position);
        if (t < best_dist_sq) {
            best_dist_sq = t;
        }
    }
    if (out_dist2 != 0) {
        *out_dist2 = best_dist_sq;
    }
    return result;
}
/* localdecomp:end func_L01_00459590 */
