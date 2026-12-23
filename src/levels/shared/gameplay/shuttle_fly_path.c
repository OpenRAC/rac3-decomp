#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_0032A4D8 */
typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} ShuttlePath;
typedef struct {
    u8 pad0[0x90];
    s32 t90[4];
    u8 padA0[0x15C - 0xA0];
    s32 i15C;
    s32 i160;
    f32 f164;
    f32 f168;
    u8 pad16C[4];
    f32 f170;
    f32 f174;
    f32 f178;
    u8 pad17C[4];
    vu0_v4 v180;
    vu0_v4 v190;
} ShuttleFlightVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0xC0 - 0x20];
    u8 mC0[0x30];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} ShuttleMoby;
typedef struct {
    u8 pad0[0x70];
    vu0_v4 r70;
} ShuttleStopCuboid;
extern ShuttlePath *map_path_table[];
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
extern f32 func_L01_00477ED0(s32, s32, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 hover_ride_path_advance(ShuttleFlightVars *, ShuttlePath *, s32 *, f32, f32);
extern void hover_ride_path_point(ShuttleFlightVars *, ShuttlePath *, s32, void *, f32);
extern void rider_carrier_lean_from_motion(ShuttleMoby *, ShuttleFlightVars *, void *, f32 *, f32 *);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_between(f32, f32);

/* Flies the moby one frame along its current path towards a stop, easing speed and turning and
   banking it, and matching the stop cuboid's rotation at the ends. Returns 0 once it is at the
   end of the path and level with that rotation, otherwise 1. */
s32 shuttle_fly_path(ShuttleMoby *moby, ShuttleFlightVars *pvars) {
    vu0_v4 segment_dir;
    vu0_v4 previous_position = moby->pos;
    vu0_v4 target_rotation;
    vu0_v4 ahead_point;
    vu0_v4 to_ahead;
    f32 tmp;
    s32 segment;
    ShuttlePath *path = map_path_table[pvars->i160];
    ShuttleStopCuboid *stop_cuboid = (ShuttleStopCuboid *)(cuboids + (pvars->t90[pvars->i15C] << 7));
    f32 distance_left = func_L01_00477ED0(pvars->i160, 1, pvars->v180.w, pvars->f164, 20.0f);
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

    if (pvars->f164 < 0.0f) {
        vec_sub_ba(&segment_dir, &path->pts[0], &pvars->v180);
    } else {
        segment = pvars->f164;
        if (segment == path->n - 1) {
            vec_sub_ba(&segment_dir, &pvars->v190, &path->pts[segment]);
        } else {
            vec_sub_ba(&segment_dir, &path->pts[segment + 1], &path->pts[segment]);
        }
    }
    vec_set_length(&segment_dir, &segment_dir, 1.0f);
    facing_dot = vec3_dot(&segment_dir, moby->mC0);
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
    approach_eased(&tmp, &pvars->f168, distance_left, 0.0032000002f, 0.0032000002f, speed_limit * 0.020000001f);
    arrived = 0;
    path_position = hover_ride_path_advance(pvars, path, &segment, pvars->f164, pvars->f168);
    pvars->f164 = path_position;
    at_end = 0;
    if (segment >= path->n - 1) {
        segment = path->n - 1;
        at_end = 1;
    }
    segment_fraction = path_position - segment;
    if (at_end && 1.0f <= segment_fraction) {
        segment_fraction = 1.0f;
        arrived = 1;
        pvars->f164 = path_position - pvars->f168 / path->pts[segment].w;
    }
    hover_ride_path_point(pvars, path, segment, &moby->pos, segment_fraction);
    target_rotation.x = 0.0f;
    if ((target_rotation.x < pvars->v180.w && segment == -1) || (pvars->v180.w < target_rotation.x && segment == 0)) {
        rider_carrier_lean_from_motion(moby, pvars, &previous_position, &target_rotation.x, &target_rotation.y);
        target_rotation.x = angle_add(target_rotation.x, stop_cuboid->r70.x);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.y = angle_add(target_rotation.y, stop_cuboid->r70.y);
        target_rotation.z = moby->fF8;
    } else if (segment >= path->n - 2) {
        rider_carrier_lean_from_motion(moby, pvars, &previous_position, &target_rotation.x, &target_rotation.y);
        target_rotation.x = -target_rotation.x;
        target_rotation.y = -target_rotation.y;
        target_rotation.x = angle_add(target_rotation.x, stop_cuboid->r70.x);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.y = angle_add(target_rotation.y, stop_cuboid->r70.y);
        target_rotation.z = stop_cuboid->r70.z;
    } else {
        look_ahead = pvars->f168 * shuttle_fly_look_ahead_scale;
        if (shuttle_fly_max_look_ahead < look_ahead) {
            look_ahead = shuttle_fly_max_look_ahead;
        } else if (look_ahead < shuttle_fly_min_look_ahead) {
            look_ahead = shuttle_fly_min_look_ahead;
        }
        ahead_position = hover_ride_path_advance(pvars, path, &segment, pvars->f164, look_ahead);
        segment = ahead_position;
        hover_ride_path_point(pvars, path, segment, &ahead_point, ahead_position - segment);
        vec_sub_ab(&to_ahead, &ahead_point, &moby->pos);
        target_rotation.y = -fast_atan2(vec_length_xy(&to_ahead), to_ahead.z);
        if (0.43633232f < target_rotation.y) {
            target_rotation.y = 0.43633232f;
        } else if (target_rotation.y < -0.43633232f) {
            target_rotation.y = -0.43633232f;
        }
        target_rotation.z = fast_atan2(to_ahead.x, to_ahead.y);
    }
    angle_approach(&moby->fF4, target_rotation.y, &pvars->f174, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    angle_approach(&moby->fF8, target_rotation.z, &pvars->f178, 0.0010471976f, 0.0010471976f, 0.10471976f, 0);
    target_rotation.x = angle_add(target_rotation.x, pvars->f178 * pvars->f168 * -50.0f);
    if (0.43633232f < target_rotation.x) {
        target_rotation.x = 0.43633232f;
    } else if (target_rotation.x < -0.43633232f) {
        target_rotation.x = -0.43633232f;
    }
    angle_approach(&moby->fF0, target_rotation.x, &pvars->f170, 0.00069813174f, 0.00069813174f, 0.10471976f, 0);
    target_rotation = stop_cuboid->r70;
    if (0.01f < __builtin_fabsf(angle_between(moby->fF0, target_rotation.x))
        || 0.01f < __builtin_fabsf(angle_between(moby->fF4, target_rotation.y))
        || 0.01f < __builtin_fabsf(angle_between(moby->fF8, target_rotation.z))) {
        arrived = 0;
    }
    return arrived ^ 1;
}
/* localdecomp:end func_L05_0032A4D8 */

/* localdecomp:start func_L05_0032AB50 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_0032AB50;
typedef struct {
    u8 p0[0x70];
    s32 f70;
    u8 p74[0x80 - 0x74];
    s32 f80;
    u8 p84[4];
    s32 f88;
    s32 f8C;
    s32 t90[4];
    s32 tA0[4];
    s32 tB0[4];
    u8 pC0[0xE0 - 0xC0];
    s32 tE0[4];
    s32 tF0[4];
    u8 p100[0x130 - 0x100];
    s32 t130[8];
    f32 f150;
    f32 f154;
    f32 f158;
    s32 f15C;
    u8 p160[0x16C - 0x160];
    s32 f16C;
} ShuttleSetupVars;
extern u8 *cuboids;
extern void spline_measure_segments(s32, s32);
extern void hover_ride_set_rest_pose(void *obj, Vec4_0032AB50 a, Vec4_0032AB50 b);
extern void hover_ride_set_pose(void *obj, void *target, Vec4_0032AB50 a, Vec4_0032AB50 b);
extern f32 rand_range(f32, f32);
extern void hover_ride_activate(u8 *, ShuttleSetupVars *);
extern void hover_ride_lights_spawn(u8 *, ShuttleSetupVars *);
extern void hover_ride_unlock_stops(u8 *, ShuttleSetupVars *);
extern s32 hover_ride_choose_stop(u8 *, ShuttleSetupVars *);
extern void moby_set_state(void *, s32, s32);

/* Sets up the moby on its first frame: prepares the lengths of its stops' paths, randomizes
   three phases and, if pvars +0x70 says it is unlocked, places it at a chosen stop's cuboid
   (state 2); otherwise it enters state 1 with no collision. */
void shuttle_init(u8 *moby, ShuttleSetupVars *pvars) {
    s32 i;
    s32 k;
    s32 j;
    s32 stop;
    u8 *stop_cuboid;
    Vec4_0032AB50 position;
    Vec4_0032AB50 rotation;

    for (i = 0; i < 4; i++) {
        if (pvars->t90[i] != -1) {
            spline_measure_segments(pvars->tA0[i], 0);
            if (pvars->tB0[i] != -1) {
                spline_measure_segments(pvars->tB0[i], 0);
            }
        }
    }
    for (k = 0; k < 4; k++) {
        if (pvars->tE0[k] != -1) {
            spline_measure_segments(pvars->tF0[k], 0);
        }
    }
    *(u16 *)(moby + 0x32) = 0x80;
    moby[0x30] = 0xFF;
    pvars->f16C = -1;
    pvars->f80 = 0;
    pvars->f8C = 0;
    position = *(Vec4_0032AB50 *)(moby + 0x10);
    rotation = *(Vec4_0032AB50 *)(moby + 0xF0);
    hover_ride_set_rest_pose(pvars, position, rotation);
    pvars->f150 = rand_range(-0.2f, 0.2f);
    pvars->f154 = rand_range(0.0f, 3.1415927f);
    pvars->f158 = rand_range(0.0f, 3.1415927f);
    pvars->f88 = 0;
    for (j = 7; j >= 0; j--) {
        pvars->t130[j] = 0;
    }
    if (pvars->f70 == 0) {
        hover_ride_activate(moby, pvars);
    }
    hover_ride_lights_spawn(moby, pvars);
    hover_ride_unlock_stops(moby, pvars);
    if (pvars->f70 != 0) {
        moby_set_state(moby, 2, -1);
        stop = hover_ride_choose_stop(moby, pvars);
        pvars->f15C = stop;
        stop_cuboid = cuboids + (pvars->t90[stop] << 7);
        position = *(Vec4_0032AB50 *)(stop_cuboid + 0x30);
        rotation = *(Vec4_0032AB50 *)(stop_cuboid + 0x70);
        hover_ride_set_pose(moby, pvars, position, rotation);
    } else {
        pvars->f15C = -1;
        moby_set_state(moby, 1, -1);
        *(u16 *)(moby + 0x34) |= 1;
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L05_0032AB50 */
