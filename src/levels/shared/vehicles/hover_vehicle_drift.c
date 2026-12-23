#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_drift.h"

/* localdecomp:start func_L39_00544580 */
#include "vu0.h"

typedef struct HoverDriftVars HoverDriftVars;
struct HoverDriftVars {
    u8 pad0[0x290];
    f32 f290;
    f32 f294;
    f32 f298;
    u8 pad1[0x384 - 0x29C];
    struct HoverDriftVehicle *vehicle;
};
struct HoverDriftVehicle {
    u8 pad0[0x2D8];
    s32 driver;
    s32 gunner;
    u8 pad1[0x300 - 0x2E0];
    u8 moving;
};
typedef struct HoverDriftVehicle HoverDriftVehicle;

typedef struct {
    u8 pad0[0x68];
    HoverDriftVars *f68;
} HoverDriftMoby;

extern s32 hover_vehicle_collide_move(void *);

/* Physics of a vehicle that is not being flown: damps its velocity and lets it fall (twice as
   fast when empty; with a gunner aboard the fall is damped instead), moves it, and records
   whether it is still in motion. Returns 1 if it hit something. */
s32 hover_vehicle_drift(HoverDriftMoby *moby) {
    HoverDriftVars *pvars = moby->f68;
    s32 hit;

    pvars->f290 -= pvars->f290 * 0.060000002f;
    if (fabs_asm(pvars->f290) < 0.001f) {
        pvars->f290 = 0;
    }
    pvars->f294 -= pvars->f294 * 0.060000002f;
    if (fabs_asm(pvars->f294) < 0.001f) {
        pvars->f294 = 0;
    }
    if (pvars->vehicle != 0 && pvars->vehicle->gunner != 0) {
        pvars->f298 -= pvars->f298 * 0.060000002f;
        if (fabs_asm(pvars->f298) < 0.001f) {
            pvars->f298 = 0;
        }
    } else {
        pvars->f298 -= 0.00392f;
        if (pvars->vehicle != 0 && pvars->vehicle->gunner == 0 && pvars->vehicle->driver == 0) {
            pvars->f298 -= 0.00392f;
        }
    }
    hit = hover_vehicle_collide_move(moby);
    if (hit != 0 && pvars->f298 == 0.0f) {
        pvars->vehicle->moving = 0;
    } else {
        pvars->vehicle->moving = 1;
    }
    return hit;
}
/* localdecomp:end func_L39_00544580 */

/* localdecomp:start func_L39_005446C0 */
#include "vu0.h"

typedef int u128_005446C0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x1A0 - 0x108];
    s32 f1A0;
} HoverFlyPad;
typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x2D0 - 0x118];
    s32 f2D0;
    u8 pad2D4[0x320 - 0x2D4];
    s16 f320;
    u8 pad322[0x1A14 - 0x322];
    u8 f1A14;
    u8 pad1A15[0x2534 - 0x1A15];
    HoverFlyPad *f2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 f2544;
} HoverFlyDriver;
typedef struct {
    u8 pad0[0x270];
    u128_005446C0 q270;
    u8 pad280[0x2D8 - 0x280];
    HoverFlyDriver *f2D8;
    u8 pad2DC[0x2F8 - 0x2DC];
    s32 f2F8;
    u8 pad2FC[0x310 - 0x2FC];
    f32 f310;
} HoverFlyVehicle;
typedef struct {
    u8 pad0[0x290];
    vu0_v4 v290;
    f32 f2A0;
    f32 f2A4;
    f32 f2A8;
    u8 pad2AC[4];
    f32 f2B0;
    f32 f2B4;
    u8 pad2B8[0x350 - 0x2B8];
    f32 f350;
    u8 pad354[0x384 - 0x354];
    HoverFlyVehicle *f384;
    u8 pad388[0x390 - 0x388];
    f32 f390;
    f32 f394;
    f32 f398;
    f32 f39C;
    u8 pad3A0[0x3BC - 0x3A0];
    s32 f3BC;
} HoverFlyVars;
typedef struct {
    u8 pad0[0x68];
    HoverFlyVars *f68;
    u8 pad6C[0xC0 - 0x6C];
    u8 mC0[0x30];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} HoverFlyMoby;
typedef struct {
    u8 pad[0xA4];
    u8 fA4[4];
} G_005446C0;

extern HoverFlyPad *mp_active_pad;
__asm__(".extern D_001D5A54_sda, 4");
extern s32 local_hero_vehicle_view_mode;
extern G_005446C0 mp_player_settings_005446C0;
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];

/* Flight model of a piloted vehicle: reads the driver's pad (turning, thrust, climb and look),
   applies drag and speed limits, moves it with collision, and tilts the body to match. Returns 1
   if it hit something. */
s32 hover_vehicle_fly(HoverFlyMoby *moby) {
    extern void matrix_transpose_rotation(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void matrix_from_angles(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length_xy(void *);
    extern f32 angle_add(f32, f32);
    extern s32 hover_vehicle_collide_move(void *);
    extern f32 angle_spring(f32 *pos, f32 target, f32 *vel, f32 moby, f32 b, f32 c, s32 mode);
    HoverFlyVars *pvars = moby->f68;
    HoverFlyPad *pad = mp_active_pad;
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

    g = pvars->f384;
    if (g != 0) {
        driver = g->f2D8;
        if (driver != 0) {
            if (driver->f1A14 != 0) {
                local_hero_vehicle_view_mode = 2;
                g->f2F8 |= 0x800;
            }
            pad = pvars->f384->f2D8->f2534;
        }
    }
    vec = &pvars->v290;
    if (pvars->f3BC != 0) {
        matrix_transpose_rotation(m0, moby->mC0);
        vec4_transform(&lv40, vec, m0);
    }

    t1 = pvars->f2A8 * 0.9f;
    climb = pvars->v290.z;
    climb *= 0.95f;
    pvars->f2A8 = t1;
    vec_scale(vec, vec, 0.98f);
    pvars->v290.z = climb;

    p2 = pvars->f384->f2D8;
    idx = p2->f2544;
    t0 = p2->f110;
    b = mp_player_settings_005446C0.fA4[idx];
    if (pvars->f3BC != 0) {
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
    p2->f2D0 = 0;
    if (b == 0) {
        turn_sign = 1.0f;
    }
    buttons = pad->f1A0;
    p3 = pvars->f384->f2D8;
    turn = -pad->f100 * turn_sign;
    thrust = p3->f114;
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
    if (pvars->f384 != 0 && p3 != 0 && p3->f320 > 0) {
        turn = 0.0f;
        climb = 0.0f;
        thrust = 0.0f;
        strafe = 0.0f;
    }

    d = (climb + 1.0f) * 0.5f * 0.087266475f + 0.052359879f - pvars->f390;
    if (0.0034906587f < d) {
        d = 0.0034906587f;
    } else if (d < -0.0034906587f) {
        d = -0.0034906587f;
    }
    pvars->f390 = pvars->f390 + d;
    strafe *= 0.008f;
    turn *= 0.0029321532f;
    thrust *= 0.014f;
    if (0.0f < climb) {
        climb *= 0.014f;
    } else {
        climb *= 0.014f;
    }
    x = angle_add(pvars->f2A8, turn);
    pvars->f2A8 = x;
    if (0.20943952f < x) {
        pvars->f2A8 = 0.20943952f;
    } else if (x < -0.20943952f) {
        pvars->f2A8 = -0.20943952f;
    }
    if (pvars->f3BC != 0) {
        moby->fF8 = angle_add(moby->fF8, pvars->f2A8);
    }
    lv60.x = thrust;
    lv60.y = strafe;
    lv60.z = climb;
    qzero(&q80);
    q80.z = moby->fF8;
    matrix_from_angles(m70, &q80);
    strafe = 0.48000002f;
    vec4_transform(&lv60, &lv60, m70);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->v290));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(lv60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->v290) : "j"(qr));
        *(vu0_q *)&tmp = qr;
    }
    thrust = vec_length_xy(vec);
    if (strafe < thrust) {
        climb = strafe / thrust;
        pvars->v290.x *= climb;
        pvars->v290.y *= climb;
        thrust = strafe;
    }
    pvars->f384->f310 = thrust;
    x2 = pvars->v290.z;
    if (0.28000003f < x2) {
        pvars->v290.z = 0.28000003f;
    } else if (x2 < -0.28000003f) {
        pvars->v290.z = -0.28000003f;
    }
    pvars->f384->q270 = *(u128_005446C0 *)&pvars->v290;
    hit = hover_vehicle_collide_move(moby);

    if (pvars->f3BC != 0) {
        turn = (pvars->f394 - pvars->f39C) * -0.8f;
    } else {
        turn = (pvars->f39C - pvars->f394) * -0.8f;
    }
    angle_spring(&pvars->f2B0, turn, &pvars->f2A0, 0.01008f, 0.28800002f, 0.024434611f, 0);
    if (0.3f < pvars->f2B0) {
        pvars->f2B0 = 0.3f;
    }
    if (pvars->f2B0 < -0.3f) {
        pvars->f2B0 = -0.3f;
    }
    if (pvars->f3BC != 0) {
        moby->fF0 = pvars->f2B0;
    }

    pitch = pad->f104;
    g2 = pvars->f384;
    if (g2 != 0 && g2->f2D8 != 0 && g2->f2D8->f320 > 0) {
        pitch = 0.0f;
    }
    pvars->f350 = pvars->f350 + pitch * -0.012f * look_sign;
    if (max_pitch_deg * 0.017453292f < pvars->f350) {
        pvars->f350 = max_pitch_deg * 0.017453292f;
    }
    if (pvars->f350 < -min_pitch_deg * 0.017453292f) {
        pvars->f350 = -min_pitch_deg * 0.017453292f;
    }
    if (pvars->f3BC != 0) {
        moby->fF4 = pvars->f350;
        if (pvars->f3BC != 0) {
            vec4_transform(&lv50, vec, m0);
        }
    }
    turn = (lv50.x - lv40.x) * 45.0f;
    thrust = 0.008f;
    if (fabs_asm(turn) <= 0.001f) {
        thrust = 0.000800000038f;
    }
    angle_spring(&pvars->f2B4, turn, &pvars->f2A4, thrust * 1.44f, 0.28800002f, 0.034906588f, 0);
    if (0.55f < pvars->f2B4) {
        pvars->f2B4 = 0.55f;
    }
    if (pvars->f2B4 < -0.5f) {
        pvars->f2B4 = -0.5f;
    }
    if (pvars->f3BC != 0) {
        moby->fF4 = angle_add(moby->fF4, pvars->f2B4);
    }
    return hit;
}
/* localdecomp:end func_L39_005446C0 */

/* localdecomp:start func_L39_00544DF8 */
typedef int u128_00544DF8 __attribute__((mode(TI)));
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_00544DF8;

extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range_mp(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 func_L39_005CF720(void *, void *, void *, void *, s32);
extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L39_0024AEE0, 8");
extern V_00544DF8 hover_vehicle_exhaust_particle_types[][3] __attribute__((section(".sdata")));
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
void hover_vehicle_exhaust_spawn(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 yaw;
    f32 pitch;
    f32 speed_scale;
    s32 i;
    s32 color_row;
    V_00544DF8 particle_velocity;
    V_00544DF8 v1;
    V_00544DF8 v2;
    V_00544DF8 v3;
    V_00544DF8 v4;

    yaw = angle_sub(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x2C4));
    pitch = *(f32 *)(pvars + 0x2C8);
    *(u128_00544DF8 *)&particle_velocity = 0;
    speed_scale = *(f32 *)(*(u8 **)(pvars + 0x384) + 0x310) / 0.48000002f;
    if (speed_scale > 1.0f) {
        speed_scale = 1.0f;
    } else if (speed_scale < 0.5f) {
        speed_scale = 0.5f;
    }
    color_row = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i == 0 ? 6 : 7, &v1);
        v1.v[3] = 0.0f;
        *(u128_00544DF8 *)&v2 = *(u128_00544DF8 *)&v1;
        *(u128_00544DF8 *)&v3 = *(u128_00544DF8 *)&v1;
        *(u128_00544DF8 *)&v4 = *(u128_00544DF8 *)&v1;
        vec_jitter(&v2, hover_vehicle_exhaust_jitter);
        vec_jitter(&v3, hover_vehicle_exhaust_jitter);
        vec_jitter(&v4, hover_vehicle_exhaust_jitter);
        dir_from_angles(&particle_velocity, -(rand_range_mp(hover_vehicle_exhaust_speed_min, hover_vehicle_exhaust_speed_max) * 0.020000001f) * speed_scale, pitch, yaw);
        func_L39_005CF720(moby, &v2, &particle_velocity, &hover_vehicle_exhaust_particle_types[color_row][0], 1);
        vec_scale(&particle_velocity, &particle_velocity, rand_range_mp(hover_vehicle_exhaust_speed_scale_min, hover_vehicle_exhaust_speed_scale_max));
        func_L39_005CF720(moby, &v3, &particle_velocity, &hover_vehicle_exhaust_particle_types[color_row][1], 1);
        vec_scale(&particle_velocity, &particle_velocity, rand_range_mp(hover_vehicle_exhaust_speed_scale_min, hover_vehicle_exhaust_speed_scale_max));
        func_L39_005CF720(moby, &v4, &particle_velocity, &hover_vehicle_exhaust_particle_types[color_row][2], 1);
    }
}
/* localdecomp:end func_L39_00544DF8 */

/* localdecomp:start func_L39_00545028 */
typedef int u128_00545028 __attribute__((mode(TI)));
typedef struct { u8 pad[0x100]; f32 f100; } HoverJointPad;
typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x320 - 0x118];
    s16 f320;
    u8 pad322[0x2534 - 0x322];
    HoverJointPad *f2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 f2544;
} HoverJointDriver;
typedef struct { u8 pad0[0x2D8]; HoverJointDriver *f2D8; } HoverJointVehicle;
typedef struct {
    u8 pad0[0xA0];
    u8 mA0[0x40];
    u8 mE0[0x40];
    u8 m120[0x40];
    u8 m160[0x40];
    u128_00545028 m1A0[4];
    u128_00545028 m1E0[4];
    u8 pad220[0x2B4 - 0x220];
    f32 f2B4;
    u8 pad2B8[0x2C0 - 0x2B8];
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    u8 pad2CC[0x350 - 0x2CC];
    f32 f350;
    u8 pad354[0x384 - 0x354];
    HoverJointVehicle *f384;
    f32 f388;
    f32 f38C;
    f32 f390;
    f32 f394;
    f32 f398;
    f32 f39C;
    f32 f3A0;
    f32 f3A4;
    f32 f3A8;
    u8 pad3AC[0x3BC - 0x3AC];
    s32 f3BC;
} HoverJointVars;

typedef struct { u8 pad[0xA4]; u8 fA4[4]; } PlayerCameraRowView;
extern PlayerCameraRowView mp_player_settings;
extern s32 net_camera_invert_x[][8];
extern f32 approach_float(f32 *, f32, f32);
extern void hover_vehicle_exhaust_spawn(u8 *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_spring(f32 *pos, f32 target, f32 *vel, f32 a, f32 b, f32 c, s32 mode);
extern void matrix_from_angles_xyz(void *, void *);

/* Animates a vehicle's movable joints from the driver's pad: eases two pairs of joint angles
   toward targets set by the sticks, springs the body joint, and spawns the exhaust while there
   is a driver record. */
void hover_vehicle_joints_update(u8 *moby) {
    HoverJointVars *pvars = *(HoverJointVars **)(moby + 0x68);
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

    if (pvars->f384 != 0) {
        driver = pvars->f384->f2D8;
        if (driver != 0) {
            pad = driver->f2534;
        }
        if (pvars->f384->f2D8 == 0) {
            approach_float(&pvars->f390, 0.05235988f, 0.0034906587f);
        } else {
            f = driver->f110;
            m = fabs_asm(f);
            if (pvars->f384 != 0 && driver != 0 && driver->f320 > 0) {
                f = 0.0f;
            }
            if (f > 0.0f) {
                right_target = m * -0.6f;
            } else if (f < 0.0f) {
                left_target = m * -0.6f;
            }
            roll_target = f * 0.3f;

            f = pvars->f384->f2D8->f114;
            if (pvars->f384 != 0 && pvars->f384->f2D8 != 0 && pvars->f384->f2D8->f320 > 0) {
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

            r = pvars->f384->f2D8;
            b = mp_player_settings.fA4[r->f2544];
            sgn = 1.0f;
            if (net_camera_invert_x[b][r->f2544] != 0) {
                sgn = -1.0f;
            }
            if (b == 0) {
                sgn = 1.0f;
            }
            f = pad->f100 * sgn;
            if (pvars->f384 != 0 && pvars->f384->f2D8 != 0 && pvars->f384->f2D8->f320 > 0) {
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
            if (pvars->f3BC == 0) {
                t = right_target;
                right_target = left_target;
                left_target = t;
            }
        }
        hover_vehicle_exhaust_spawn(moby);
    }
    k = 0.03490659f;
    pvars->f388 = angle_sub(pvars->f388, pvars->f390);
    pvars->f38C = angle_add(pvars->f38C, pvars->f390);
    quat_from_axis_rotation(pvars->mA0, 2, pvars->f388);
    quat_from_axis_rotation(pvars->mE0, 2, pvars->f38C);
    approach_float(&pvars->f394, right_target, k);
    approach_float(&pvars->f39C, left_target, k);
    quat_from_axis_rotation(pvars->m120, 1, pvars->f394);
    quat_from_axis_rotation(pvars->m160, 1, pvars->f39C);
    v = angle_add(pvars->f350, pvars->f2B4);
    angle_spring(&pvars->f2C4, -v, &pvars->f3A4, 0.028800001f, 0.21600002f, k, 0);
    angle_spring(&pvars->f2C8, pvars->f3BC != 0 ? -roll_target : roll_target, &pvars->f3A8, 0.011520001f, 0.28800002f, k, 0);
    matrix_from_angles_xyz(pvars->m1A0, &pvars->f2C0);
    pvars->m1E0[0] = pvars->m1A0[0];
}
/* localdecomp:end func_L39_00545028 */
