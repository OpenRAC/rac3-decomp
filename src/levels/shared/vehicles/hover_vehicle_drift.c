#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_drift.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/pad.h"
#include "structs/globals_movie.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00544580 */
#include "vu0.h"

typedef struct HoverVehicleDriftHoverDriftVars HoverVehicleDriftHoverDriftVars;
struct HoverVehicleDriftHoverDriftVars {
    u8 pad0[0x290];
    f32 unk_290;
    f32 unk_294;
    f32 unk_298;
    u8 pad1[0x384 - 0x29C];
    struct HoverVehicleDriftHoverDriftVehicle *vehicle;
};
struct HoverVehicleDriftHoverDriftVehicle {
    u8 pad0[0x2D8];
    s32 driver;
    s32 gunner;
    u8 pad1[0x300 - 0x2E0];
    u8 moving;
};
typedef struct HoverVehicleDriftHoverDriftVehicle HoverVehicleDriftHoverDriftVehicle;


extern s32 hover_vehicle_collide_move(void *);

/* Physics of a vehicle that is not being flown: damps its velocity and lets it fall (twice as
   fast when empty; with a gunner aboard the fall is damped instead), moves it, and records
   whether it is still in motion. Returns 1 if it hit something. */
s32 hover_vehicle_drift(struct Moby *moby) {
    HoverVehicleDriftHoverDriftVars *pvars = moby->pvar;
    s32 hit;

    pvars->unk_290 -= pvars->unk_290 * 0.060000002f;
    if (fabs_asm(pvars->unk_290) < 0.001f) {
        pvars->unk_290 = 0;
    }
    pvars->unk_294 -= pvars->unk_294 * 0.060000002f;
    if (fabs_asm(pvars->unk_294) < 0.001f) {
        pvars->unk_294 = 0;
    }
    if (pvars->vehicle != 0 && pvars->vehicle->gunner != 0) {
        pvars->unk_298 -= pvars->unk_298 * 0.060000002f;
        if (fabs_asm(pvars->unk_298) < 0.001f) {
            pvars->unk_298 = 0;
        }
    } else {
        pvars->unk_298 -= 0.00392f;
        if (pvars->vehicle != 0 && pvars->vehicle->gunner == 0 && pvars->vehicle->driver == 0) {
            pvars->unk_298 -= 0.00392f;
        }
    }
    hit = hover_vehicle_collide_move(moby);
    if (hit != 0 && pvars->unk_298 == 0.0f) {
        pvars->vehicle->moving = 0;
    } else {
        pvars->vehicle->moving = 1;
    }
    return hit;
}
/* localdecomp:end func_L39_00544580 */

/* localdecomp:start func_L39_005446C0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x110];
    f32 unk_110;
    f32 thrust;
    u8 pad118[0x2D0 - 0x118];
    s32 ground_frames;
    u8 pad2D4[0x320 - 0x2D4];
    s16 timer;
    u8 pad322[0x1A14 - 0x322];
    u8 is_local;
    u8 pad1A15[0x2534 - 0x1A15];
    struct Pad *unk_2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 player_index;
} HoverFlyDriver;
typedef struct {
    u8 pad0[0x270];
    vu0_q unk_270;
    u8 pad280[0x2D8 - 0x280];
    HoverFlyDriver *driver;
    u8 pad2DC[0x2F8 - 0x2DC];
    s32 unk_2F8;
    u8 pad2FC[0x310 - 0x2FC];
    f32 thrust;
} HoverFlyVehicle;
typedef struct {
    u8 pad0[0x290];
    vu0_v4 unk_290;
    f32 direction_x;
    f32 direction2_x;
    f32 angle;
    u8 pad2AC[4];
    f32 rotation_x;
    f32 unk_2B4;
    u8 pad2B8[0x350 - 0x2B8];
    f32 rotation_y;
    u8 pad354[0x384 - 0x354];
    HoverFlyVehicle *unk_384;
    u8 pad388[0x390 - 0x388];
    f32 unk_390;
    f32 unk_394;
    f32 unk_398;
    f32 unk_39C;
    u8 pad3A0[0x3BC - 0x3A0];
    s32 unk_3BC;
} HoverFlyVars;

extern struct Pad *mp_active_pad;
__asm__(".extern D_001D5A54_sda, 4");
extern s32 local_hero_vehicle_view_mode;
extern struct MpPlayerSettings mp_player_settings_005446C0;
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];

/* Flight model of a piloted vehicle: reads the driver's pad (turning, thrust, climb and look),
   applies drag and speed limits, moves it with collision, and tilts the body to match. Returns 1
   if it hit something. */
s32 hover_vehicle_fly(struct Moby *moby) {
    extern void matrix_transpose_rotation(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void matrix_from_angles(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length_xy(void *);
    extern f32 angle_add(f32, f32);
    extern s32 hover_vehicle_collide_move(void *);
    extern f32 angle_spring(f32 *pos, f32 target, f32 *vel, f32 moby, f32 b, f32 c, s32 mode);
    HoverFlyVars *pvars = moby->pvar;
    struct Pad *pad = mp_active_pad;
    HoverFlyVehicle *g;
    HoverFlyVehicle *g2;
    HoverFlyDriver *driver;
    HoverFlyDriver *p2;
    HoverFlyDriver *p3;
    vu0_v4 *vec;
    vu0_v4 m0[4];
    vu0_v4 lv40;
    vu0_v4 lv50;
    vu0_v4 lv60;
    vu0_v4 m70[4];
    vu0_v4 q80;
    vu0_v4 tmp;
    s32 hit;
    s32 idx;
    s32 b;
    s32 buttons;
    f32 climb;
    f32 thrust;
    f32 strafe;
    f32 look_sign;
    f32 turn;
    f32 t1;
    f32 t0;
    f32 turn_sign;
    f32 cur;
    f32 x;
    f32 x2;
    f32 p0;
    f32 p1;
    f32 pitch;
    f32 d;
    f32 max_pitch_deg = 20.0f;
    f32 min_pitch_deg = 15.0f;

    g = pvars->unk_384;
    if (g != 0) {
        driver = g->driver;
        if (driver != 0) {
            if (driver->is_local != 0) {
                local_hero_vehicle_view_mode = 2;
                g->unk_2F8 |= 0x800;
            }
            pad = pvars->unk_384->driver->unk_2534;
        }
    }
    vec = &pvars->unk_290;
    if (pvars->unk_3BC != 0) {
        matrix_transpose_rotation(m0, moby->matrix);
        vec4_transform(&lv40, vec, m0);
    }

    t1 = pvars->angle * 0.9f;
    climb = pvars->unk_290.z;
    climb *= 0.95f;
    pvars->angle = t1;
    vec_scale(vec, vec, 0.98f);
    pvars->unk_290.z = climb;

    p2 = pvars->unk_384->driver;
    idx = p2->player_index;
    t0 = p2->unk_110;
    b = mp_player_settings_005446C0.time[idx];
    if (pvars->unk_3BC != 0) {
        t0 = -t0;
    }
    strafe = t0;
    look_sign = -1.0f;
    if (net_camera_invert_y[b][idx] != 0) {
        look_sign = 1.0f;
    }
    turn_sign = 1.0f;
    if (net_camera_invert_x[b][idx] != 0) {
        turn_sign = -1.0f;
    }
    p2->ground_frames = 0;
    if (b == 0) {
        turn_sign = 1.0f;
    }
    buttons = pad->held;
    p3 = pvars->unk_384->driver;
    turn = -pad->rx * turn_sign;
    thrust = p3->thrust;
    climb = 0.0f;
    if (buttons & 4) {
        climb = 1.0f;
    }
    if (buttons & 1) {
        climb -= 1.0f;
    }
    if (buttons & 0x40) {
        climb += 1.0f;
    }
    if (buttons & 0x80) {
        climb -= 1.0f;
    }
    if (1.0f < climb) {
        climb = 1.0f;
    }
    if (climb < -1.0f) {
        climb = -1.0f;
    }
    if (pvars->unk_384 != 0 && p3 != 0 && p3->timer > 0) {
        turn = 0.0f;
        climb = 0.0f;
        thrust = 0.0f;
        strafe = 0.0f;
    }

    d = (climb + 1.0f) * 0.5f * 0.087266475f + 0.052359879f - pvars->unk_390;
    if (0.0034906587f < d) {
        d = 0.0034906587f;
    } else if (d < -0.0034906587f) {
        d = -0.0034906587f;
    }
    pvars->unk_390 = pvars->unk_390 + d;
    strafe *= 0.008f;
    turn *= 0.0029321532f;
    thrust *= 0.014f;
    /* BUG: both branches do the same. */
    if (0.0f < climb) {
        climb *= 0.014f;
    } else {
        climb *= 0.014f;
    }
    x = angle_add(pvars->angle, turn);
    pvars->angle = x;
    if (0.20943952f < x) {
        pvars->angle = 0.20943952f;
    } else if (x < -0.20943952f) {
        pvars->angle = -0.20943952f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.z = angle_add(moby->rotation.z, pvars->angle);
    }
    lv60.x = thrust;
    lv60.y = strafe;
    lv60.z = climb;
    qzero(&q80);
    q80.z = moby->rotation.z;
    matrix_from_angles(m70, &q80);
    strafe = 0.48000002f;
    vec4_transform(&lv60, &lv60, m70);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->unk_290));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(lv60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->unk_290) : "j"(qr));
        *(vu0_q *)&tmp = qr;
    }
    thrust = vec_length_xy(vec);
    if (strafe < thrust) {
        climb = strafe / thrust;
        pvars->unk_290.x *= climb;
        pvars->unk_290.y *= climb;
        thrust = strafe;
    }
    pvars->unk_384->thrust = thrust;
    x2 = pvars->unk_290.z;
    if (0.28000003f < x2) {
        pvars->unk_290.z = 0.28000003f;
    } else if (x2 < -0.28000003f) {
        pvars->unk_290.z = -0.28000003f;
    }
    pvars->unk_384->unk_270 = *(vu0_q *)&pvars->unk_290;
    hit = hover_vehicle_collide_move(moby);

    if (pvars->unk_3BC != 0) {
        turn = (pvars->unk_394 - pvars->unk_39C) * -0.8f;
    } else {
        turn = (pvars->unk_39C - pvars->unk_394) * -0.8f;
    }
    angle_spring(&pvars->rotation_x, turn, &pvars->direction_x, 0.01008f, 0.28800002f, 0.024434611f, 0);
    if (0.3f < pvars->rotation_x) {
        pvars->rotation_x = 0.3f;
    }
    if (pvars->rotation_x < -0.3f) {
        pvars->rotation_x = -0.3f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.x = pvars->rotation_x;
    }

    pitch = pad->ry;
    g2 = pvars->unk_384;
    if (g2 != 0 && g2->driver != 0 && g2->driver->timer > 0) {
        pitch = 0.0f;
    }
    pvars->rotation_y = pvars->rotation_y + pitch * -0.012f * look_sign;
    if (max_pitch_deg * 0.017453292f < pvars->rotation_y) {
        pvars->rotation_y = max_pitch_deg * 0.017453292f;
    }
    if (pvars->rotation_y < -min_pitch_deg * 0.017453292f) {
        pvars->rotation_y = -min_pitch_deg * 0.017453292f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.y = pvars->rotation_y;
        if (pvars->unk_3BC != 0) {
            vec4_transform(&lv50, vec, m0);
        }
    }
    turn = (lv50.x - lv40.x) * 45.0f;
    thrust = 0.008f;
    if (fabs_asm(turn) <= 0.001f) {
        thrust = 0.000800000038f;
    }
    angle_spring(&pvars->unk_2B4, turn, &pvars->direction2_x, thrust * 1.44f, 0.28800002f, 0.034906588f, 0);
    if (0.55f < pvars->unk_2B4) {
        pvars->unk_2B4 = 0.55f;
    }
    if (pvars->unk_2B4 < -0.5f) {
        pvars->unk_2B4 = -0.5f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.y = angle_add(moby->rotation.y, pvars->unk_2B4);
    }
    return hit;
}
/* localdecomp:end func_L39_005446C0 */

/* localdecomp:start func_L39_00544DF8 */

extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 particle_spawn_jet_mp(void *, void *, void *, void *, s32);
extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L39_0024AEE0, 8");
extern HoverVehicleExhaustSpawnView hover_vehicle_exhaust_particle_types[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AF10, 4");
extern f32 hover_vehicle_exhaust_jitter;
__asm__(".extern D_L39_0024AF14, 4");
extern f32 hover_vehicle_exhaust_speed_min;
__asm__(".extern D_L39_0024AF18, 4");
extern f32 hover_vehicle_exhaust_speed_max;
__asm__(".extern D_L39_0024AF1C, 4");
extern f32 hover_vehicle_exhaust_speed_scale_min;
__asm__(".extern D_L39_0024AF20, 4");
extern f32 hover_vehicle_exhaust_speed_scale_max;

/* Spawns the exhaust particles of a vehicle: three streams from each of its two nozzle points (6
   and 7), thrown faster the faster it moves. */
void hover_vehicle_exhaust_spawn(struct Moby *moby) {
    struct HoverVehicle3Vars *pvars = moby->pvar;
    f32 yaw;
    f32 pitch;
    f32 speed_scale;
    s32 i;
    s32 color_row;
    HoverVehicleExhaustSpawnView particle_velocity;
    HoverVehicleExhaustSpawnView v1;
    HoverVehicleExhaustSpawnView v2;
    HoverVehicleExhaustSpawnView v3;
    HoverVehicleExhaustSpawnView v4;

    yaw = angle_sub(moby->rotation.y, pvars->unk_2C4);
    pitch = pvars->pitch;
    *(vu0_q *)&particle_velocity = 0;
    speed_scale = ((struct HoverVehicleBobVehicle *)pvars->vehicle)->unk_310 / 0.48000002f;
    if (speed_scale > 1.0f) {
        speed_scale = 1.0f;
    } else if (speed_scale < 0.5f) {
        speed_scale = 0.5f;
    }
    color_row = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i == 0 ? 6 : 7, &v1);
        v1.v[3] = 0.0f;
        v2 = v1;
        v3 = v1;
        v4 = v1;
        vec_jitter(&v2, hover_vehicle_exhaust_jitter);
        vec_jitter(&v3, hover_vehicle_exhaust_jitter);
        vec_jitter(&v4, hover_vehicle_exhaust_jitter);
        dir_from_angles(&particle_velocity, -(rand_range_mp(hover_vehicle_exhaust_speed_min, hover_vehicle_exhaust_speed_max) * 0.020000001f) * speed_scale, pitch, yaw);
        particle_spawn_jet_mp(moby, &v2, &particle_velocity, &hover_vehicle_exhaust_particle_types[color_row][0], 1);
        vec_scale(&particle_velocity, &particle_velocity, rand_range_mp(hover_vehicle_exhaust_speed_scale_min, hover_vehicle_exhaust_speed_scale_max));
        particle_spawn_jet_mp(moby, &v3, &particle_velocity, &hover_vehicle_exhaust_particle_types[color_row][1], 1);
        vec_scale(&particle_velocity, &particle_velocity, rand_range_mp(hover_vehicle_exhaust_speed_scale_min, hover_vehicle_exhaust_speed_scale_max));
        particle_spawn_jet_mp(moby, &v4, &particle_velocity, &hover_vehicle_exhaust_particle_types[color_row][2], 1);
    }
}
/* localdecomp:end func_L39_00544DF8 */

/* localdecomp:start func_L39_00545028 */

extern struct MpPlayerSettings mp_player_settings;
extern f32 approach_float(f32 *, f32, f32);
extern void hover_vehicle_exhaust_spawn(struct Moby *);
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_spring(f32 *pos, f32 target, f32 *vel, f32 a, f32 b, f32 c, s32 mode);
extern void matrix_from_angles_xyz(void *, void *);

/* Animates a vehicle's movable joints from the driver's pad: eases two pairs of joint angles
   toward targets set by the sticks, springs the body joint, and spawns the exhaust while there
   is a driver record. */
void hover_vehicle_joints_update(struct Moby *moby) {
    struct HoverVehicle3Vars *pvars = moby->pvar;
    HoverJointDriver *driver;
    HoverJointPad *pad;
    HoverJointDriver *r;
    f32 left_target = 0.0f;
    f32 right_target = 0.0f;
    f32 roll_target = 0.0f;
    f32 f;
    f32 m;
    f32 d;
    f32 sgn;
    s32 b;
    f32 k;
    f32 t;
    f32 v;

    if (pvars->vehicle != 0) {
        driver = ((HoverJointVehicle *)pvars->vehicle)->unk_2D8;
        if (driver != 0) {
            pad = driver->unk_2534;
        }
        if (((HoverJointVehicle *)pvars->vehicle)->unk_2D8 == 0) {
            approach_float(&pvars->unk_390, 0.05235988f, 0.0034906587f);
        } else {
            f = driver->unk_110;
            m = fabs_asm(f);
            if (pvars->vehicle != 0 && driver != 0 && driver->unk_320 > 0) {
                f = 0.0f;
            }
            if (f > 0.0f) {
                right_target = m * -0.6f;
            } else if (f < 0.0f) {
                left_target = m * -0.6f;
            }
            roll_target = f * 0.3f;

            f = ((HoverJointVehicle *)pvars->vehicle)->unk_2D8->unk_114;
            if ((HoverJointVehicle *)(void *)pvars->vehicle != 0 && ((HoverJointVehicle *)pvars->vehicle)->unk_2D8 != 0 && ((HoverJointVehicle *)pvars->vehicle)->unk_2D8->unk_320 > 0) {
                f = 0.0f;
            }
            m = fabs_asm(f);
            if (f > 0.0f) {
                d = m * 0.5f;
                right_target += d;
                left_target += d;
            } else if (f < 0.0f) {
                d = m * -0.6f;
                right_target += d;
                left_target += d;
            }

            r = ((HoverJointVehicle *)pvars->vehicle)->unk_2D8;
            b = mp_player_settings.time[r->unk_2544];
            sgn = 1.0f;
            if (net_camera_invert_x[b][r->unk_2544] != 0) {
                sgn = -1.0f;
            }
            if (b == 0) {
                sgn = 1.0f;
            }
            f = pad->unk_100 * sgn;
            if ((HoverJointVehicle *)(void *)pvars->vehicle != 0 && ((HoverJointVehicle *)pvars->vehicle)->unk_2D8 != 0 && ((HoverJointVehicle *)pvars->vehicle)->unk_2D8->unk_320 > 0) {
                f = 0.0f;
            }
            m = fabs_asm(f);
            if (f > 0.0f) {
                right_target += m * -0.6f;
                left_target += m * 0.5f;
            } else if (f < 0.0f) {
                right_target += m * 0.5f;
                left_target += m * -0.6f;
            }
            if (right_target > 0.5f) {
                right_target = 0.5f;
            }
            if (right_target < -0.6f) {
                right_target = -0.6f;
            }
            if (left_target > 0.5f) {
                left_target = 0.5f;
            }
            if (left_target < -0.6f) {
                left_target = -0.6f;
            }
            roll_target += f * 0.3f;
            if (roll_target > 0.3f) {
                roll_target = 0.3f;
            }
            if (roll_target < -0.3f) {
                roll_target = -0.3f;
            }
            if (pvars->unk_3BC == 0) {
                t = right_target;
                right_target = left_target;
                left_target = t;
            }
        }
        hover_vehicle_exhaust_spawn(moby);
    }
    k = 0.03490659f;
    pvars->unk_388 = angle_sub(pvars->unk_388, pvars->unk_390);
    pvars->unk_38C = angle_add(pvars->unk_38C, pvars->unk_390);
    quat_from_axis_rotation(&pvars->unk_00[160], 2, pvars->unk_388);
    quat_from_axis_rotation(&pvars->unk_00[224], 2, pvars->unk_38C);
    approach_float(&pvars->unk_394, right_target, k);
    approach_float(&pvars->unk_39C, left_target, k);
    quat_from_axis_rotation(&pvars->unk_00[288], 1, pvars->unk_394);
    quat_from_axis_rotation(&pvars->unk_00[352], 1, pvars->unk_39C);
    v = angle_add(pvars->unk_350, pvars->unk_2B4);
    angle_spring(&pvars->unk_2C4, -v, pvars->direction, 0.028800001f, 0.21600002f, k, 0);
    angle_spring(&pvars->pitch, pvars->unk_3BC != 0 ? -roll_target : roll_target, pvars->direction2, 0.011520001f, 0.28800002f, k, 0);
    matrix_from_angles_xyz(&pvars->quat, pvars->angles);
    pvars->quat2 = pvars->quat;
}
/* localdecomp:end func_L39_00545028 */
