#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"
#include "structs/pad.h"
extern void vehicle_move_and_collide_us(void *);

/* localdecomp:start func_L18_00351750 */

extern struct Hero D_001A4BE0_00351750;
extern u8 *hero_pad_us;
extern u8 camera_setting_us[];
extern VehicleCameraMoveView D_00143A10_00351750[];
extern VehicleCameraMoveView D_00143A70_00351750[];
extern void matrix_transpose_rotation_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void matrix_from_angles_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);

static __inline__ f32 scale_00352350(f32 v, f32 pos, f32 neg) {
    if (v > 0.0f) {
        return v * pos;
    }
    return v * neg;
}

/* Drives the vehicle from the pad: stick and buttons change its velocity, roll, pitch and yaw, it
   is moved and collided, and it banks according to how it turns. Returns the collision result. */
s32 vehicle_drive_update_us(void *moby) {
    struct Moby *o = moby;
    struct VehicleDriveVars *v;
    struct Pad *cam;
    u8 *vel;
    struct Hero *g;
    f32 maxA;
    f32 maxB;
    f32 z;
    f32 side;
    f32 sy;
    f32 sgn;
    f32 s;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 r;
    s32 bits;
    s32 sel;
    s32 ret;
    vu0_v4 m0[4];
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 m70[4];
    vu0_v4 rot;
    vu0_v4 newvel;
    vu0_q qa;
    vu0_q qb;

    v = o->pvar;
    cam = hero_pad_us;
    maxA = 30.0f;
    maxB = 25.0f;
    if (v->unk_3BC != 0) {
        matrix_transpose_rotation_us(m0, o->matrix);
        vec4_transform_us(&v40, &v->vel, m0);
    } else {
        v40 = v->vel;
    }
    vel = &v->vel;
    v->angle *= 0.9f;
    z = v->vel.z * 0.95f;
    vec_scale_us(vel, vel, 0.98f);
    v->vel.z = z;

    g = &D_001A4BE0_00351750;
    sel = camera_setting_us[0];
    side = g->stick_x;
    if (v->unk_3BC != 0) {
        side = -side;
    }
    sgn = -1.0f;
    if (*(u32 *)&D_00143A10_00351750[sel].v != 0) {
        sgn = 1.0f;
    }
    s = 1.0f;
    if (*(u32 *)&D_00143A70_00351750[sel].v != 0) {
        s = -1.0f;
    }
    g->ground_frames = 0;
#ifndef VERSION_ASIA
    if (sel == 0) {
        s = 1.0f;
    }
#endif
    a = -cam->analog[0] * s;
    c = g->stick_y;
    bits = cam->held;
    b = 0.0f;
    if (bits & 4) {
        b = 1.0f;
    }
    if (bits & 1) {
        b -= 1.0f;
    }
    if (bits & 0x40) {
        b += 1.0f;
    }
    if (bits & 0x80) {
        b -= 1.0f;
    }
    if (b > 1.0f) {
        b = 1.0f;
    }
    if (b < -1.0f) {
        b = -1.0f;
    }
    d = (b + 1.0f) * 0.5f * 0.072722062f + (DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME) - v->unk_390;
    if (d > (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED)) {
        d = (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED);
    } else if (d < -(DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED)) {
        d = -(DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED);
    }
    v->unk_390 += d;
    sy = side * NTSC_FRAME_TIME;
    a *= (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED);
    c *= 0.0097222226f;
    b = scale_00352350(b, NTSC_FRAME_TIME, NTSC_FRAME_TIME);
    r = angle_add_us(v->angle, a);
    v->angle = r;
    if (r > (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME)) {
        v->angle = (DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME);
    } else if (r < -(DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME)) {
        v->angle = -(DEG_TO_RAD(800.0f) * NTSC_FRAME_TIME);
    }
    if (v->unk_3BC != 0) {
        o->rotation.z = angle_add_us(o->rotation.z, v->angle);
    } else {
        quaternion_from_axis_angle_us(&v60, v->axis, v->angle);
        maxA = 35.0f;
        maxB = -7.0f;
        quat_rotate_vec_us(v->unk_2D0, v->unk_2D0, &v60);
        quat_rotate_vec_us(v->unk_2E0, v->unk_2E0, &v60);
    }
    qzero(&rot);
    v60.x = c;
    v60.z = b;
    v60.y = sy;
    rot.z = o->rotation.z;
    matrix_from_angles_us(m70, &rot);
    b = 0.40000004f;
    vec4_transform_us(&v60, &v60, m70);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&v->vel));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v60));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    *(vu0_q *)&newvel = *(vu0_q *)&v->vel = qa;
    c = vec_length_xy_us(vel);
    if (c > b) {
        b /= c;
        v->vel.x *= b;
        v->vel.y *= b;
    }
    if (v->vel.z > 0.23333335f) {
        v->vel.z = 0.23333335f;
    } else if (v->vel.z < -0.23333335f) {
        v->vel.z = -0.23333335f;
    }
    ret = ((s32 (*)(void *))vehicle_move_and_collide_us)(o);
    if (v->unk_3BC != 0) {
        a = (v->unk_394 - v->unk_39C) * -0.8f;
    } else {
        a = (v->unk_39C - v->unk_394) * -0.8f;
    }
    angle_spring(&v->unk_2B0, a, v->direction, 0.007f, 0.2f, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME, 0);
    if (v->unk_2B0 > 0.3f) {
        v->unk_2B0 = 0.3f;
    }
    if (v->unk_2B0 < -0.3f) {
        v->unk_2B0 = -0.3f;
    }
    if (v->unk_3BC != 0) {
        o->rotation.x = v->unk_2B0;
    } else {
        quaternion_from_axis_angle_us(m70, o->matrix, v->unk_2B0);
        quat_rotate_vec_us(&o->matrix[1], &o->matrix[1], m70);
        quat_rotate_vec_us(&o->matrix[2], &o->matrix[2], m70);
    }
    v->rotation_y += cam->analog[1] * -0.012f * sgn;
    if (v->rotation_y > maxA * DEG_TO_RAD(1.0f)) {
        v->rotation_y = maxA * DEG_TO_RAD(1.0f);
    }
    if (v->rotation_y < -maxB * DEG_TO_RAD(1.0f)) {
        v->rotation_y = -maxB * DEG_TO_RAD(1.0f);
    }
    if (v->unk_3BC != 0) {
        o->rotation.y = v->rotation_y;
    }
    if (v->unk_3BC != 0) {
        vec4_transform_us(&v50, vel, m0);
    } else {
        v50 = v->vel;
    }
    a = (v50.x - v40.x) * 45.0f;
    c = 0.008f;
    if (fabs_asm(a) <= 0.001f) {
        c = 0.00080000004f;
    }
    angle_spring(&v->angle2, a, v->direction2, c, 0.2f, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, 0);
    if (v->angle2 > 0.55f) {
        v->angle2 = 0.55f;
    }
    if (v->angle2 < -0.5f) {
        v->angle2 = -0.5f;
    }
    if (v->unk_3BC != 0) {
        o->rotation.y = angle_add_us(o->rotation.y, v->angle2);
    } else {
        quaternion_from_axis_angle_us(m70, &o->matrix[1], -v->rotation_y);
        quat_rotate_vec_us(o->matrix, o->matrix, m70);
        quat_rotate_vec_us(&o->matrix[2], &o->matrix[2], m70);
        quaternion_from_axis_angle_us(m70, &o->matrix[1], v->angle2);
        quat_rotate_vec_us(o->matrix, o->matrix, m70);
        quat_rotate_vec_us(&o->matrix[2], &o->matrix[2], m70);
    }
    return ret;
}
/* localdecomp:end func_L18_00351750 */
