#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/camera/fps_cam_reset.h"

/* localdecomp:start func_L01_00412FE0 */
#include "vu0.h"

extern void mat3_from_euler_vu0(void *, void *);
extern void fps_cam_place(void *, void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);

/* Resets the first-person camera to the eye position and angles given: clears its speeds and
   target, places the camera and clamps the pitch to its limits. */
void fps_cam_reset(void *camera, void *eye, f32 yaw, f32 pitch) {
    u8 *cam_state = camera;
    vu0_v4 angles;
    vu0_v4 eye_copy;
    vu0_v4 pivot;
    f32 new_pitch;

    *(vu0_q *)&angles = 0;
    *(s32 *)(cam_state + 0x44) = 0;
    qzero(cam_state + 0xA0);
    *(s32 *)(cam_state + 0x64) = 0;
    *(s32 *)(cam_state + 0x80) = 0;
    *(s32 *)(cam_state + 0x8C) = 0;
    *(s32 *)(cam_state + 0xB0) = 0;
    *(f32 *)(cam_state + 0x40) = yaw;
    *(f32 *)(cam_state + 0x60) = pitch;
    angles.y = pitch;
    angles.z = yaw;
    mat3_from_euler_vu0(cam_state, &angles);
    *(vu0_v4 *)(cam_state + 0x30) = *(vu0_v4 *)eye;
    *(vu0_v4 *)(cam_state + 0x140) = *(vu0_v4 *)eye;
    eye_copy = *(vu0_v4 *)eye;
    pivot = eye_copy;
    fps_cam_place(cam_state, &eye_copy, &pivot);
    new_pitch = *(f32 *)(cam_state + 0x60);
    if (*(f32 *)(cam_state + 0xB4) < new_pitch) {
        *(f32 *)(cam_state + 0x60) = *(f32 *)(cam_state + 0xB4);
    } else if (new_pitch < *(f32 *)(cam_state + 0xB8)) {
        *(f32 *)(cam_state + 0x60) = *(f32 *)(cam_state + 0xB8);
    }
    dir_from_angles(cam_state + 0xF0, 1.0f, *(f32 *)(cam_state + 0x40), -*(f32 *)(cam_state + 0x60));
}
/* localdecomp:end func_L01_00412FE0 */

/* localdecomp:start func_L01_004130C0 */
/* Clears flag 2 at +0xE0, so the camera's look direction is again taken through its frame matrix
   (+0xE8), if it has one. */
void fps_cam_frame_matrix_on(u8 *cam_state) {
    *(u16 *)(cam_state + 0xE0) &= ~2;
}
/* localdecomp:end func_L01_004130C0 */

/* localdecomp:start func_L01_004130D0 */
extern f32 vec_length_xy(void *v);
extern f32 fast_atan2(f32 a, f32 b);

/* Sets flag 2 at +0xE0 (the camera stops using its frame matrix) and, if it was clear, takes the
   yaw and pitch from the current look direction at +0xF0 so the view does not jump. */
void fps_cam_frame_matrix_off(u8 *cam_state)
{
    if (!(*(u16 *)(cam_state + 224) & 2)) {
        *(u16 *)(cam_state + 224) |= 2;
        *(f32 *)(cam_state + 96) = -fast_atan2(vec_length_xy(cam_state + 240), *(f32 *)(cam_state + 248));
        *(f32 *)(cam_state + 64) = fast_atan2(*(f32 *)(cam_state + 240), *(f32 *)(cam_state + 244));
    }
}
/* localdecomp:end func_L01_004130D0 */

/* localdecomp:start func_L01_00413138 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00413138;

typedef struct {
    s8 pad0[0x424];
    f32 f424;
    s8 pad428[0x460 - 0x428];
} FpsCamViewRecord;

__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6528, 4");
__asm__(".extern D_L01_001D652C, 4");
extern f32 fps_cam_probe_radius;
extern f32 fps_cam_pitch_assist_full_distance;
extern f32 fps_cam_pitch_assist_zero_distance;
extern FpsCamViewRecord camera_transform[];
extern s32 camera_speed_options[][8];
extern s32 camera_invert_v_options[][8];
extern s32 camera_invert_h_options[][8];

extern f32 approach_float(f32 *, f32, f32);
extern f32 vec_length(void *);
extern f32 lerp(f32, f32, f32);
extern void fps_cam_find_target(u8 *);
extern s32 timer_tick_short(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern s32 fps_cam_target_side(u8 *, f32);
extern f32 angle_sub(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void fps_cam_place(void *, void *, void *);

/* Per-frame update of the first-person camera. Turns the squared right-stick input (with the
   invert options and target assist) into yaw and pitch speeds, updates the angles and look
   direction, then places the camera. time_scale is eased into a global first. */
void fps_cam_update(u8 *cam_state, u8 *pad, V4_00413138 *eye, V4_00413138 *velocity, V4_00413138 *up, s32 setting, f32 time_scale) {
    f32 turn_scale;
    f32 stick_x, stick_y;
    f32 raw_stick_x;
    f32 yaw_goal, pitch_goal;
    f32 yaw_accel, pitch_accel;
    s32 profile;
    s32 turn_latch;
    u8 *target;
    f32 next_yaw_speed;
    V4_00413138 a;
    V4_00413138 b;

    approach_float((f32 *)(cam_state + 0x134), time_scale * fps_cam_probe_radius, 0.0400000028f);
    if (setting == -1) {
        profile = (vec_length(cam_state + 0xC0) != 0.0f) ? 1 : 2;
    } else {
        profile = setting;
    }
    turn_scale = (&camera_transform[*(s32 *)(cam_state + 0x12C)])->f424 / 1.11002934f;
    turn_scale *= lerp(0.25f, 1.25f, (f32)camera_speed_options[profile][*(s32 *)(cam_state + 0x138)] * 0.015625f);
    fps_cam_find_target(cam_state);
    timer_tick_short(cam_state + 0x86);
    if (*(void **)(cam_state + 0xE8) != 0 && !(*(u16 *)(cam_state + 0xE0) & 2)) {
        vec_rotate_by_matrix(cam_state + 0xF0, cam_state + 0xF0, *(void **)(cam_state + 0xEC));
        *(f32 *)(cam_state + 0x40) = fast_atan2(*(f32 *)(cam_state + 0xF0), *(f32 *)(cam_state + 0xF4));
        *(f32 *)(cam_state + 0x60) = -fast_atan2(vec_length_xy(cam_state + 0xF0), *(f32 *)(cam_state + 0xF8));
    }
    stick_x = -*(f32 *)(pad + 0x100);
    stick_y = *(f32 *)(pad + 0x104);
    if (*(u16 *)(cam_state + 0xE0) & 1) {
        if (fabs_asm(stick_y) < fabs_asm(*(f32 *)(pad + 0x10C))) {
            stick_y = *(f32 *)(pad + 0x10C);
        }
        if (fabs_asm(stick_x) < fabs_asm(*(f32 *)(pad + 0x108))) {
            stick_x = -*(f32 *)(pad + 0x108);
        }
        if (stick_y * stick_y + stick_x * stick_x < 0.25f) {
            s32 buttons = *(s32 *)(pad + 0x1B0);
            s32 down = (buttons >> 14) & 1;
            s32 up = (buttons >> 12) & 1;
            s32 left = (buttons >> 15) & 1;
            s32 right = (buttons >> 13) & 1;
            up = down - up;
            right = left - right;
            stick_y = up;
            stick_x = right;
        }
    }
    if (camera_invert_v_options[profile][*(s32 *)(cam_state + 0x138)] != 0) {
        stick_y = -stick_y;
    }
    if (!(*(u16 *)(cam_state + 0xE0) & 8) && camera_invert_h_options[profile][*(s32 *)(cam_state + 0x138)] != 0) {
        stick_x = -stick_x;
    }
    stick_x = stick_x * fabs_asm(stick_x);
    stick_y = stick_y * fabs_asm(stick_y);
    raw_stick_x = stick_x;
    if (*(s16 *)(cam_state + 0x86) != 0 && fabs_asm(stick_x) < fabs_asm(*(f32 *)(cam_state + 0x88))) {
        if (fps_cam_target_side(cam_state, *(f32 *)(cam_state + 0x44)) != 0) {
            stick_x = *(f32 *)(cam_state + 0x88);
        } else {
            *(s16 *)(cam_state + 0x86) = 0;
        }
    }
    switch (*(s32 *)(cam_state + 0x80)) {
    case 1:
        if (fabs_asm(stick_x) <= 0.99000001f) {
            *(s32 *)(cam_state + 0x80) = 0;
        }
        break;
    case 0:
        if (0.99000001f < fabs_asm(stick_x)) {
            if (*(void **)(cam_state + 0x8C) == 0 || *(s16 *)(cam_state + 0x84) >= 8) {
                *(s32 *)(cam_state + 0x80) = 1;
            } else {
                *(s16 *)(cam_state + 0x84) += 1;
            }
        } else {
            *(s16 *)(cam_state + 0x84) = 0;
        }
        break;
    }
    if (0.850000024f <= fabs_asm(raw_stick_x)) {
        if (fps_cam_target_side(cam_state, stick_x)) {
            *(f32 *)(cam_state + 0x88) = stick_x;
            *(s16 *)(cam_state + 0x86) = 6;
        }
    } else if (*(s16 *)(cam_state + 0x86) != 0) {
        if (fps_cam_target_side(cam_state, *(f32 *)(cam_state + 0x44)) == 0) {
            *(s16 *)(cam_state + 0x86) = 0;
        }
    }
    turn_latch = *(s32 *)(cam_state + 0x80);
    switch (turn_latch) {
    case 1: {
        f32 sign = -1.0f;
        if (0.0f < stick_x) {
            sign = 1.0f;
        }
        yaw_goal = *(f32 *)(cam_state + 0x48) * sign;
        target = *(u8 **)(cam_state + 0x8C);
        yaw_accel = *(f32 *)(cam_state + 0x50);
        if (target != 0) {
            yaw_accel *= 0.333000004f;
        }
        break;
    }
    case 0:
    default: {
        f32 absX = fabs_asm(stick_x);
        yaw_goal = *(f32 *)(cam_state + 0x4C) * stick_x;
        target = *(u8 **)(cam_state + 0x8C);
        yaw_accel = *(f32 *)(cam_state + 0x54) * absX;
        if (fabs_asm(raw_stick_x) < absX) {
            yaw_accel += yaw_accel;
        }
        break;
    }
    }
    yaw_accel *= turn_scale;
    pitch_goal = *(f32 *)(cam_state + 0x68) * stick_y;
    pitch_accel = *(f32 *)(cam_state + 0x6C) * fabs_asm(stick_y);
    pitch_goal *= turn_scale;
    yaw_goal *= turn_scale;
    pitch_accel *= turn_scale;
    if (*(f32 *)(cam_state + 0xB0) != 0.0f) {
        f32 limit;
        f32 damp = turn_latch == 0 ? *(f32 *)(cam_state + 0x5C) : *(f32 *)(cam_state + 0x58);
        limit = yaw_goal * (1.0f - damp * *(f32 *)(cam_state + 0xB0));
        limit = fabs_asm(limit);
        if (limit < yaw_goal) {
            yaw_goal = limit;
        } else {
            limit = -limit;
            if (yaw_goal < limit) {
                yaw_goal = limit;
            }
        }
        limit = pitch_goal * (1.0f - *(f32 *)(cam_state + 0x70) * *(f32 *)(cam_state + 0xB0));
        limit = fabs_asm(limit);
        if (limit < pitch_goal) {
            pitch_goal = limit;
        } else {
            limit = -limit;
            if (pitch_goal < limit) {
                pitch_goal = limit;
            }
        }
    }
    if (fabs_asm(raw_stick_x) < 0.850000024f && *(s16 *)(cam_state + 0x86) != 0) {
        f32 angle_to_target;
        if (target == 0) {
            goto apply;
        }
        angle_to_target = angle_sub(fast_atan2(*(f32 *)(target + 0x10) - eye->x, *(f32 *)(target + 0x14) - eye->y), *(f32 *)(cam_state + 0x40));
        next_yaw_speed = *(f32 *)(cam_state + 0x44);
        approach_float(&next_yaw_speed, yaw_goal, yaw_accel);
        if (yaw_goal < next_yaw_speed) {
            next_yaw_speed = yaw_goal;
        } else if (next_yaw_speed < -yaw_goal) {
            next_yaw_speed = -yaw_goal;
        }
        if (fabs_asm(angle_to_target) < fabs_asm(next_yaw_speed)) {
            *(s16 *)(cam_state + 0x86) = 0;
            yaw_goal = angle_to_target;
        }
    }
    if (*(void **)(cam_state + 0x8C) != 0 && *(s32 *)(cam_state + 0x80) != 1 && !(*(u16 *)(cam_state + 0xE0) & 0x20)
        && !(*(f32 *)(pad + 0x100) == 0.0f && *(f32 *)(pad + 0x104) == 0.0f && *(f32 *)(pad + 0x108) == 0.0f && *(f32 *)(pad + 0x10C) == 0.0f)) {
        f32 assist_scale = 1.0f;
        f32 target_distance;
        f32 yaw_assist;
        f32 pitch_factor;
        vec_sub_ab(&a, velocity, cam_state + 0xA0);
        if (*(u16 *)(cam_state + 0xE0) & 0x20) {
            assist_scale = 0.5f;
        }
        if (0.160000011f < vec_length(&a)) {
            vec_set_length(&a, &a, 0.160000011f);
        }
        target_distance = vec_distance(eye, *(u8 **)(cam_state + 0x8C) + 0x10);
        yaw_assist = -(vec3_dot(&a, cam_state + 0x10) / target_distance) * *(f32 *)(cam_state + 0x74) * *(f32 *)(cam_state + 0xB0) * assist_scale;
        if (0.0314159282f < yaw_assist) {
            yaw_assist = 0.0314159282f;
        } else if (yaw_assist < -0.0314159282f) {
            yaw_assist = -0.0314159282f;
        }
        yaw_accel += fabs_asm(yaw_assist);
        pitch_factor = *(f32 *)(cam_state + 0x78);
        yaw_goal += yaw_assist;
        if (target_distance < fps_cam_pitch_assist_full_distance) {
            f32 t = (target_distance - fps_cam_pitch_assist_zero_distance) / (fps_cam_pitch_assist_full_distance - fps_cam_pitch_assist_zero_distance);
            if (t < 0.0f) {
                t = 0.0f;
            }
            pitch_factor *= t;
        }
        {
            f32 pitch_assist = vec3_dot(&a, cam_state + 0x20) / target_distance * pitch_factor * *(f32 *)(cam_state + 0xB0) * assist_scale;
            pitch_accel += fabs_asm(pitch_assist);
            pitch_goal += pitch_assist;
        }
    }
apply:
    if (fabs_asm(pitch_goal) < fabs_asm(*(f32 *)(cam_state + 0x64))) {
        *(f32 *)(cam_state + 0x64) = pitch_goal;
    } else {
        approach_float((f32 *)(cam_state + 0x64), pitch_goal, pitch_accel);
    }
    if (fabs_asm(yaw_goal) < fabs_asm(*(f32 *)(cam_state + 0x44))) {
        *(f32 *)(cam_state + 0x44) = yaw_goal;
    } else {
        approach_float((f32 *)(cam_state + 0x44), yaw_goal, yaw_accel);
    }
    *(f32 *)(cam_state + 0x60) = angle_add(*(f32 *)(cam_state + 0x60), *(f32 *)(cam_state + 0x64));
    *(f32 *)(cam_state + 0x40) = angle_add(*(f32 *)(cam_state + 0x40), *(f32 *)(cam_state + 0x44));
    if (*(f32 *)(cam_state + 0x60) > *(f32 *)(cam_state + 0xB4)) {
        *(f32 *)(cam_state + 0x60) = *(f32 *)(cam_state + 0xB4);
    } else if (*(f32 *)(cam_state + 0x60) < *(f32 *)(cam_state + 0xB8)) {
        *(f32 *)(cam_state + 0x60) = *(f32 *)(cam_state + 0xB8);
    }
    dir_from_angles(cam_state + 0xF0, 1.0f, *(f32 *)(cam_state + 0x40), -*(f32 *)(cam_state + 0x60));
    if (*(void **)(cam_state + 0xE8) != 0 && !(*(u16 *)(cam_state + 0xE0) & 2)) {
        vec_rotate_by_matrix(cam_state + 0xF0, cam_state + 0xF0, *(void **)(cam_state + 0xE8));
        *(V4_00413138 *)cam_state = *(V4_00413138 *)(cam_state + 0xF0);
        vec3_cross(cam_state + 0x10, cam_state, *(u8 **)(cam_state + 0xE8) + 0x20);
        vec_set_length(cam_state + 0x10, cam_state + 0x10, 1.0f);
        vec3_cross(cam_state + 0x20, cam_state + 0x10, cam_state);
        vec_set_length(cam_state + 0x20, cam_state + 0x20, 1.0f);
    } else {
        *(vu0_q *)&b = 0;
        b.y = *(f32 *)(cam_state + 0x60);
        b.z = *(f32 *)(cam_state + 0x40);
        a = b;
        mat3_from_euler_vu0(cam_state, &a);
    }
    a = *eye;
    b = *up;
    fps_cam_place(cam_state, &a, &b);
}
/* localdecomp:end func_L01_00413138 */

/* localdecomp:start func_L01_00413AE0 */
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_sub(f32 a, f32 b);
/* Returns 1 if the camera has a target and it lies on the side that the turn value points to,
   else 0. */
s32 fps_cam_target_side(u8 *cam_state, f32 turn) {
    u8 *target;
    target = *(u8 **)(cam_state + 140);
    if (target != 0) {
        return turn * angle_sub(fast_atan2(*(f32 *)(target + 16) - *(f32 *)(cam_state + 48), *(f32 *)(target + 20) - *(f32 *)(cam_state + 52)), *(f32 *)(cam_state + 64)) > 0.0f;
    }
    return 0;
}
/* localdecomp:end func_L01_00413AE0 */

/* localdecomp:start func_L01_00413B68 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00413B68;
typedef struct { u8 pad0[0x18]; u8 *f18; u8 pad1C[4]; V_00413B68 v20; V_00413B68 v30; } FpsCamCollResult;
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern f32 vec_distance(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern f32 fps_cam_probe_radius;
extern f32 fps_cam_end_sphere_radius;
__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6534, 4");
extern FpsCamCollResult coll_result;

/* Places the first-person camera for the given eye and pivot: pulls the eye in where the sweep
   from the pivot hits something and, if the camera has an offset, puts it that far back,
   shortening the distance smoothly around obstacles. */
void fps_cam_place(void *camera, void *eye, void *pivot) {
    u8 *cam_state = camera;
    V_00413B68 eye_pos;
    V_00413B68 pivot_pos;
    V_00413B68 pivot_to_eye;
    V_00413B68 eye_start;
    V_00413B68 v40;
    V_00413B68 back_point;
    V_00413B68 hit_point;
    V_00413B68 basis[3];
    f32 pivot_distance_sq;
    f32 back_distance;
    f32 hit_fraction;
    V_00413B68 *eye_pos_ptr = &eye_pos;
    V_00413B68 *pivot_pos_ptr = &pivot_pos;

    eye_pos = *(V_00413B68 *)eye;
    pivot_pos = *(V_00413B68 *)pivot;
    eye_start = eye_pos;
    vec_sub_ab(&pivot_to_eye, &eye_pos, &pivot_pos);
    pivot_distance_sq = vec3_dot(&pivot_to_eye, &pivot_to_eye);
    back_distance = vec_length(cam_state + 0xC0);
    if (fabs_asm(pivot_distance_sq) > 0.01f) {
        hit_fraction = coll_sphere_cast(pivot_pos_ptr, &eye_pos, 0x84, fps_cam_probe_radius, *(void **)(cam_state + 0xBC));
        if (hit_fraction < 1.0f) {
            if (coll_result.f18 == 0 || hit_fraction > 0.0f) {
                eye_pos = coll_result.v30;
            }
        }
    }
    if (back_distance == 0.0f) {
        *(V_00413B68 *)(cam_state + 0x30) = *eye_pos_ptr;
        return;
    }
    if (*(u16 *)(cam_state + 0xE0) & 4) {
        *(u16 *)(cam_state + 0xE0) &= ~4;
        approach_eased((f32 *)(cam_state + 0x124), cam_state + 0x128, 0.0f, 0.032f, 0.064f, 1.6000001f);
    } else {
        vec_rotate_by_matrix(&back_point, cam_state + 0xC0, cam_state);
        vec_set_length(&back_point, &back_point, back_distance + 0.5f);
        vec_add_ab(&back_point, &back_point, &eye_start);
        if (coll_line(eye_pos_ptr, &back_point, 4, *(void **)(cam_state + 0xBC), 0) != 0) {
            *(vu0_q *)&hit_point = *(vu0_q *)&coll_result.v20;
            if (coll_result.f18 != 0 && *(s16 *)(coll_result.f18 + 0xAA) != 0xD54 && ball_damage(cam_state + 0x30, 0, 0.51f, *(void **)(cam_state + 0xBC), 0) != 0) {
                back_distance = vec_distance(&eye_start, &hit_point) - 0.5f;
            } else if (coll_line(eye_pos_ptr, &back_point, 2, *(void **)(cam_state + 0xBC), 0) != 0) {
                back_distance = vec_distance(&eye_start, &coll_result.v20) - 0.5f;
            }
            if (back_distance < 0.0f) {
                *(V_00413B68 *)(cam_state + 0x30) = *eye_pos_ptr;
                return;
            }
        }
        if (back_distance < *(f32 *)(cam_state + 0x124)) {
            *(f32 *)(cam_state + 0x124) = back_distance;
            *(f32 *)(cam_state + 0x128) = 0.0f;
        } else if (back_distance > *(f32 *)(cam_state + 0x124)) {
            if (*(f32 *)(cam_state + 0x128) < 0.0f) {
                *(f32 *)(cam_state + 0x128) = 0.0f;
            }
            approach_eased((f32 *)(cam_state + 0x124), cam_state + 0x128, back_distance, 0.008f, 0.008f, 0.40000004f);
        }
    }
    vec_rotate_by_matrix(cam_state + 0x30, cam_state + 0xC0, cam_state);
    vec_set_length(&v40, cam_state + 0x30, *(f32 *)(cam_state + 0x124) - 1.0f);
    vec_set_length(cam_state + 0x30, cam_state + 0x30, *(f32 *)(cam_state + 0x124));
    vec_add_ba(cam_state + 0x30, cam_state + 0x30, &eye_start);
    vec_add_ba(&v40, &v40, eye_pos_ptr);
    if (coll_sphere_cast(&v40, cam_state + 0x30, 0x104, fps_cam_end_sphere_radius, *(void **)(cam_state + 0xBC)) < 1.0f) {
        *(vu0_q *)(cam_state + 0x30) = *(vu0_q *)&coll_result.v30;
    }
    mat3_from_euler_vu0(basis, cam_state + 0xD0);
    matrix_multiply(cam_state, cam_state, basis);
}
/* localdecomp:end func_L01_00413B68 */

/* localdecomp:start func_L01_00413F48 */
#include "vu0.h"
typedef struct { u8 p0[0x18]; u8 *p18; } T_13F48;
typedef struct { u8 p0[0x424]; f32 f424; u8 p428[0x38]; } E_13F48;
extern T_13F48 coll_result_00413F48;
extern vu0_q coll_hit_point_l01;
extern u8 *target_mobys[];
extern E_13F48 camera_transform_00413F48[];
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 fast_cos(f32);
extern f32 *moby_damage_record(u8 *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 moby_is_class_500_to_540(void *);

/* Picks the camera's aim-assist target and its weight: the category-5 moby that a ray along the
   view hits, otherwise the cheapest visible one within range and inside the view cone. A
   callback at +0xE4, if set, replaces all of this. */
void fps_cam_find_target(u8 *cam_state) {
    vu0_v4 *vp;
    vu0_v4 aim_end;
    u8 *candidates[16];
    vu0_v4 candidate_points[16];
    f32 candidate_weights[16];
    vu0_v4 point;
    vu0_v4 offset;
    u8 *previous_target;
    s32 moby_index;
    vu0_v4 *pt;
    E_13F48 *tab;
    u8 *moby;
    s32 count;
    s32 i;
    f32 min_dot;
    f32 best_cost;
    f32 distance;
    f32 cost;
    f32 weight;
    f32 dot;
    void (*custom_finder)(u8 *) = *(void (**)(u8 *))(cam_state + 0xE4);

    if (custom_finder != 0) {
        custom_finder(cam_state);
        return;
    }
    previous_target = *(u8 **)(cam_state + 0x8C);
    *(s32 *)(cam_state + 0x8C) = 0;
    *(f32 *)(cam_state + 0xB0) = 0;
    vec_set_length(&aim_end, cam_state, *(f32 *)(cam_state + 0x120));
    vec_add_ab(&aim_end, &aim_end, cam_state + 0x30);
    if (coll_line(cam_state + 0x30, &aim_end, 0, *(u8 **)(cam_state + 0xBC), 0) != 0) {
        u8 *p = coll_result_00413F48.p18;
        if (p != 0 && *(u8 **)(p + 0x24) != 0 && (*(u8 **)(p + 0x24))[0x46] == 5) {
            s32 class_id = *(s16 *)(p + 0xAA);
            if (class_id != 0x19C0 && class_id != 0x1AE6) {
                *(u8 **)(cam_state + 0x8C) = p;
                *(f32 *)(cam_state + 0xB0) = 1.0f;
            }
        }
        *(vu0_q *)(cam_state + 0x110) = coll_hit_point_l01;
    } else {
        *(vu0_q *)(cam_state + 0x110) = *(vu0_q *)&aim_end;
    }
    if (*(u8 **)(cam_state + 0x8C) == 0) {
        count = 0;
        best_cost = 37000000.0f;
        tab = &camera_transform_00413F48[*(s32 *)(cam_state + 0x12C)];
        min_dot = fast_cos(*(f32 *)(cam_state + 0x7C) * (tab->f424 / 1.1100293f));
        moby = target_mobys[0];
        if (moby != 0) {
            moby_index = 0;
            pt = &point;
            vp = candidate_points;
            do {
                if (moby[0x31] != 0 && *(u8 **)(moby + 0x24) != 0 && (*(u8 **)(moby + 0x24))[0x46] == 5 &&
                    *(s32 *)(moby + 0x98) != 0 && moby != *(u8 **)(cam_state + 0xBC) && *(s16 *)(moby + 0xAA) != 0x19C0 &&
                    *(s16 *)(moby + 0xAA) != 0x1AE6) {
                    f32 *r = moby_damage_record(moby);
                    if (r != 0) {
                        *(vu0_q *)&offset = 0;
                        offset.z = r[4];
                        point = offset;
                        vec_rotate_by_matrix(pt, pt, moby + 0xC0);
                        vec_add_ab(&point, &point, moby + 0x10);
                        vec_sub_ab(&offset, &point, cam_state + 0x30);
                        distance = vec_length(&offset);
                        if (!(*(f32 *)(cam_state + 0x120) < distance)) {
                            vec_scale(&offset, &offset, 1.0f / distance);
                            dot = vec3_dot(&offset, cam_state);
                            if (!(dot < min_dot)) {
                                weight = (dot - min_dot) / (1.0f - min_dot);
                                cost = distance + distance * weight;
                                if (moby_is_class_500_to_540(moby) != 0) {
                                    cost += 10.0f;
                                }
                                if (cost < best_cost) {
                                    best_cost = cost;
                                    candidates[count] = moby;
                                    *vp = point;
                                    candidate_weights[count] = weight;
                                    count++;
                                    vp++;
                                    if (count >= 16) break;
                                }
                            }
                        }
                    }
                }
                moby_index++;
                moby = target_mobys[moby_index];
            } while (moby != 0);
        }
        for (i = count - 1; i >= 0; i--) {
            if (coll_line(cam_state + 0x30, &candidate_points[i], 0, *(u8 **)(cam_state + 0xBC), 0) == 0 ||
                coll_result_00413F48.p18 == candidates[i]) {
                *(u8 **)(cam_state + 0x8C) = candidates[i];
                *(f32 *)(cam_state + 0xB0) = candidate_weights[i];
                break;
            }
        }
    }
    if (*(u8 **)(cam_state + 0x8C) != 0) {
        if (*(u8 **)(cam_state + 0x8C) == previous_target) {
            vec_sub_ab(cam_state + 0xA0, *(u8 **)(cam_state + 0x8C) + 0x10, cam_state + 0x90);
        }
        *(vu0_q *)(cam_state + 0x90) = *(vu0_q *)(*(u8 **)(cam_state + 0x8C) + 0x10);
    } else {
        qzero(cam_state + 0xA0);
    }
}
/* localdecomp:end func_L01_00413F48 */

LINKER_REMNANT("asm/levels", func_L01_00414360);
