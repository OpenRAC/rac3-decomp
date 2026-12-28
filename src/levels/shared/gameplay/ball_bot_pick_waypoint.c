#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"


/* declared by functions of L40_003EBB98.c, which this file was cut from */
extern f32 vec_distance_xy(void *, void *);

/* localdecomp:start func_L40_003ED360 */
#include "vu0.h"


extern u8 *coll_result[];
extern vu0_v4 coll_line_hit_point;
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/*
 * Picks the Ball Bot's next waypoint (pVar +0x260) on its way to the goal (pVar +0x270): when a
 * line to the goal (raised by pVar +0x78) is clear and shorter than 30 it goes straight; otherwise
 * it casts lines (coll_line, mask 0x10) to points swung 10 to 100 degrees either side of the
 * direct heading, and takes the first clear one. It also remembers the farthest blocked point
 * (+0x290, distance +0x2A8) as a fallback.
 * @param moby the Ball Bot.
 */
void ball_bot_pick_waypoint(struct Moby *moby) {
    struct BallBotVars *pvars = moby->pvar;
    vu0_v4 from;
    vu0_v4 goal;
    vu0_v4 probe;
    vu0_v4 to_goal;
    vu0_v4 to_hit;
    f32 swing_degrees;
    f32 heading;
    f32 reach;
    f32 swing;
    f32 hit_distance;
    struct Moby *hit_moby;

    pvars->waypoint = pvars->goal;
    from = *(vu0_v4 *)&moby->position;
    goal = *(vu0_v4 *)&pvars->goal;
    from.z += pvars->unk_78;
    goal.z += pvars->unk_78;
    if (vec_distance(&from, &goal) < 30.0f && coll_line(&from, &goal, 0x10, moby, 0) == 0) {
        return;
    }
    if (coll_result[6] != 0 && coll_result[6] == (u8 *)&pvars->target_moby->bsphere) {
        return;
    }

    for (swing_degrees = 10.0f; swing_degrees <= 100.0f; swing_degrees += 10.0f) {
        vec_sub_ab(&to_goal, &goal, &from);
        heading = fast_atan2(to_goal.x, to_goal.y);
        reach = vec_length_xy(&to_goal);
        if (reach < 15.0f) {
            reach = 15.0f;
        }

        swing = swing_degrees * DEG_TO_RAD(1.0f);
        probe.x = fast_cos(angle_add(swing, heading)) * reach;
        probe.y = fast_sin(angle_add(swing, heading)) * reach;
        probe.z = 0.0f;
        vec_add_ab(&probe, &from, &probe);
        if (probe.x < 0.0f) {
            probe.x = 0.5f;
        }
        if (probe.y < 0.0f) {
            probe.y = 0.5f;
        }
        if (probe.z < 0.0f) {
            probe.z = 0.5f;
        }
        if (vec_distance(&from, &probe) < 30.0f && coll_line(&from, &probe, 0x10, moby, 0) == 0) {
            *(vu0_v4 *)&pvars->waypoint = probe;
            return;
        }
        hit_moby = coll_result[6];
        if (hit_moby != 0 && hit_moby == &pvars->target_moby->bsphere) {
            *(vu0_v4 *)&pvars->waypoint = probe;
        } else if (hit_moby != 0 && hit_moby->oclass == moby->oclass) {
            *(vu0_v4 *)&pvars->waypoint = *(vu0_v4 *)&moby->position;
            return;
        }
        vec_sub_ab(&to_hit, &moby->position, &coll_line_hit_point);
        hit_distance = vec_length_xy(&to_hit);
        if (pvars->hit_distance < hit_distance && swing_degrees < 60.0f &&
            vec_distance_xy(&coll_line_hit_point, &pvars->goal) < vec_distance_xy(&pvars->unk_290, &pvars->goal)) {
            pvars->hit_distance = hit_distance;
            *(vu0_v4 *)&pvars->unk_290 = coll_line_hit_point;
        }

        swing = -(swing_degrees * DEG_TO_RAD(1.0f));
        probe.x = fast_cos(angle_add(swing, heading)) * reach;
        probe.y = fast_sin(angle_add(swing, heading)) * reach;
        probe.z = 0.0f;
        vec_add_ab(&probe, &from, &probe);
        if (probe.x < 0.0f) {
            probe.x = 0.5f;
        }
        if (probe.y < 0.0f) {
            probe.y = 0.5f;
        }
        if (probe.z < 0.0f) {
            probe.z = 0.5f;
        }
        if (vec_distance(&from, &probe) < 30.0f && coll_line(&from, &probe, 0x10, moby, 0) == 0) {
            *(vu0_v4 *)&pvars->waypoint = probe;
            return;
        }
        hit_moby = coll_result[6];
        if (hit_moby != 0 && hit_moby == &pvars->target_moby->bsphere) {
            *(vu0_v4 *)&pvars->waypoint = probe;
        } else if (hit_moby != 0 && hit_moby->oclass == moby->oclass) {
            *(vu0_v4 *)&pvars->waypoint = *(vu0_v4 *)&moby->position;
            return;
        }
        vec_sub_ab(&to_hit, &moby->position, &coll_line_hit_point);
        hit_distance = vec_length_xy(&to_hit);
        if (pvars->hit_distance < hit_distance && swing_degrees < 60.0f) {
            pvars->hit_distance = hit_distance;
            *(vu0_v4 *)&pvars->unk_290 = coll_line_hit_point;
        }
    }
}
/* localdecomp:end func_L40_003ED360 */
