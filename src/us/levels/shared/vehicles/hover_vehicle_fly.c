#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `hover_vehicle_fly` in src/levels/shared/vehicles/hover_vehicle_drift.c:
 * per-frame angles and rates x 5/6 or (5/6)^2 (0.008 -> 0.00555556).
 */
#include "vu0.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"
typedef struct HoverDriftVars HoverDriftVars;
typedef struct HoverDriftVehicle HoverDriftVehicle;
extern s32 hover_vehicle_collide_move_us(void *);

/* localdecomp:start func_L39_00543E38 */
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
    struct Hero *unk_2534;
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
    f32 unk_310;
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
typedef struct {
    u8 pad[0xA4];
    u8 unk_A4[4];
} G_005446C0;

extern struct Pad *D_001D5A54_sda;
__asm__(".extern D_001D5A54_sda, 4");
extern s32 local_hero_vehicle_view_mode_us;
extern G_005446C0 D_001A5810_005446C0;
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];

/* Flight model of a piloted vehicle: reads the driver's pad (turning, thrust, climb and look),
   applies drag and speed limits, moves it with collision, and tilts the body to match. Returns 1
   if it hit something. */
s32 hover_vehicle_fly_us(struct Moby *a) {
    extern void matrix_transpose_rotation_us(void *, void *);
    extern void vec4_transform_us(void *, void *, void *);
    extern void fe_func_0038D328(void *, void *);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern f32 vec_length_xy_us(void *);
    extern f32 angle_add_us(f32, f32);
    extern s32 hover_vehicle_collide_move_us(void *);
    extern f32 angle_spring(f32 *pos, f32 target, f32 *vel, f32 a, f32 b, f32 c, s32 mode);
    HoverFlyVars *o = a->pvar;
    struct Hero *pad = D_001D5A54_sda;
    HoverFlyVehicle *g;
    HoverFlyVehicle *g2;
    HoverFlyDriver *pl;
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
    s32 res;
    s32 idx;
    s32 b;
    s32 btn;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;
    f32 f5;
    f32 t1;
    f32 t0;
    f32 sgn;
    f32 cur;
    f32 x;
    f32 x2;
    f32 p0;
    f32 p1;
    f32 pitch;
    f32 d;
    f32 hi = 20.0f;
    f32 lo = 15.0f;

    g = o->unk_384;
    if (g != 0) {
        pl = g->driver;
        if (pl != 0) {
            if (pl->is_local != 0) {
                local_hero_vehicle_view_mode_us = 2;
                g->unk_2F8 |= 0x800;
            }
            pad = o->unk_384->driver->unk_2534;
        }
    }
    vec = &o->unk_290;
    if (o->unk_3BC != 0) {
        matrix_transpose_rotation_us(m0, a->matrix);
        vec4_transform_us(&lv40, vec, m0);
    }

    t1 = o->angle * 0.9f;
    f20 = o->unk_290.z;
    f20 *= 0.95f;
    o->angle = t1;
    fe_func_0038CE20(vec, vec, 0.98f);
    o->unk_290.z = f20;

    p2 = o->unk_384->driver;
    idx = p2->player_index;
    t0 = p2->unk_110;
    b = D_001A5810_005446C0.unk_A4[idx];
    if (o->unk_3BC != 0) {
        t0 = -t0;
    }
    f22 = t0;
    f23 = -1.0f;
    if (net_camera_invert_y_us[b][idx] != 0) {
        f23 = 1.0f;
    }
    sgn = 1.0f;
    if (net_camera_invert_x_us[b][idx] != 0) {
        sgn = -1.0f;
    }
    p2->ground_frames = 0;
#ifndef VERSION_ASIA
    if (b == 0) {
        sgn = 1.0f;
    }
#endif
    btn = *(s32 *)&pad->move_angle;
    p3 = o->unk_384->driver;
    f5 = -pad->carry_accum.x * sgn;
    f21 = p3->thrust;
    f20 = 0.0f;
    if (btn & 4) {
        f20 = 1.0f;
    }
    if (btn & 1) {
        f20 -= 1.0f;
    }
    if (btn & 0x40) {
        f20 += 1.0f;
    }
    if (btn & 0x80) {
        f20 -= 1.0f;
    }
    if (1.0f < f20) {
        f20 = 1.0f;
    }
    if (f20 < -1.0f) {
        f20 = -1.0f;
    }
    if (o->unk_384 != 0 && p3 != 0 && p3->timer > 0) {
        f5 = 0.0f;
        f20 = 0.0f;
        f21 = 0.0f;
        f22 = 0.0f;
    }

    d = (f20 + 1.0f) * 0.5f * 0.07272206f + (DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME) - o->unk_390;
    if ((DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED) < d) {
        d = (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED);
    } else if (d < -(DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED)) {
        d = -(DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED);
    }
    o->unk_390 = o->unk_390 + d;
    f22 *= 0.0055555557f;
    f5 *= (DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME_SQUARED);
    f21 *= 0.009722223f;
    /* BUG: both branches do the same. */
    if (0.0f < f20) {
        f20 *= 0.009722223f;
    } else {
        f20 *= 0.009722223f;
    }
    x = angle_add_us(o->angle, f5);
    o->angle = x;
    if ((DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME) < x) {
        o->angle = DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME;
    } else if (x < -(DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME)) {
        o->angle = -(DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME);
    }
    if (o->unk_3BC != 0) {
        a->rotation.z = angle_add_us(a->rotation.z, o->angle);
    }
    lv60.x = f21;
    lv60.y = f22;
    lv60.z = f20;
    qzero(&q80);
    q80.z = a->rotation.z;
    fe_func_0038D328(m70, &q80);
    f22 = 0.40000004f;
    vec4_transform_us(&lv60, &lv60, m70);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(o->unk_290));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(lv60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(o->unk_290) : "j"(qr));
        *(vu0_q *)&tmp = qr;
    }
    f21 = vec_length_xy_us(vec);
    if (f22 < f21) {
        f20 = f22 / f21;
        o->unk_290.x *= f20;
        o->unk_290.y *= f20;
        f21 = f22;
    }
    o->unk_384->unk_310 = f21;
    x2 = o->unk_290.z;
    if (0.23333335f < x2) {
        o->unk_290.z = 0.23333335f;
    } else if (x2 < -0.23333335f) {
        o->unk_290.z = -0.23333335f;
    }
    o->unk_384->unk_270 = *(vu0_q *)&o->unk_290;
    res = hover_vehicle_collide_move_us(a);

    if (o->unk_3BC != 0) {
        f5 = (o->unk_394 - o->unk_39C) * -0.8f;
    } else {
        f5 = (o->unk_39C - o->unk_394) * -0.8f;
    }
    angle_spring(&o->rotation_x, f5, &o->direction_x, 0.007f, 0.2f, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME, 0);
    if (0.3f < o->rotation_x) {
        o->rotation_x = 0.3f;
    }
    if (o->rotation_x < -0.3f) {
        o->rotation_x = -0.3f;
    }
    if (o->unk_3BC != 0) {
        a->rotation.x = o->rotation_x;
    }

    pitch = pad->carry_accum.y;
    g2 = o->unk_384;
    if (g2 != 0 && g2->driver != 0 && g2->driver->timer > 0) {
        pitch = 0.0f;
    }
    o->rotation_y = o->rotation_y + pitch * -0.012f * f23;
    if (hi * DEG_TO_RAD(1.0f) < o->rotation_y) {
        o->rotation_y = hi * DEG_TO_RAD(1.0f);
    }
    if (o->rotation_y < -lo * DEG_TO_RAD(1.0f)) {
        o->rotation_y = -lo * DEG_TO_RAD(1.0f);
    }
    if (o->unk_3BC != 0) {
        a->rotation.y = o->rotation_y;
        if (o->unk_3BC != 0) {
            vec4_transform_us(&lv50, vec, m0);
        }
    }
    f5 = (lv50.x - lv40.x) * 45.0f;
    f21 = 0.008f;
    if (fabs_asm(f5) <= 0.001f) {
        f21 = 0.000800000038f;
    }
    angle_spring(&o->unk_2B4, f5, &o->direction2_x, f21, 0.2f, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, 0);
    if (0.55f < o->unk_2B4) {
        o->unk_2B4 = 0.55f;
    }
    if (o->unk_2B4 < -0.5f) {
        o->unk_2B4 = -0.5f;
    }
    if (o->unk_3BC != 0) {
        a->rotation.y = angle_add_us(a->rotation.y, o->unk_2B4);
    }
    return res;
}
/* localdecomp:end func_L39_00543E38 */
