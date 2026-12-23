#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_drive_update.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} VehiclePvars;

/* declared by functions of L18_003514B8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern void vehicle_move_and_collide(void *);

/* localdecomp:start func_L18_00352350 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00352350;
typedef struct {
    u32 flag;
    u8 pad[0x1C];
} ControlInvertOption;
typedef struct {
    u8 p0[0x360];
    s32 x360;
    u8 p364[0x2260 - 0x364];
    f32 x2260;
    f32 x2264;
} VehicleDriveHeroData;

extern VehicleDriveHeroData hero;
extern u8 *hero_pad;
extern u8 camera_setting[];
extern ControlInvertOption camera_invert_v_options[];
extern ControlInvertOption camera_invert_h_options[];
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
    u8 *moby = moby_ptr;
    u8 *pvars;
    u8 *pad;
    u8 *vel;
    VehicleDriveHeroData *hero_data;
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
    V_00352350 inverse_basis[4];
    V_00352350 old_local_vel;
    V_00352350 new_local_vel;
    V_00352350 accel;
    V_00352350 rotation_matrix[4];
    V_00352350 angles;
    V_00352350 new_velocity;
    vu0_q qa;
    vu0_q qb;

    pvars = *(u8 **)(moby + 0x68);
    pad = hero_pad;
    max_pitch_up = 30.0f;
    max_pitch_down = 25.0f;
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        matrix_transpose_rotation(inverse_basis, moby + 0xC0);
        vec4_transform(&old_local_vel, pvars + 0x290, inverse_basis);
    } else {
        *(u128_t *)&old_local_vel = *(u128_t *)(pvars + 0x290);
    }
    vel = pvars + 0x290;
    *(f32 *)(pvars + 0x2A8) *= 0.9f;
    z = *(f32 *)(pvars + 0x298) * 0.95f;
    vec_scale(vel, vel, 0.98f);
    *(f32 *)(pvars + 0x298) = z;

    hero_data = &hero;
    pad_index = camera_setting[0];
    stick_x = hero_data->x2260;
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        stick_x = -stick_x;
    }
    pitch_sign = -1.0f;
    if (camera_invert_v_options[pad_index].flag != 0) {
        pitch_sign = 1.0f;
    }
    s = 1.0f;
    if (camera_invert_h_options[pad_index].flag != 0) {
        s = -1.0f;
    }
    hero_data->x360 = 0;
    if (pad_index == 0) {
        s = 1.0f;
    }
    a = -*(f32 *)(pad + 0x100) * s;
    c = hero_data->x2264;
    buttons = *(s32 *)(pad + 0x1A0);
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
    d = (throttle + 1.0f) * 0.5f * 0.087266475f + 0.05235988f - *(f32 *)(pvars + 0x390);
    if (d > 0.0034906587f) {
        d = 0.0034906587f;
    } else if (d < -0.0034906587f) {
        d = -0.0034906587f;
    }
    *(f32 *)(pvars + 0x390) += d;
    strafe_accel = stick_x * 0.024f;
    a *= 0.0034906587f;
    c *= 0.014f;
    throttle = scale_00352350(throttle, 0.024f, 0.024f);
    r = angle_add(*(f32 *)(pvars + 0x2A8), a);
    *(f32 *)(pvars + 0x2A8) = r;
    if (r > 0.2792527f) {
        *(f32 *)(pvars + 0x2A8) = 0.2792527f;
    } else if (r < -0.2792527f) {
        *(f32 *)(pvars + 0x2A8) = -0.2792527f;
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x2A8));
    } else {
        quaternion_from_axis_angle(&accel, pvars + 0x2F0, *(f32 *)(pvars + 0x2A8));
        max_pitch_up = 35.0f;
        max_pitch_down = -7.0f;
        quat_rotate_vec(pvars + 0x2D0, pvars + 0x2D0, &accel);
        quat_rotate_vec(pvars + 0x2E0, pvars + 0x2E0, &accel);
    }
    qzero(&angles);
    accel.x = c;
    accel.z = throttle;
    accel.y = strafe_accel;
    angles.z = *(f32 *)(moby + 0xF8);
    matrix_from_angles(rotation_matrix, &angles);
    throttle = 0.48000002f;
    vec4_transform(&accel, &accel, rotation_matrix);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(V_00352350 *)(pvars + 0x290)));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(accel));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    *(vu0_q *)&new_velocity = *(vu0_q *)(pvars + 0x290) = qa;
    c = vec_length_xy(vel);
    if (c > throttle) {
        throttle /= c;
        *(f32 *)(pvars + 0x290) *= throttle;
        *(f32 *)(pvars + 0x294) *= throttle;
    }
    if (*(f32 *)(pvars + 0x298) > 0.28000003f) {
        *(f32 *)(pvars + 0x298) = 0.28000003f;
    } else if (*(f32 *)(pvars + 0x298) < -0.28000003f) {
        *(f32 *)(pvars + 0x298) = -0.28000003f;
    }
    hit = ((s32 (*)(void *))vehicle_move_and_collide)(moby);
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        a = (*(f32 *)(pvars + 0x394) - *(f32 *)(pvars + 0x39C)) * -0.8f;
    } else {
        a = (*(f32 *)(pvars + 0x39C) - *(f32 *)(pvars + 0x394)) * -0.8f;
    }
    angle_spring(pvars + 0x2B0, a, pvars + 0x2A0, 0.01008f, 0.28800002f, 0.024434611f, 0);
    if (*(f32 *)(pvars + 0x2B0) > 0.3f) {
        *(f32 *)(pvars + 0x2B0) = 0.3f;
    }
    if (*(f32 *)(pvars + 0x2B0) < -0.3f) {
        *(f32 *)(pvars + 0x2B0) = -0.3f;
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0xF0) = *(f32 *)(pvars + 0x2B0);
    } else {
        quaternion_from_axis_angle(rotation_matrix, moby + 0xC0, *(f32 *)(pvars + 0x2B0));
        quat_rotate_vec(moby + 0xD0, moby + 0xD0, rotation_matrix);
        quat_rotate_vec(moby + 0xE0, moby + 0xE0, rotation_matrix);
    }
    *(f32 *)(pvars + 0x350) += *(f32 *)(pad + 0x104) * -0.012f * pitch_sign;
    if (*(f32 *)(pvars + 0x350) > max_pitch_up * 0.017453292f) {
        *(f32 *)(pvars + 0x350) = max_pitch_up * 0.017453292f;
    }
    if (*(f32 *)(pvars + 0x350) < -max_pitch_down * 0.017453292f) {
        *(f32 *)(pvars + 0x350) = -max_pitch_down * 0.017453292f;
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0xF4) = *(f32 *)(pvars + 0x350);
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        vec4_transform(&new_local_vel, vel, inverse_basis);
    } else {
        *(u128_t *)&new_local_vel = *(u128_t *)(pvars + 0x290);
    }
    a = (new_local_vel.x - old_local_vel.x) * 45.0f;
    c = 0.008f;
    if (fabs_asm(a) <= 0.001f) {
        c = 0.00080000004f;
    }
    angle_spring(pvars + 0x2B4, a, pvars + 0x2A4, c * 1.44f, 0.28800002f, 0.034906588f, 0);
    if (*(f32 *)(pvars + 0x2B4) > 0.55f) {
        *(f32 *)(pvars + 0x2B4) = 0.55f;
    }
    if (*(f32 *)(pvars + 0x2B4) < -0.5f) {
        *(f32 *)(pvars + 0x2B4) = -0.5f;
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x2B4));
    } else {
        quaternion_from_axis_angle(rotation_matrix, moby + 0xD0, -*(f32 *)(pvars + 0x350));
        quat_rotate_vec(moby + 0xC0, moby + 0xC0, rotation_matrix);
        quat_rotate_vec(moby + 0xE0, moby + 0xE0, rotation_matrix);
        quaternion_from_axis_angle(rotation_matrix, moby + 0xD0, *(f32 *)(pvars + 0x2B4));
        quat_rotate_vec(moby + 0xC0, moby + 0xC0, rotation_matrix);
        quat_rotate_vec(moby + 0xE0, moby + 0xE0, rotation_matrix);
    }
    return hit;
}
/* localdecomp:end func_L18_00352350 */
