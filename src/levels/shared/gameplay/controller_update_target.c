#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/gameplay/controller_update_target.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero.h"
#include "structs/cuboid.h"
#include "structs/enemy.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef void (*Fn_335C70)(u8 *);

/* declared by earlier blocks of L01_003326A8.c, which this file was cut from */
extern u8 *moby_array;


/* localdecomp:start func_L01_00334188 */
extern u8 annihilation_alt_scale_flag[];
extern s32 level_current;
extern f32 challenge_health_scale_alt;
extern f32 challenge_damage_scale_alt;
extern f32 challenge_health_scales[];
extern f32 challenge_damage_scales[];

/* Scales two order fields for the current level, capping the second at 255. A first value of -1
   leaves both copies of that field unchanged, and level 7 has alternate multipliers. */
void controller_scale_health_damage(u8 *orders, u8 *actor_data) {
    s32 scaled_byte;
    s32 scaled;
    s32 level = level_current;

    if (((struct ControllerOrders *)orders)->unk_8E != -1) {
        scaled = (s32)((f32)((struct ControllerOrders *)orders)->unk_8E *
                  (level == 7 && annihilation_alt_scale_flag[0] ? challenge_health_scale_alt : challenge_health_scales[level]));
        ((struct ControllerActorData *)actor_data)->scaled = scaled;
        ((struct ControllerActorData *)actor_data)->unk_30 = ((struct ControllerOrders *)orders)->unk_8E;
    }
    level = level_current;
    scaled_byte = (s32)(((struct ControllerOrders *)orders)->unk_80 *
              (level == 7 && annihilation_alt_scale_flag[0] ? challenge_damage_scale_alt : challenge_damage_scales[level]));
    if (scaled_byte > 255)
        scaled_byte = 255;
    actor_data[0x44] = scaled_byte;
}
/* localdecomp:end func_L01_00334188 */

/* localdecomp:start func_L01_00334250 */

extern void enemy_find_target(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 timer_tick(u8 *);
extern s32 rand_int(s32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0xB0];
    /* 0x0B0 */ vu0_q unk_B0;
    /* 0x0C0 */ u8 pad_C0[0x340];
    /* 0x400 */ vu0_q unk_400;
    /* 0x410 */ vu0_q unk_410;
    /* 0x420 */ u8 pad_420[0x80];
    /* 0x4A0 */ vu0_q unk_4A0;
} ControllerUpdateTargetActorData;


/* Updates the actor's target search, with the orders' first area and radius while the alert
   timer (vars +0x64) is zero and the second pair otherwise. Returns 1 when a target is found
   (restarting the timer), 2 while the timer still runs without one, else 0. */
s32 controller_update_target(u8 *controller, u8 *vars, u8 *actor, ControllerUpdateTargetActorData *actor_data, s32 orders_moby, u8 *orders) {
    if (((struct OrderVars *)vars)->timer_64 == 0) {
        enemy_find_target(actor, ((struct OrderOrders *)orders)->zone_50, 0, 0, 1, 1, 3, 0, orders[156] != 0, 0, ((struct OrderOrders *)orders)->range_54, 10.0f, 1.0f);
    } else {
        enemy_find_target(actor, ((struct OrderOrders *)orders)->zone_58, 0, 0, 1, 1, 3, 0, orders[156] != 0, 0, ((struct OrderOrders *)orders)->range_5C, 10.0f, 1.0f);
    }
    if (((struct OrderActorData *)actor_data)->unk_C4 != 1) {
        return timer_tick(vars + 100) ? 0 : 2;
    }
    ((struct OrderVars *)vars)->timer_64 = rand_int(300, 480);
    actor_data->unk_4A0 = actor_data->unk_B0;
    return 1;
}
/* localdecomp:end func_L01_00334250 */

/* localdecomp:start func_L01_00334358 */
#include "vu0.h"
/* PROVISIONAL, VU0 j-constraint form: the two hitdelta sequences interleave an addiu with the VU0 ops. */
typedef struct {
    /* 0x000 */ u8 unk_00[0x198];
    /* 0x198 */ f32 height;
    /* 0x19C */ u8 p19c[0x3f0-0x19c];
    /* 0x3F0 */ vu0_v4 waypoint;
    /* 0x400 */ vu0_v4 goal;
    /* 0x410 */ vu0_v4 spare;
    /* 0x420 */ vu0_v4 best;
    /* 0x430 */ u8 p1c0[4];
    /* 0x434 */ f32 best_distance;
    /* 0x438 */ u8 p1c8[8];
    /* 0x440 */ s32 goal_moby;
} ControllerWaypointActorData;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ ControllerWaypointActorData *state;
} ControllerWaypointActor;
extern struct CollResult coll_result;
extern struct Hero hero;
extern vu0_v4 coll_hit_point_l01;
/*
 * Picks the point the actor should walk to (data +0x3F0) to reach its goal. If the line to the
 * goal is blocked by something else, it sweeps 10 to 100 degrees to both sides and takes the first
 * clear point at the goal's distance, at least min_length away; meanwhile it remembers in +0x420
 * the far hit point of a blocked line.
 */
void actor_pick_waypoint(ControllerWaypointActor *actor, ControllerWaypointActorData *actor_data, f32 min_length) {
    extern struct DamageRecord *moby_damage_record(s32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_length_xy(void *);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 vec_distance_xy(void *, void *);

    vu0_v4 from, to, test, delta, hitdelta;
    struct DamageRecord *goal_record;
    f32 swing_deg, heading, length, swing_rad, distance, hit_to_goal;
    actor_data->waypoint = actor_data->goal;
    from = actor->pos;
    to = actor_data->goal;
    from.z += actor_data->height;
    to.z += actor_data->height;
    goal_record = moby_damage_record(actor_data->goal_moby);
    if (actor_data->goal_moby == (s32)hero.body_moby) {
        to = hero.body_center;
    } else if (goal_record) {
        to.z += goal_record->aim_height;
    }
    if (!coll_line(&from, &to, 0x10, actor, 0)) return;
    if (coll_result.moby && (s32)coll_result.moby == actor_data->goal_moby) return;
    for (swing_deg = 10.0f; swing_deg <= 100.0f; swing_deg += 10.0f) {
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(delta) : "m"(to), "m"(from) : "vf1", "vf2");
        heading = fast_atan2(delta.x, delta.y);
        length = vec_length_xy(&delta);
        if (length < min_length) length = min_length;
        swing_rad = (swing_deg * DEG_TO_RAD(1.0f));
        test.x = fast_cos(angle_add(swing_rad, heading)) * length;
        test.y = fast_sin(angle_add(swing_rad, heading)) * length;
        test.z = 0.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(test) : "m"(from), "m"(test) : "vf1", "vf2");
        if (test.x < 0.0f) test.x = 0.5f;
        if (test.y < 0.0f) test.y = 0.5f;
        if (test.z < 0.0f) test.z = 0.5f;
        if (!coll_line(&from, &test, 0x10, actor, 0)) {
            actor_data->waypoint = test;
            return;
        }
        if (coll_result.moby && (s32)coll_result.moby == actor_data->goal_moby)
            actor_data->waypoint = test;
        {
            vu0_q hq1, hq2, hqr;
            __asm__("lqc2 %0, %1" : "=j"(hq1) : "m"(actor->pos));
            __asm__("lqc2 %0, %1" : "=j"(hq2) : "m"(coll_hit_point_l01));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(hqr) : "j"(hq1), "j"(hq2));
            __asm__("sqc2 %1, %0" : "=m"(hitdelta) : "j"(hqr));
        }
        distance = vec_length_xy(&hitdelta);
        if (actor_data->best_distance < distance && swing_deg < 60.0f) {
            hit_to_goal = vec_distance_xy(&coll_hit_point_l01, &actor_data->goal);
            if (hit_to_goal < vec_distance_xy(&actor_data->best, &actor_data->goal)) {
                actor_data->best_distance = distance;
                actor_data->best = coll_hit_point_l01;
            }
        }
        swing_rad = -(swing_deg * DEG_TO_RAD(1.0f));
        test.x = fast_cos(angle_add(swing_rad, heading)) * length;
        test.y = fast_sin(angle_add(swing_rad, heading)) * length;
        test.z = 0.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(test) : "m"(from), "m"(test) : "vf1", "vf2");
        if (test.x < 0.0f) test.x = 0.5f;
        if (test.y < 0.0f) test.y = 0.5f;
        if (test.z < 0.0f) test.z = 0.5f;
        if (!coll_line(&from, &test, 0x10, actor, 0)) {
            actor_data->waypoint = test;
            return;
        }
        if (coll_result.moby && (s32)coll_result.moby == actor_data->goal_moby)
            actor_data->waypoint = test;
        {
            vu0_q hq1, hq2, hqr;
            __asm__("lqc2 %0, %1" : "=j"(hq1) : "m"(actor->pos));
            __asm__("lqc2 %0, %1" : "=j"(hq2) : "m"(coll_hit_point_l01));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(hqr) : "j"(hq1), "j"(hq2));
            __asm__("sqc2 %1, %0" : "=m"(hitdelta) : "j"(hqr));
        }
        distance = vec_length_xy(&hitdelta);
        if (actor_data->best_distance < distance && swing_deg < 60.0f) {
            actor_data->best_distance = distance;
            actor_data->best = coll_hit_point_l01;
        }
    }
}
/* localdecomp:end func_L01_00334358 */

/* localdecomp:start func_L01_003347C0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_3347C0;

extern s32 coll_line(void *from, void *to, s32 mask, void *skip, s32 t0);
extern void *coll_hit_moby[];

/*
 * Checks the direct way to the goal (data +0x400) from just above the actor's position, both
 * raised by data +0x198. When nothing is in the way, or only the goal moby, the waypoint and
 * +0x410 take the goal.
 */
void actor_try_direct_waypoint(struct Moby *actor, u8 *actor_data)
{
    Vec_3347C0 from;
    Vec_3347C0 to;

    from = *(Vec_3347C0 *)&actor->position;
    to = *(Vec_3347C0 *)&((ControllerUpdateTargetActorData *)actor_data)->unk_400;
    from.z = from.z + 0.1f + ((struct OrderActorData *)actor_data)->unk_198;
    to.z = to.z + ((struct OrderActorData *)actor_data)->unk_198;
    if (coll_line(&from, &to, 16, actor, 0) == 0 ||
        (coll_hit_moby[0] != 0 && coll_hit_moby[0] == ((struct OrderActorData *)actor_data)->target)) {
        *(u128_t *)&((struct OrderActorData *)actor_data)->goal = ((ControllerUpdateTargetActorData *)actor_data)->unk_400;
        ((ControllerUpdateTargetActorData *)actor_data)->unk_410 = ((ControllerUpdateTargetActorData *)actor_data)->unk_400;
    }
}
/* localdecomp:end func_L01_003347C0 */

LINKER_REMNANT("asm/levels", func_L01_00334860);

/* localdecomp:start func_L01_00334868 */
extern f32 vec_distance_xy(void *, void *);
extern u8 *level_cuboids_l01;
extern u16 *moby_groups[];
extern s32 moby_group_total;
extern u8 *hero_moby[];
extern u8 *zone_target_lists;
extern s32 enemy_roster_count;
extern u8 *enemy_roster_mobys[];
extern s32 enemy_roster_teams[];
extern u32 popup_seen_bits[];
extern u8 progress_flags[][16];
extern void script_node_run_met_link(u8 *, u8 *, s32);
extern void script_node_run_unmet_link(u8 *, u8 *, s32);
extern s32 point_in_shape_group(void *, s32);
extern void enemy_zone_targets_refresh(s32);
extern s32 enemy_target_in_range(u8 *, u8 *, f32, f32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_is_triggered(u8 *);
extern s32 moby_state_entered(u8 *);
extern void controller_apply_pending_order(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s8 unk_5C;
} ControllerUpdateTargetVars;


/* Evaluates the orders' conditions (bytes at orders +0x30 to +0x3B) and signals the linked mobys
   for each as met or not met: reference point reached, targets in an area or radius, class
   predicate, arrival, group wiped out, action finished, trigger, flags and visibility. Then
   applies a pending order; returns 1 without checking anything while one is already pending. */
s32 controller_check_conditions(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, u8 *orders_moby, u8 *orders, u8 *actor_vtable)
{
    s8 *conds;
    s32 hit;
    u8 *reference;
    u8 *target;

    if (((ControllerUpdateTargetVars *)vars)->unk_5C != -1) {
        return 1;
    }
    conds = (orders + 0x30);
    if (conds[0] != 0) {
        hit = 0;
        if (((struct OrderOrders *)orders)->moby_group_index == -1) {
            if (((struct OrderOrders *)orders)->unk_48 != -1) {
                reference = moby_array + (((struct OrderOrders *)orders)->unk_48 << 8);
            } else {
                reference = hero_moby[0];
            }
            if (((struct OrderOrders *)orders)->zone_40 != -1) {
                hit = point_in_shape_group(reference + 0x10, ((struct OrderOrders *)orders)->zone_40) != 0;
            } else if (0.0f < ((struct OrderOrders *)orders)->unk_44) {
                if (vec_distance_xy(actor + 0x10, reference + 0x10) < ((struct OrderOrders *)orders)->unk_44) {
                    hit = 1;
                }
            }
        } else {
            u16 *p = moby_groups[((struct OrderOrders *)orders)->moby_group_index];
            while ((((struct OrderOrders *)orders)->moby_group_index & 0xFF) != 0xFF && ((struct OrderOrders *)orders)->moby_group_index <= moby_group_total && p != 0 &&
                   ((s16)p[-1] >= 0 || p == moby_groups[((struct OrderOrders *)orders)->moby_group_index])) {
                reference = moby_array + ((p[0] & 0x7FFF) << 8);
                if (reference == 0) {
                    break;
                }
                if (((struct OrderOrders *)orders)->zone_40 != -1 && point_in_shape_group(reference + 0x10, ((struct OrderOrders *)orders)->zone_40) != 0) {
                    break;
                }
                if (0.0f < ((struct OrderOrders *)orders)->unk_44 && vec_distance_xy(actor + 0x10, reference + 0x10) < ((struct OrderOrders *)orders)->unk_44) {
                    break;
                }
                p++;
            }
        }
        if (hit) {
            script_node_run_met_link(orders_moby, controller, 0);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 0);
        }
    }
    if (conds[1] != 0) {
        target = 0;
        if (((struct OrderOrders *)orders)->zone_50 != -1) {
            u8 *e;
            s32 n;
            s32 j;
            enemy_zone_targets_refresh(((struct OrderOrders *)orders)->zone_50);
            e = zone_target_lists + ((struct OrderOrders *)orders)->zone_50 * 0xE0;
            n = e[4];
            for (j = 0; j < n; j++, e += 8) {
                if (e[5] == 3 && *(u8 **)e != 0 && (*(u8 **)e)[0x20] != 0xFE && (*(u8 **)e)[0x20] != 0xFD) {
                    target = *(u8 **)e;
                    break;
                }
            }
        } else if (0.0f < ((struct OrderOrders *)orders)->range_54) {
            s32 i;
            for (i = 0; i < enemy_roster_count; i++) {
                target = enemy_roster_mobys[i];
                if (enemy_roster_teams[i] == 3 && enemy_target_in_range(target, actor + 0x10, ((struct OrderOrders *)orders)->range_54, 10.0f) &&
                    target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                    break;
                }
                target = 0;
            }
        }
        if (target) {
            script_node_run_met_link(orders_moby, controller, 1);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 1);
        }
    }
    if (conds[2] != 0) {
        target = 0;
        if (((struct OrderOrders *)orders)->zone_58 != -1) {
            u8 *e;
            s32 n;
            s32 j;
            enemy_zone_targets_refresh(((struct OrderOrders *)orders)->zone_58);
            e = zone_target_lists + ((struct OrderOrders *)orders)->zone_58 * 0xE0;
            n = e[4];
            for (j = 0; j < n; j++, e += 8) {
                if (e[5] == 3 && *(u8 **)e != 0 && (*(u8 **)e)[0x20] != 0xFE && (*(u8 **)e)[0x20] != 0xFD) {
                    target = *(u8 **)e;
                    break;
                }
            }
        } else if (0.0f < ((struct OrderOrders *)orders)->range_5C) {
            s32 i;
            for (i = 0; i < enemy_roster_count; i++) {
                target = enemy_roster_mobys[i];
                if (enemy_roster_teams[i] == 3 && enemy_target_in_range(target, actor + 0x10, ((struct OrderOrders *)orders)->range_5C, 10.0f) &&
                    target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                    break;
                }
                target = 0;
            }
        }
        if (target) {
            script_node_run_met_link(orders_moby, controller, 2);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 2);
        }
    }
    if (conds[3] != 0) {
        s32 (*fn)(u8 *) = (s32 (*)(u8 *)) ((struct OrderActorVtable *) actor_vtable)->unk_6C;
        if (fn != 0 && fn(actor) != 0) {
            script_node_run_met_link(orders_moby, controller, 3);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 3);
        }
    }
    if (conds[4] != 0) {
        s32 arrived = 0;
        if (((struct OrderOrders *)orders)->cuboid_index != -1 && orders[0x10] != 2 && orders[0x11] != 2) {
            if (vec_distance_xy(actor + 0x10, level_cuboids_l01 + (((struct OrderOrders *)orders)->cuboid_index << 7) + 0x30) < 2.0f) {
                arrived = 1;
            }
        } else if (((struct OrderOrders *)orders)->moby_index != -1 && orders[0x10] != 2 && orders[0x11] != 2) {
            if (vec_distance_xy(actor + 0x10, moby_array + (((struct OrderOrders *)orders)->moby_index << 8) + 0x10) < 5.0f) {
                arrived = 1;
            }
        } else if (((struct OrderOrders *)orders)->path_index != -1 && orders[0x99] == 0) {
            arrived = vars[0x5E] != 0;
        }
        if (arrived) {
            script_node_run_met_link(orders_moby, controller, 4);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 4);
        }
    }
    if (conds[5] != 0) {
        if (((struct OrderOrders *)orders)->group != -1 && moby_group_count(((struct OrderOrders *)orders)->group, -1, 0) == 0) {
            script_node_run_met_link(orders_moby, controller, 5);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 5);
        }
    }
    if (conds[7] != 0) {
        if (vars[0x5D] != 0) {
            script_node_run_met_link(orders_moby, controller, 7);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 7);
        }
    }
    if (conds[8] != 0) {
        s32 triggered = 0;
        if (((struct OrderOrders *)orders)->moby_index != -1) {
            triggered = moby_is_triggered(moby_array + (((struct OrderOrders *)orders)->moby_index << 8)) != 0;
        } else if (((struct OrderOrders *)orders)->unk_48 != -1) {
            triggered = moby_is_triggered(moby_array + (((struct OrderOrders *)orders)->unk_48 << 8)) != 0;
        }
        if (triggered) {
            script_node_run_met_link(orders_moby, controller, 8);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 8);
        }
    }
    if (conds[9] != 0 && ((struct OrderOrders *)orders)->moby_index != -1) {
        s32 (**v)(u8 *) = (s32 (**)(u8 *))class_vtable_get(0xF6E, 0, 4);
        u32 id;
        if (v != 0 && (id = (*v)(moby_array + (((struct OrderOrders *)orders)->moby_index << 8)),
                       popup_seen_bits[id >> 2] & (1 << (id & 0x1F)))) {
            script_node_run_met_link(orders_moby, controller, 9);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 9);
        }
    }
    if (conds[10] != 0 && ((struct OrderOrders *)orders)->unk_74 != -1) {
        if (progress_flags[level_current][((struct OrderOrders *)orders)->unk_74] & 0x80) {
            script_node_run_met_link(orders_moby, controller, 10);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 10);
        }
    }
    if (conds[11] != 0) {
        if (actor[0x31] != 0) {
            script_node_run_met_link(orders_moby, controller, 11);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 11);
        }
    }
    if (controller[0x20] == 0x19) {
        if (moby_state_entered(controller) == 0) {
            script_node_run_met_link(orders_moby, controller, 7);
        } else {
            script_node_run_unmet_link(orders_moby, controller, 7);
        }
        if (((ControllerUpdateTargetVars *)vars)->unk_5C != -1) {
            controller_apply_pending_order(controller);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00334868 */

/* localdecomp:start func_L01_00335150 */

extern s32 *map_path_table[];
extern void walker_set_path(void *, void *, s32, s32);
extern void nav_goal_set_point(void *, void *, void *);
extern void nav_goal_set_moby(void *, void *, void *);


/*
 * Starts the orders' movement: points the actor's walker along the path at orders +0x6C towards
 * whichever end is farther, and unless orders +0x10/+0x11 is 2 sets the navigation goal to the
 * orders' cuboid or moby. Clears the controller's sub-state and returns 0.
 */
s32 order_start_move(u8 *controller, s32 vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders)
{
    s32 *path;
    f32 first_dist;
    u128_t point;

    if (((struct OrderOrders *)orders)->path_index != -1 && orders[153] == 0) {
        path = map_path_table[((struct OrderOrders *)orders)->path_index];
        first_dist = vec_distance_xy(actor + 16, path + 4);
        if (vec_distance_xy(actor + 16, path + path[0] * 4) < first_dist) {
            walker_set_path(actor, path, 0, 0);
        } else {
            walker_set_path(actor, path, path[0] - 1, 0);
        }
    }
    if (orders[16] != 2 && orders[17] != 2) {
        if (((struct OrderOrders *)orders)->cuboid_index != -1) {
            point = *(vu0_q *)&((Cuboid *)(&level_cuboids_l01[((struct OrderOrders *)orders)->cuboid_index << 7]))->position;
            nav_goal_set_point(actor, &point, actor_data + 1008);
        } else if (((struct OrderOrders *)orders)->moby_index != -1) {
            nav_goal_set_moby(actor, moby_array + ((struct OrderOrders *)orders)->moby_index * 256, actor_data + 1008);
        }
    }
    controller[188] = 0;
    return 0;
}
/* localdecomp:end func_L01_00335150 */

/* localdecomp:start func_L01_003352B8 */

extern void actor_pick_waypoint(ControllerWaypointActor *, ControllerWaypointActorData *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ vu0_q unk_80;
} ControllerUpdateTargetVarsView;


/* Starts chasing the actor's current target (data +0xC0): makes it the goal moby, copies its
   position to the goal and waypoint fields, picks a waypoint and remembers where the actor
   started. */
s32 order_start_chase_target(void *controller, ControllerUpdateTargetVarsView *vars, struct Moby *actor, u8 *actor_data) {
    struct Moby *target = (u8 *)((struct OrderActorData *)actor_data)->tobj;

    ((struct OrderActorData *)actor_data)->target = target;
    ((ControllerUpdateTargetActorData *)actor_data)->unk_400 = *(vu0_q *)&target->position;
    *(u128_t *)&((struct OrderActorData *)actor_data)->goal = *(vu0_q *)&target->position;
    ((ControllerUpdateTargetActorData *)actor_data)->unk_410 = *(vu0_q *)&target->position;
    actor_pick_waypoint(actor, actor_data, 12.0f);
    vars->unk_80 = *(u128_t *)&actor->position;
    ((ControllerUpdateTargetActorData *)actor_data)->unk_4A0 = ((ControllerUpdateTargetActorData *)actor_data)->unk_400;
    return 0;
}
/* localdecomp:end func_L01_003352B8 */

/* localdecomp:start func_L01_00335338 */

/* Starts a patrol: points the actor's walker along the orders' path (if any) towards whichever
   end is farther, and clears the controller's sub-state and the path-done flag (vars +0x5E).
   Returns 0. */
s32 order_start_patrol(u8 *controller, u8 *vars, u8 *actor, s32 actor_data, s32 orders_moby, struct OrderOrders *orders) {
    s32 path_index = orders->path_index;
    if (path_index != -1) {
        s32 *path = map_path_table[path_index];
        f32 first_dist = vec_distance_xy(actor + 16, path + 4);
        if (vec_distance_xy(actor + 16, path + path[0] * 4) < first_dist) {
            walker_set_path(actor, path, 0, 0);
        } else {
            walker_set_path(actor, path, path[0] - 1, 0);
        }
    }
    controller[188] = 0;
    vars[94] = 0;
    return 0;
}
/* localdecomp:end func_L01_00335338 */
