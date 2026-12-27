#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/effects_types.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L05_0032A4D8 */
extern struct MapPathTable *map_path_table[];
extern u8 *cuboids;
__asm__(".extern D_L05_001DC8B4, 4");
extern f32 shuttle_fly_alignment_scale;
__asm__(".extern D_L05_001DC8B8, 4");
extern f32 shuttle_fly_min_speed;
__asm__(".extern D_L05_001DC8C0, 4");
extern f32 shuttle_fly_look_ahead_scale;
__asm__(".extern D_L05_001DC8C4, 4");
extern f32 shuttle_fly_max_look_ahead;
__asm__(".extern D_L05_001DC8C8, 4");
extern f32 shuttle_fly_min_look_ahead;
extern f32 level_spline_length_get(s32, s32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 hover_ride_path_advance(ShuttleFlightVars *, struct MapPathTable *, s32 *, f32, f32);
extern void hover_ride_path_point(ShuttleFlightVars *, struct MapPathTable *, s32, void *, f32);
extern void rider_carrier_lean_from_motion(struct Moby *, ShuttleFlightVars *, void *, f32 *, f32 *);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_between(f32, f32);

/* Flies the moby one frame along its current path towards a stop, easing speed and turning and
   banking it, and matching the stop cuboid's rotation at the ends. Returns 0 once it is at the
   end of the path and level with that rotation, otherwise 1. */
s32 shuttle_fly_path(struct Moby *moby, ShuttleFlightVars *pvars) {
    vu0_v4 segment_dir;
    vu0_v4 previous_position = moby->position;
    vu0_v4 target_rotation;
    vu0_v4 ahead_point;
    vu0_v4 to_ahead;
    f32 tmp;
    s32 segment;
    struct MapPathTable *path = map_path_table[pvars->spline_index];
    Cuboid *stop_cuboid = (Cuboid *)(cuboids + (pvars->unk_90[pvars->unk_15C] << 7));
    f32 distance_left = level_spline_length_get(pvars->spline_index, 1, pvars->unk_180.w, pvars->unk_164, 20.0f);
    f32 path_position;
    f32 ahead_position;
    f32 facing_dot;
    f32 look_ahead;
    /* Dead initialiser (sp is set again from dot below). It is the only use of the 20.0 after the
     * call, so cse gives the call's argument and this compare one pseudo that crosses the call:
     * retail's 20.0 in the saved $f20 (mov.s $f14,$f20). Flow drops the dead stores, jump2 the
     * leftover branch and its compare. Precedent: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c
     * gives a constant a second use with a dead store (velocity[2] = 0.0f) so it stays in a saved
     * register. No live form exists: retail deletes the compare in flow2, after reload. */
    f32 speed_limit = (distance_left < 20.0f) ? distance_left : 20.0f;
    f32 segment_fraction;
    s32 arrived;
    s32 at_end;

    if (pvars->unk_164 < 0.0f) {
        vec_sub_ba(&segment_dir, &path->pts[0], &pvars->unk_180);
    } else {
        segment = pvars->unk_164;
        if (segment == path->count - 1) {
            vec_sub_ba(&segment_dir, &pvars->unk_190, &path->pts[segment]);
        } else {
            vec_sub_ba(&segment_dir, &path->pts[segment + 1], &path->pts[segment]);
        }
    }
    vec_set_length(&segment_dir, &segment_dir, 1.0f);
    facing_dot = vec3_dot(&segment_dir, moby->matrix);
    if (facing_dot <= 0.0f) {
        speed_limit = shuttle_fly_min_speed;
    } else {
        facing_dot = facing_dot * shuttle_fly_alignment_scale;
        if (1.0f < facing_dot) {
            facing_dot = 1.0f;
        }
        speed_limit = shuttle_fly_min_speed + (20.0f - shuttle_fly_min_speed) * facing_dot;
    }
    tmp = 0.0f;
    approach_eased(&tmp, &pvars->distance, distance_left, 0.0032000002f, 0.0032000002f, speed_limit * 0.020000001f);
    arrived = 0;
    path_position = hover_ride_path_advance(pvars, path, &segment, pvars->unk_164, pvars->distance);
    pvars->unk_164 = path_position;
    at_end = 0;
    if (segment >= path->count - 1) {
        segment = path->count - 1;
        at_end = 1;
    }
    segment_fraction = path_position - segment;
    if (at_end && 1.0f <= segment_fraction) {
        segment_fraction = 1.0f;
        arrived = 1;
        pvars->unk_164 = path_position - pvars->distance / path->pts[segment].w;
    }
    hover_ride_path_point(pvars, path, segment, &moby->position, segment_fraction);
    target_rotation.x = 0.0f;
    if ((target_rotation.x < pvars->unk_180.w && segment == -1) || (pvars->unk_180.w < target_rotation.x && segment == 0)) {
        rider_carrier_lean_from_motion(moby, pvars, &previous_position, &target_rotation.x, &target_rotation.y);
        target_rotation.x = angle_add(target_rotation.x, stop_cuboid->angles.x);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.y = angle_add(target_rotation.y, stop_cuboid->angles.y);
        target_rotation.z = moby->rotation.z;
    } else if (segment >= path->count - 2) {
        rider_carrier_lean_from_motion(moby, pvars, &previous_position, &target_rotation.x, &target_rotation.y);
        target_rotation.x = -target_rotation.x;
        target_rotation.y = -target_rotation.y;
        target_rotation.x = angle_add(target_rotation.x, stop_cuboid->angles.x);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.y = angle_add(target_rotation.y, stop_cuboid->angles.y);
        target_rotation.z = stop_cuboid->angles.z;
    } else {
        look_ahead = pvars->distance * shuttle_fly_look_ahead_scale;
        if (shuttle_fly_max_look_ahead < look_ahead) {
            look_ahead = shuttle_fly_max_look_ahead;
        } else if (look_ahead < shuttle_fly_min_look_ahead) {
            look_ahead = shuttle_fly_min_look_ahead;
        }
        ahead_position = hover_ride_path_advance(pvars, path, &segment, pvars->unk_164, look_ahead);
        segment = ahead_position;
        hover_ride_path_point(pvars, path, segment, &ahead_point, ahead_position - segment);
        vec_sub_ab(&to_ahead, &ahead_point, &moby->position);
        target_rotation.y = -fast_atan2(vec_length_xy(&to_ahead), to_ahead.z);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.z = fast_atan2(to_ahead.x, to_ahead.y);
    }
    angle_approach(&moby->rotation.y, target_rotation.y, &pvars->goal2_x, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    angle_approach(&moby->rotation.z, target_rotation.z, &pvars->goal3_x, 0.0010471976f, 0.0010471976f, 0.10471976f, 0);
    target_rotation.x = angle_add(target_rotation.x, pvars->goal3_x * pvars->distance * -50.0f);
    if (0.43633232f < target_rotation.x) {
        target_rotation.x = 0.43633232f;
    } else if (target_rotation.x < -0.43633232f) {
        target_rotation.x = -0.43633232f;
    }
    angle_approach(&moby->rotation.x, target_rotation.x, &pvars->goal_x, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    target_rotation = stop_cuboid->angles;
    if (0.01f < __builtin_fabsf(angle_between(moby->rotation.x, target_rotation.x))
        || 0.01f < __builtin_fabsf(angle_between(moby->rotation.y, target_rotation.y))
        || 0.01f < __builtin_fabsf(angle_between(moby->rotation.z, target_rotation.z))) {
        arrived = 0;
    }
    return arrived ^ 1;
}
/* localdecomp:end func_L05_0032A4D8 */

/* localdecomp:start func_L05_0032AB50 */
typedef struct {
    u8 unk_00[0x70];
    s32 unk_70;
    u8 unk_74[0x80 - 0x74];
    s32 unk_80;
    u8 unk_84[4];
    s32 unk_88;
    s32 unk_8C;
    s32 unk_90[4];
    s32 unk_A0[4];
    s32 unk_B0[4];
    u8 unk_C0[0xE0 - 0xC0];
    s32 unk_E0[4];
    s32 unk_F0[4];
    u8 unk_100[0x130 - 0x100];
    s32 unk_130[8];
    f32 unk_150;
    f32 unk_154;
    f32 unk_158;
    s32 stop;
    u8 unk_160[0x16C - 0x160];
    s32 unk_16C;
} ShuttleSetupVars;
extern void spline_measure_segments(s32, s32);
extern void hover_ride_set_rest_pose(void *obj, Vec4 a, Vec4 b);
extern void hover_ride_set_pose(void *obj, void *target, Vec4 a, Vec4 b);
extern f32 rand_range(f32, f32);
extern void hover_ride_activate(struct Moby *, ShuttleSetupVars *);
extern void hover_ride_lights_spawn(struct Moby *, ShuttleSetupVars *);
extern void hover_ride_unlock_stops(struct Moby *, ShuttleSetupVars *);
extern s32 hover_ride_choose_stop(struct Moby *, ShuttleSetupVars *);
extern void moby_set_state(void *, s32, s32);


/* Sets up the moby on its first frame: prepares the lengths of its stops' paths, randomizes
   three phases and, if pvars +0x70 says it is unlocked, places it at a chosen stop's cuboid
   (state 2); otherwise it enters state 1 with no collision. */
void shuttle_init(struct Moby *moby, ShuttleSetupVars *pvars) {
    s32 i;
    s32 k;
    s32 j;
    s32 stop;
    Cuboid *stop_cuboid;
    Vec4 position;
    Vec4 rotation;

    for (i = 0; i < 4; i++) {
        if (pvars->unk_90[i] != -1) {
            spline_measure_segments(pvars->unk_A0[i], 0);
            if (pvars->unk_B0[i] != -1) {
                spline_measure_segments(pvars->unk_B0[i], 0);
            }
        }
    }
    for (k = 0; k < 4; k++) {
        if (pvars->unk_E0[k] != -1) {
            spline_measure_segments(pvars->unk_F0[k], 0);
        }
    }
    moby->draw_dist = 0x80;
    moby->update_dist = 0xFF;
    pvars->unk_16C = -1;
    pvars->unk_80 = 0;
    pvars->unk_8C = 0;
    position = *(Vec4 *)&moby->position;
    rotation = *(Vec4 *)&moby->rotation;
    hover_ride_set_rest_pose(pvars, position, rotation);
    pvars->unk_150 = rand_range(-0.2f, 0.2f);
    pvars->unk_154 = rand_range(0.0f, 3.1415927f);
    pvars->unk_158 = rand_range(0.0f, 3.1415927f);
    pvars->unk_88 = 0;
    for (j = 7; j >= 0; j--) {
        pvars->unk_130[j] = 0;
    }
    if (pvars->unk_70 == 0) {
        hover_ride_activate(moby, pvars);
    }
    hover_ride_lights_spawn(moby, pvars);
    hover_ride_unlock_stops(moby, pvars);
    if (pvars->unk_70 != 0) {
        moby_set_state(moby, 2, -1);
        stop = hover_ride_choose_stop(moby, pvars);
        pvars->stop = stop;
        stop_cuboid = cuboids + (pvars->unk_90[stop] << 7);
        position = *(Vec4 *)&*(vu0_q *)&stop_cuboid->position;
        rotation = *(Vec4 *)&*(vu0_q *)&stop_cuboid->angles;
        hover_ride_set_pose(moby, pvars, position, rotation);
    } else {
        pvars->stop = -1;
        moby_set_state(moby, 1, -1);
        moby->mode_flags |= 1;
        moby->collision = 0;
    }
}
/* localdecomp:end func_L05_0032AB50 */
