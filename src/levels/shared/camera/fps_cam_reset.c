#include "common.h"

/* localdecomp:start func_L01_00412FE0 */
#include "vu0.h"

extern void func_0038D308(void *, void *);
extern void func_L01_00413B68(void *, void *, void *);
extern void func_00382760(void *, f32, f32, f32);

/* Resets the first-person camera to the eye position and angles given: clears its speeds and
   target, places the camera and clamps the pitch to its limits. */
void func_L01_00412FE0(void *camera, void *eye, f32 yaw, f32 pitch) {
    u8 *fps_cam = camera;
    vu0_v4 angles;
    vu0_v4 eye_copy;
    vu0_v4 pivot;
    f32 new_pitch;

    *(vu0_q *)&angles = 0;
    *(s32 *)(fps_cam + 0x44) = 0;
    qzero(fps_cam + 0xA0);
    *(s32 *)(fps_cam + 0x64) = 0;
    *(s32 *)(fps_cam + 0x80) = 0;
    *(s32 *)(fps_cam + 0x8C) = 0;
    *(s32 *)(fps_cam + 0xB0) = 0;
    *(f32 *)(fps_cam + 0x40) = yaw;
    *(f32 *)(fps_cam + 0x60) = pitch;
    angles.y = pitch;
    angles.z = yaw;
    func_0038D308(fps_cam, &angles);
    *(vu0_v4 *)(fps_cam + 0x30) = *(vu0_v4 *)eye;
    *(vu0_v4 *)(fps_cam + 0x140) = *(vu0_v4 *)eye;
    eye_copy = *(vu0_v4 *)eye;
    pivot = eye_copy;
    func_L01_00413B68(fps_cam, &eye_copy, &pivot);
    new_pitch = *(f32 *)(fps_cam + 0x60);
    if (*(f32 *)(fps_cam + 0xB4) < new_pitch) {
        *(f32 *)(fps_cam + 0x60) = *(f32 *)(fps_cam + 0xB4);
    } else if (new_pitch < *(f32 *)(fps_cam + 0xB8)) {
        *(f32 *)(fps_cam + 0x60) = *(f32 *)(fps_cam + 0xB8);
    }
    func_00382760(fps_cam + 0xF0, 1.0f, *(f32 *)(fps_cam + 0x40), -*(f32 *)(fps_cam + 0x60));
}
/* localdecomp:end func_L01_00412FE0 */

/* localdecomp:start func_L01_004130C0 */
/* Clears flag 2 at +0xE0, so the camera's look direction is again taken through its frame matrix
   (+0xE8), if it has one. */
void func_L01_004130C0(u8 *fps_cam) {
    *(u16 *)(fps_cam + 0xE0) &= ~2;
}
/* localdecomp:end func_L01_004130C0 */

/* localdecomp:start func_L01_004130D0 */
extern f32 func_0038CED8(void *v);
extern f32 func_0038D160(f32 a, f32 b);

/* Sets flag 2 at +0xE0 (the camera stops using its frame matrix) and, if it was clear, takes the
   yaw and pitch from the current look direction at +0xF0 so the view does not jump. */
void func_L01_004130D0(u8 *fps_cam)
{
    if (!(*(u16 *)(fps_cam + 224) & 2)) {
        *(u16 *)(fps_cam + 224) |= 2;
        *(f32 *)(fps_cam + 96) = -func_0038D160(func_0038CED8(fps_cam + 240), *(f32 *)(fps_cam + 248));
        *(f32 *)(fps_cam + 64) = func_0038D160(*(f32 *)(fps_cam + 240), *(f32 *)(fps_cam + 244));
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
} S_00413138;

__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6528, 4");
__asm__(".extern D_L01_001D652C, 4");
extern f32 D_L01_001D6530;
extern f32 D_L01_001D6528;
extern f32 D_L01_001D652C;
extern S_00413138 D_L01_001E2A40[];
extern s32 D_L01_00143AD0[][8];
extern s32 D_L01_00143A10[][8];
extern s32 D_L01_00143A70[][8];

extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L01_00413F48(u8 *);
extern s32 func_0038CB00(void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern s32 func_L01_00413AE0(u8 *, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_L01_00413B68(void *, void *, void *);

/* Per-frame update of the first-person camera. Turns the squared right-stick input (with the
   invert options and target assist) into yaw and pitch speeds, updates the angles and look
   direction, then places the camera. time_scale is eased into a global first. */
void func_L01_00413138(u8 *fps_cam, u8 *pad, V4_00413138 *eye, V4_00413138 *velocity, V4_00413138 *up, s32 setting, f32 time_scale) {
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

    func_003C4138((f32 *)(fps_cam + 0x134), time_scale * D_L01_001D6530, 0.0400000028f);
    if (setting == -1) {
        profile = (func_0038CEA8(fps_cam + 0xC0) != 0.0f) ? 1 : 2;
    } else {
        profile = setting;
    }
    turn_scale = (&D_L01_001E2A40[*(s32 *)(fps_cam + 0x12C)])->f424 / 1.11002934f;
    turn_scale *= func_003C4088(0.25f, 1.25f, (f32)D_L01_00143AD0[profile][*(s32 *)(fps_cam + 0x138)] * 0.015625f);
    func_L01_00413F48(fps_cam);
    func_0038CB00(fps_cam + 0x86);
    if (*(void **)(fps_cam + 0xE8) != 0 && !(*(u16 *)(fps_cam + 0xE0) & 2)) {
        func_0038D000(fps_cam + 0xF0, fps_cam + 0xF0, *(void **)(fps_cam + 0xEC));
        *(f32 *)(fps_cam + 0x40) = func_0038D160(*(f32 *)(fps_cam + 0xF0), *(f32 *)(fps_cam + 0xF4));
        *(f32 *)(fps_cam + 0x60) = -func_0038D160(func_0038CED8(fps_cam + 0xF0), *(f32 *)(fps_cam + 0xF8));
    }
    stick_x = -*(f32 *)(pad + 0x100);
    stick_y = *(f32 *)(pad + 0x104);
    if (*(u16 *)(fps_cam + 0xE0) & 1) {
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
    if (D_L01_00143A10[profile][*(s32 *)(fps_cam + 0x138)] != 0) {
        stick_y = -stick_y;
    }
    if (!(*(u16 *)(fps_cam + 0xE0) & 8) && D_L01_00143A70[profile][*(s32 *)(fps_cam + 0x138)] != 0) {
        stick_x = -stick_x;
    }
    stick_x = stick_x * fabs_asm(stick_x);
    stick_y = stick_y * fabs_asm(stick_y);
    raw_stick_x = stick_x;
    if (*(s16 *)(fps_cam + 0x86) != 0 && fabs_asm(stick_x) < fabs_asm(*(f32 *)(fps_cam + 0x88))) {
        if (func_L01_00413AE0(fps_cam, *(f32 *)(fps_cam + 0x44)) != 0) {
            stick_x = *(f32 *)(fps_cam + 0x88);
        } else {
            *(s16 *)(fps_cam + 0x86) = 0;
        }
    }
    switch (*(s32 *)(fps_cam + 0x80)) {
    case 1:
        if (fabs_asm(stick_x) <= 0.99000001f) {
            *(s32 *)(fps_cam + 0x80) = 0;
        }
        break;
    case 0:
        if (0.99000001f < fabs_asm(stick_x)) {
            if (*(void **)(fps_cam + 0x8C) == 0 || *(s16 *)(fps_cam + 0x84) >= 8) {
                *(s32 *)(fps_cam + 0x80) = 1;
            } else {
                *(s16 *)(fps_cam + 0x84) += 1;
            }
        } else {
            *(s16 *)(fps_cam + 0x84) = 0;
        }
        break;
    }
    if (0.850000024f <= fabs_asm(raw_stick_x)) {
        if (func_L01_00413AE0(fps_cam, stick_x)) {
            *(f32 *)(fps_cam + 0x88) = stick_x;
            *(s16 *)(fps_cam + 0x86) = 6;
        }
    } else if (*(s16 *)(fps_cam + 0x86) != 0) {
        if (func_L01_00413AE0(fps_cam, *(f32 *)(fps_cam + 0x44)) == 0) {
            *(s16 *)(fps_cam + 0x86) = 0;
        }
    }
    turn_latch = *(s32 *)(fps_cam + 0x80);
    switch (turn_latch) {
    case 1: {
        f32 sign = -1.0f;
        if (0.0f < stick_x) {
            sign = 1.0f;
        }
        yaw_goal = *(f32 *)(fps_cam + 0x48) * sign;
        target = *(u8 **)(fps_cam + 0x8C);
        yaw_accel = *(f32 *)(fps_cam + 0x50);
        if (target != 0) {
            yaw_accel *= 0.333000004f;
        }
        break;
    }
    case 0:
    default: {
        f32 absX = fabs_asm(stick_x);
        yaw_goal = *(f32 *)(fps_cam + 0x4C) * stick_x;
        target = *(u8 **)(fps_cam + 0x8C);
        yaw_accel = *(f32 *)(fps_cam + 0x54) * absX;
        if (fabs_asm(raw_stick_x) < absX) {
            yaw_accel += yaw_accel;
        }
        break;
    }
    }
    yaw_accel *= turn_scale;
    pitch_goal = *(f32 *)(fps_cam + 0x68) * stick_y;
    pitch_accel = *(f32 *)(fps_cam + 0x6C) * fabs_asm(stick_y);
    pitch_goal *= turn_scale;
    yaw_goal *= turn_scale;
    pitch_accel *= turn_scale;
    if (*(f32 *)(fps_cam + 0xB0) != 0.0f) {
        f32 limit;
        f32 damp = turn_latch == 0 ? *(f32 *)(fps_cam + 0x5C) : *(f32 *)(fps_cam + 0x58);
        limit = yaw_goal * (1.0f - damp * *(f32 *)(fps_cam + 0xB0));
        limit = fabs_asm(limit);
        if (limit < yaw_goal) {
            yaw_goal = limit;
        } else {
            limit = -limit;
            if (yaw_goal < limit) {
                yaw_goal = limit;
            }
        }
        limit = pitch_goal * (1.0f - *(f32 *)(fps_cam + 0x70) * *(f32 *)(fps_cam + 0xB0));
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
    if (fabs_asm(raw_stick_x) < 0.850000024f && *(s16 *)(fps_cam + 0x86) != 0) {
        f32 angle_to_target;
        if (target == 0) {
            goto apply;
        }
        angle_to_target = func_0038DB00(func_0038D160(*(f32 *)(target + 0x10) - eye->x, *(f32 *)(target + 0x14) - eye->y), *(f32 *)(fps_cam + 0x40));
        next_yaw_speed = *(f32 *)(fps_cam + 0x44);
        func_003C4138(&next_yaw_speed, yaw_goal, yaw_accel);
        if (yaw_goal < next_yaw_speed) {
            next_yaw_speed = yaw_goal;
        } else if (next_yaw_speed < -yaw_goal) {
            next_yaw_speed = -yaw_goal;
        }
        if (fabs_asm(angle_to_target) < fabs_asm(next_yaw_speed)) {
            *(s16 *)(fps_cam + 0x86) = 0;
            yaw_goal = angle_to_target;
        }
    }
    if (*(void **)(fps_cam + 0x8C) != 0 && *(s32 *)(fps_cam + 0x80) != 1 && !(*(u16 *)(fps_cam + 0xE0) & 0x20)
        && !(*(f32 *)(pad + 0x100) == 0.0f && *(f32 *)(pad + 0x104) == 0.0f && *(f32 *)(pad + 0x108) == 0.0f && *(f32 *)(pad + 0x10C) == 0.0f)) {
        f32 assist_scale = 1.0f;
        f32 target_distance;
        f32 yaw_assist;
        f32 pitch_factor;
        vec_sub_ab(&a, velocity, fps_cam + 0xA0);
        if (*(u16 *)(fps_cam + 0xE0) & 0x20) {
            assist_scale = 0.5f;
        }
        if (0.160000011f < func_0038CEA8(&a)) {
            func_0038CF68(&a, &a, 0.160000011f);
        }
        target_distance = func_0038CF00(eye, *(u8 **)(fps_cam + 0x8C) + 0x10);
        yaw_assist = -(func_0038CE68(&a, fps_cam + 0x10) / target_distance) * *(f32 *)(fps_cam + 0x74) * *(f32 *)(fps_cam + 0xB0) * assist_scale;
        if (0.0314159282f < yaw_assist) {
            yaw_assist = 0.0314159282f;
        } else if (yaw_assist < -0.0314159282f) {
            yaw_assist = -0.0314159282f;
        }
        yaw_accel += fabs_asm(yaw_assist);
        pitch_factor = *(f32 *)(fps_cam + 0x78);
        yaw_goal += yaw_assist;
        if (target_distance < D_L01_001D6528) {
            f32 t = (target_distance - D_L01_001D652C) / (D_L01_001D6528 - D_L01_001D652C);
            if (t < 0.0f) {
                t = 0.0f;
            }
            pitch_factor *= t;
        }
        {
            f32 pitch_assist = func_0038CE68(&a, fps_cam + 0x20) / target_distance * pitch_factor * *(f32 *)(fps_cam + 0xB0) * assist_scale;
            pitch_accel += fabs_asm(pitch_assist);
            pitch_goal += pitch_assist;
        }
    }
apply:
    if (fabs_asm(pitch_goal) < fabs_asm(*(f32 *)(fps_cam + 0x64))) {
        *(f32 *)(fps_cam + 0x64) = pitch_goal;
    } else {
        func_003C4138((f32 *)(fps_cam + 0x64), pitch_goal, pitch_accel);
    }
    if (fabs_asm(yaw_goal) < fabs_asm(*(f32 *)(fps_cam + 0x44))) {
        *(f32 *)(fps_cam + 0x44) = yaw_goal;
    } else {
        func_003C4138((f32 *)(fps_cam + 0x44), yaw_goal, yaw_accel);
    }
    *(f32 *)(fps_cam + 0x60) = func_0038DAB8(*(f32 *)(fps_cam + 0x60), *(f32 *)(fps_cam + 0x64));
    *(f32 *)(fps_cam + 0x40) = func_0038DAB8(*(f32 *)(fps_cam + 0x40), *(f32 *)(fps_cam + 0x44));
    if (*(f32 *)(fps_cam + 0x60) > *(f32 *)(fps_cam + 0xB4)) {
        *(f32 *)(fps_cam + 0x60) = *(f32 *)(fps_cam + 0xB4);
    } else if (*(f32 *)(fps_cam + 0x60) < *(f32 *)(fps_cam + 0xB8)) {
        *(f32 *)(fps_cam + 0x60) = *(f32 *)(fps_cam + 0xB8);
    }
    func_00382760(fps_cam + 0xF0, 1.0f, *(f32 *)(fps_cam + 0x40), -*(f32 *)(fps_cam + 0x60));
    if (*(void **)(fps_cam + 0xE8) != 0 && !(*(u16 *)(fps_cam + 0xE0) & 2)) {
        func_0038D000(fps_cam + 0xF0, fps_cam + 0xF0, *(void **)(fps_cam + 0xE8));
        *(V4_00413138 *)fps_cam = *(V4_00413138 *)(fps_cam + 0xF0);
        func_0038CE90(fps_cam + 0x10, fps_cam, *(u8 **)(fps_cam + 0xE8) + 0x20);
        func_0038CF68(fps_cam + 0x10, fps_cam + 0x10, 1.0f);
        func_0038CE90(fps_cam + 0x20, fps_cam + 0x10, fps_cam);
        func_0038CF68(fps_cam + 0x20, fps_cam + 0x20, 1.0f);
    } else {
        *(vu0_q *)&b = 0;
        b.y = *(f32 *)(fps_cam + 0x60);
        b.z = *(f32 *)(fps_cam + 0x40);
        a = b;
        func_0038D308(fps_cam, &a);
    }
    a = *eye;
    b = *up;
    func_L01_00413B68(fps_cam, &a, &b);
}
/* localdecomp:end func_L01_00413138 */

/* localdecomp:start func_L01_00413AE0 */
extern f32 func_0038D160(f32 a, f32 b);
extern f32 func_0038DB00(f32 a, f32 b);
/* Returns 1 if the camera has a target and it lies on the side that the turn value points to,
   else 0. */
s32 func_L01_00413AE0(u8 *fps_cam, f32 turn) {
    u8 *target;
    target = *(u8 **)(fps_cam + 140);
    if (target != 0) {
        return turn * func_0038DB00(func_0038D160(*(f32 *)(target + 16) - *(f32 *)(fps_cam + 48), *(f32 *)(target + 20) - *(f32 *)(fps_cam + 52)), *(f32 *)(fps_cam + 64)) > 0.0f;
    }
    return 0;
}
/* localdecomp:end func_L01_00413AE0 */

/* localdecomp:start func_L01_00413B68 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00413B68;
typedef struct { u8 pad0[0x18]; u8 *f18; u8 pad1C[4]; V_00413B68 v20; V_00413B68 v30; } S_00413B68;
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_L01_00446E38(void *, void *, s32, f32, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern f32 D_L01_001D6530;
extern f32 D_L01_001D6534;
__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6534, 4");
extern S_00413B68 D_L01_001EAA00;

/* Places the first-person camera for the given eye and pivot: pulls the eye in where the sweep
   from the pivot hits something and, if the camera has an offset, puts it that far back,
   shortening the distance smoothly around obstacles. */
void func_L01_00413B68(void *camera, void *eye, void *pivot) {
    u8 *fps_cam = camera;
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
    pivot_distance_sq = func_0038CE68(&pivot_to_eye, &pivot_to_eye);
    back_distance = func_0038CEA8(fps_cam + 0xC0);
    if (fabs_asm(pivot_distance_sq) > 0.01f) {
        hit_fraction = func_L01_00446E38(pivot_pos_ptr, &eye_pos, 0x84, D_L01_001D6530, *(void **)(fps_cam + 0xBC));
        if (hit_fraction < 1.0f) {
            if (D_L01_001EAA00.f18 == 0 || hit_fraction > 0.0f) {
                eye_pos = D_L01_001EAA00.v30;
            }
        }
    }
    if (back_distance == 0.0f) {
        *(V_00413B68 *)(fps_cam + 0x30) = *eye_pos_ptr;
        return;
    }
    if (*(u16 *)(fps_cam + 0xE0) & 4) {
        *(u16 *)(fps_cam + 0xE0) &= ~4;
        func_003C41A0((f32 *)(fps_cam + 0x124), fps_cam + 0x128, 0.0f, 0.032f, 0.064f, 1.6000001f);
    } else {
        func_0038D000(&back_point, fps_cam + 0xC0, fps_cam);
        func_0038CF68(&back_point, &back_point, back_distance + 0.5f);
        vec_add_ab(&back_point, &back_point, &eye_start);
        if (func_003D3CB0(eye_pos_ptr, &back_point, 4, *(void **)(fps_cam + 0xBC), 0) != 0) {
            *(vu0_q *)&hit_point = *(vu0_q *)&D_L01_001EAA00.v20;
            if (D_L01_001EAA00.f18 != 0 && *(s16 *)(D_L01_001EAA00.f18 + 0xAA) != 0xD54 && func_003D4D00(fps_cam + 0x30, 0, 0.51f, *(void **)(fps_cam + 0xBC), 0) != 0) {
                back_distance = func_0038CF00(&eye_start, &hit_point) - 0.5f;
            } else if (func_003D3CB0(eye_pos_ptr, &back_point, 2, *(void **)(fps_cam + 0xBC), 0) != 0) {
                back_distance = func_0038CF00(&eye_start, &D_L01_001EAA00.v20) - 0.5f;
            }
            if (back_distance < 0.0f) {
                *(V_00413B68 *)(fps_cam + 0x30) = *eye_pos_ptr;
                return;
            }
        }
        if (back_distance < *(f32 *)(fps_cam + 0x124)) {
            *(f32 *)(fps_cam + 0x124) = back_distance;
            *(f32 *)(fps_cam + 0x128) = 0.0f;
        } else if (back_distance > *(f32 *)(fps_cam + 0x124)) {
            if (*(f32 *)(fps_cam + 0x128) < 0.0f) {
                *(f32 *)(fps_cam + 0x128) = 0.0f;
            }
            func_003C41A0((f32 *)(fps_cam + 0x124), fps_cam + 0x128, back_distance, 0.008f, 0.008f, 0.40000004f);
        }
    }
    func_0038D000(fps_cam + 0x30, fps_cam + 0xC0, fps_cam);
    func_0038CF68(&v40, fps_cam + 0x30, *(f32 *)(fps_cam + 0x124) - 1.0f);
    func_0038CF68(fps_cam + 0x30, fps_cam + 0x30, *(f32 *)(fps_cam + 0x124));
    vec_add_ba(fps_cam + 0x30, fps_cam + 0x30, &eye_start);
    vec_add_ba(&v40, &v40, eye_pos_ptr);
    if (func_L01_00446E38(&v40, fps_cam + 0x30, 0x104, D_L01_001D6534, *(void **)(fps_cam + 0xBC)) < 1.0f) {
        *(vu0_q *)(fps_cam + 0x30) = *(vu0_q *)&D_L01_001EAA00.v30;
    }
    func_0038D308(basis, fps_cam + 0xD0);
    func_0038D5F0(fps_cam, fps_cam, basis);
}
/* localdecomp:end func_L01_00413B68 */

/* localdecomp:start func_L01_00413F48 */
#include "vu0.h"
typedef struct { u8 p0[0x18]; u8 *p18; } T_13F48;
typedef struct { u8 p0[0x424]; f32 f424; u8 p428[0x38]; } E_13F48;
extern T_13F48 D_L01_001EAA00_00413F48;
extern vu0_q D_L01_001EAA20_00413F48;
extern u8 *D_L01_0021E860_00413F48[];
extern E_13F48 D_L01_001E2A40_00413F48[];
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038D098(f32);
extern f32 *func_00382348(u8 *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_003C4B50(void *);

/* Picks the camera's aim-assist target and its weight: the category-5 moby that a ray along the
   view hits, otherwise the cheapest visible one within range and inside the view cone. A
   callback at +0xE4, if set, replaces all of this. */
void func_L01_00413F48(u8 *fps_cam) {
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
    void (*custom_finder)(u8 *) = *(void (**)(u8 *))(fps_cam + 0xE4);

    if (custom_finder != 0) {
        custom_finder(fps_cam);
        return;
    }
    previous_target = *(u8 **)(fps_cam + 0x8C);
    *(s32 *)(fps_cam + 0x8C) = 0;
    *(f32 *)(fps_cam + 0xB0) = 0;
    func_0038CF68(&aim_end, fps_cam, *(f32 *)(fps_cam + 0x120));
    vec_add_ab(&aim_end, &aim_end, fps_cam + 0x30);
    if (func_003D3CB0(fps_cam + 0x30, &aim_end, 0, *(u8 **)(fps_cam + 0xBC), 0) != 0) {
        u8 *p = D_L01_001EAA00_00413F48.p18;
        if (p != 0 && *(u8 **)(p + 0x24) != 0 && (*(u8 **)(p + 0x24))[0x46] == 5) {
            s32 class_id = *(s16 *)(p + 0xAA);
            if (class_id != 0x19C0 && class_id != 0x1AE6) {
                *(u8 **)(fps_cam + 0x8C) = p;
                *(f32 *)(fps_cam + 0xB0) = 1.0f;
            }
        }
        *(vu0_q *)(fps_cam + 0x110) = D_L01_001EAA20_00413F48;
    } else {
        *(vu0_q *)(fps_cam + 0x110) = *(vu0_q *)&aim_end;
    }
    if (*(u8 **)(fps_cam + 0x8C) == 0) {
        count = 0;
        best_cost = 37000000.0f;
        tab = &D_L01_001E2A40_00413F48[*(s32 *)(fps_cam + 0x12C)];
        min_dot = func_0038D098(*(f32 *)(fps_cam + 0x7C) * (tab->f424 / 1.1100293f));
        moby = D_L01_0021E860_00413F48[0];
        if (moby != 0) {
            moby_index = 0;
            pt = &point;
            vp = candidate_points;
            do {
                if (moby[0x31] != 0 && *(u8 **)(moby + 0x24) != 0 && (*(u8 **)(moby + 0x24))[0x46] == 5 &&
                    *(s32 *)(moby + 0x98) != 0 && moby != *(u8 **)(fps_cam + 0xBC) && *(s16 *)(moby + 0xAA) != 0x19C0 &&
                    *(s16 *)(moby + 0xAA) != 0x1AE6) {
                    f32 *r = func_00382348(moby);
                    if (r != 0) {
                        *(vu0_q *)&offset = 0;
                        offset.z = r[4];
                        point = offset;
                        func_0038D000(pt, pt, moby + 0xC0);
                        vec_add_ab(&point, &point, moby + 0x10);
                        vec_sub_ab(&offset, &point, fps_cam + 0x30);
                        distance = func_0038CEA8(&offset);
                        if (!(*(f32 *)(fps_cam + 0x120) < distance)) {
                            func_0038CE20(&offset, &offset, 1.0f / distance);
                            dot = func_0038CE68(&offset, fps_cam);
                            if (!(dot < min_dot)) {
                                weight = (dot - min_dot) / (1.0f - min_dot);
                                cost = distance + distance * weight;
                                if (func_003C4B50(moby) != 0) {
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
                moby = D_L01_0021E860_00413F48[moby_index];
            } while (moby != 0);
        }
        for (i = count - 1; i >= 0; i--) {
            if (func_003D3CB0(fps_cam + 0x30, &candidate_points[i], 0, *(u8 **)(fps_cam + 0xBC), 0) == 0 ||
                D_L01_001EAA00_00413F48.p18 == candidates[i]) {
                *(u8 **)(fps_cam + 0x8C) = candidates[i];
                *(f32 *)(fps_cam + 0xB0) = candidate_weights[i];
                break;
            }
        }
    }
    if (*(u8 **)(fps_cam + 0x8C) != 0) {
        if (*(u8 **)(fps_cam + 0x8C) == previous_target) {
            vec_sub_ab(fps_cam + 0xA0, *(u8 **)(fps_cam + 0x8C) + 0x10, fps_cam + 0x90);
        }
        *(vu0_q *)(fps_cam + 0x90) = *(vu0_q *)(*(u8 **)(fps_cam + 0x8C) + 0x10);
    } else {
        qzero(fps_cam + 0xA0);
    }
}
/* localdecomp:end func_L01_00413F48 */

LINKER_REMNANT("asm/levels", func_L01_00414360);
