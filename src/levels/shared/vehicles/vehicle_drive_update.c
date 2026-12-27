#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_drive_update.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/pad.h"


/* declared by functions of L18_003514B8.c, which this file was cut from */
extern void vehicle_move_and_collide(void *);

/* localdecomp:start func_L18_00352350 */

extern struct Hero hero;
extern u8 *hero_pad;
extern u8 camera_setting[];
extern VehicleCameraMoveView camera_invert_v_options[];
extern VehicleCameraMoveView camera_invert_h_options[];
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void matrix_from_angles(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);

static __inline__ f32 scale_00352350(f32 v, f32 pos, f32 neg) {
    if (v > 0.0f) {
        return v * pos;
    }
    return v * neg;
}

/* Drives the vehicle from the pad: stick and buttons change its velocity, roll, pitch and yaw,
   it is moved and collided, and it banks according to how it turns. Returns the collision
   result. */
s32 vehicle_drive_update(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct VehicleDriveVars *pvars;
    struct Pad *pad;
    u8 *vel;
    struct Hero *hero_data;
    f32 max_pitch_up;
    f32 max_pitch_down;
    f32 z;
    f32 stick_x;
    f32 strafe_accel;
    f32 pitch_sign;
    f32 s;
    f32 a;
    f32 throttle;
    f32 c;
    f32 d;
    f32 r;
    s32 buttons;
    s32 pad_index;
    s32 hit;
    vu0_v4 inverse_basis[4];
    vu0_v4 old_local_vel;
    vu0_v4 new_local_vel;
    vu0_v4 accel;
    vu0_v4 rotation_matrix[4];
    vu0_v4 angles;
    vu0_v4 new_velocity;
    vu0_q qa;
    vu0_q qb;

    pvars = moby->pvar;
    pad = hero_pad;
    max_pitch_up = 30.0f;
    max_pitch_down = 25.0f;
    if (pvars->unk_3BC != 0) {
        matrix_transpose_rotation(inverse_basis, moby->matrix);
        vec4_transform(&old_local_vel, &pvars->vel, inverse_basis);
    } else {
        old_local_vel = pvars->vel;
    }
    vel = &pvars->vel;
    pvars->angle *= 0.9f;
    z = pvars->vel.z * 0.95f;
    vec_scale(vel, vel, 0.98f);
    pvars->vel.z = z;

    hero_data = &hero;
    pad_index = camera_setting[0];
    stick_x = hero_data->stick_x;
    if (pvars->unk_3BC != 0) {
        stick_x = -stick_x;
    }
    pitch_sign = -1.0f;
    if (*(u32 *)&camera_invert_v_options[pad_index].v != 0) {
        pitch_sign = 1.0f;
    }
    s = 1.0f;
    if (*(u32 *)&camera_invert_h_options[pad_index].v != 0) {
        s = -1.0f;
    }
    hero_data->ground_frames = 0;
    if (pad_index == 0) {
        s = 1.0f;
    }
    a = -pad->analog[0] * s;
    c = hero_data->stick_y;
    buttons = pad->held;
    throttle = 0.0f;
    if (buttons & 4) {
        throttle = 1.0f;
    }
    if (buttons & 1) {
        throttle -= 1.0f;
    }
    if (buttons & 0x40) {
        throttle += 1.0f;
    }
    if (buttons & 0x80) {
        throttle -= 1.0f;
    }
    if (throttle > 1.0f) {
        throttle = 1.0f;
    }
    if (throttle < -1.0f) {
        throttle = -1.0f;
    }
    d = (throttle + 1.0f) * 0.5f * 0.087266475f + 0.05235988f - pvars->unk_390;
    if (d > 0.0034906587f) {
        d = 0.0034906587f;
    } else if (d < -0.0034906587f) {
        d = -0.0034906587f;
    }
    pvars->unk_390 += d;
    strafe_accel = stick_x * 0.024f;
    a *= 0.0034906587f;
    c *= 0.014f;
    throttle = scale_00352350(throttle, 0.024f, 0.024f);
    r = angle_add(pvars->angle, a);
    pvars->angle = r;
    if (r > 0.2792527f) {
        pvars->angle = 0.2792527f;
    } else if (r < -0.2792527f) {
        pvars->angle = -0.2792527f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.z = angle_add(moby->rotation.z, pvars->angle);
    } else {
        quaternion_from_axis_angle(&accel, pvars->axis, pvars->angle);
        max_pitch_up = 35.0f;
        max_pitch_down = -7.0f;
        quat_rotate_vec(pvars->unk_2D0, pvars->unk_2D0, &accel);
        quat_rotate_vec(pvars->unk_2E0, pvars->unk_2E0, &accel);
    }
    qzero(&angles);
    accel.x = c;
    accel.z = throttle;
    accel.y = strafe_accel;
    angles.z = moby->rotation.z;
    matrix_from_angles(rotation_matrix, &angles);
    throttle = 0.48000002f;
    vec4_transform(&accel, &accel, rotation_matrix);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&pvars->vel));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(accel));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    *(vu0_q *)&new_velocity = *(vu0_q *)&pvars->vel = qa;
    c = vec_length_xy(vel);
    if (c > throttle) {
        throttle /= c;
        pvars->vel.x *= throttle;
        pvars->vel.y *= throttle;
    }
    if (pvars->vel.z > 0.28000003f) {
        pvars->vel.z = 0.28000003f;
    } else if (pvars->vel.z < -0.28000003f) {
        pvars->vel.z = -0.28000003f;
    }
    hit = ((s32 (*)(void *))vehicle_move_and_collide)(moby);
    if (pvars->unk_3BC != 0) {
        a = (pvars->unk_394 - pvars->unk_39C) * -0.8f;
    } else {
        a = (pvars->unk_39C - pvars->unk_394) * -0.8f;
    }
    angle_spring(&pvars->unk_2B0, a, pvars->direction, 0.01008f, 0.28800002f, 0.024434611f, 0);
    if (pvars->unk_2B0 > 0.3f) {
        pvars->unk_2B0 = 0.3f;
    }
    if (pvars->unk_2B0 < -0.3f) {
        pvars->unk_2B0 = -0.3f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.x = pvars->unk_2B0;
    } else {
        quaternion_from_axis_angle(rotation_matrix, moby->matrix, pvars->unk_2B0);
        quat_rotate_vec(&moby->matrix[1], &moby->matrix[1], rotation_matrix);
        quat_rotate_vec(&moby->matrix[2], &moby->matrix[2], rotation_matrix);
    }
    pvars->rotation_y += pad->analog[1] * -0.012f * pitch_sign;
    if (pvars->rotation_y > max_pitch_up * 0.017453292f) {
        pvars->rotation_y = max_pitch_up * 0.017453292f;
    }
    if (pvars->rotation_y < -max_pitch_down * 0.017453292f) {
        pvars->rotation_y = -max_pitch_down * 0.017453292f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.y = pvars->rotation_y;
    }
    if (pvars->unk_3BC != 0) {
        vec4_transform(&new_local_vel, vel, inverse_basis);
    } else {
        new_local_vel = pvars->vel;
    }
    a = (new_local_vel.x - old_local_vel.x) * 45.0f;
    c = 0.008f;
    if (fabs_asm(a) <= 0.001f) {
        c = 0.00080000004f;
    }
    angle_spring(&pvars->angle2, a, pvars->direction2, c * 1.44f, 0.28800002f, 0.034906588f, 0);
    if (pvars->angle2 > 0.55f) {
        pvars->angle2 = 0.55f;
    }
    if (pvars->angle2 < -0.5f) {
        pvars->angle2 = -0.5f;
    }
    if (pvars->unk_3BC != 0) {
        moby->rotation.y = angle_add(moby->rotation.y, pvars->angle2);
    } else {
        quaternion_from_axis_angle(rotation_matrix, &moby->matrix[1], -pvars->rotation_y);
        quat_rotate_vec(moby->matrix, moby->matrix, rotation_matrix);
        quat_rotate_vec(&moby->matrix[2], &moby->matrix[2], rotation_matrix);
        quaternion_from_axis_angle(rotation_matrix, &moby->matrix[1], pvars->angle2);
        quat_rotate_vec(moby->matrix, moby->matrix, rotation_matrix);
        quat_rotate_vec(&moby->matrix[2], &moby->matrix[2], rotation_matrix);
    }
    return hit;
}
/* localdecomp:end func_L18_00352350 */
