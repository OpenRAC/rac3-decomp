#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004BCB20 */
/* from this repository's `hero_stick_move` (L01_004E7338.c), plus the body_kind 5 path */
#include "vu0.h"

typedef struct S_004BCB20v {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S_004BCB20v __attribute__((aligned(16)));

typedef struct HeroStickMoveVidcomic {
    u8 pad0[0x98];
    f32 f98;
    u8 pad9C[0x190 - 0x9C];
    S_004BCB20v move;
    f32 move_angle;
    u8 pad1A4[0x1B0 - 0x1A4];
    f32 target_speed;
    u8 pad1B4[0x1434 - 0x1B4];
    s16 h1434;
    u8 backpedal;
    u8 strafe_side;
    u8 pad1438[0x16B0 - 0x1438];
    s32 f16B0;
    u8 pad16B4[0x2260 - 0x16B4];
    f32 stick_x;
    f32 stick_y;
    u8 pad2268[0x25C0 - 0x2268];
    u8 *res25C0;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 body_kind;
    u8 pad25E5[0x25F4 - 0x25E5];
    u8 strafe_active;
    u8 pad25F5[0x2838 - 0x25F5];
    f32 stick_mag;
} HeroStickMoveVidcomic;

typedef struct CameraYawView {
    u8 pad0[0x18];
    f32 x18;
} CameraYawView;

extern u8 hero[];
extern u8 camera_transform_vidcomic[];
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 hero_facing_yaw(void);
extern void divide_vector_xyz(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_set_up_component(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);

/* Sets the hero's move angle, move vector and target speed (max_speed times the stick length)
   from the left stick; mode 1 zeroes a small stick axis. Body kind 5 uses only the x axis, and
   while strafing it also records the strafe side. */
void hero_stick_move_vidcomic(f32 max_speed, s32 mode) {
    S_004BCB20v stick;
    S_004BCB20v forward;
    f32 length;
    f32 angle;
    s32 strafe;
    f32 stick_angle;
    f32 zero;
    f32 stick_y;
    f32 stick_x;

    stick.x = (*(HeroStickMoveVidcomic *)&hero).stick_x;
    stick.y = -(*(HeroStickMoveVidcomic *)&hero).stick_y;
    if ((*(HeroStickMoveVidcomic *)&hero).body_kind == 5) {
        f32 z = 0.0f;
        stick.w = z;
        stick.z = z;
        stick.y = z;
        (*(HeroStickMoveVidcomic *)&hero).move_angle = fast_atan2(stick.x, z);
        (*(HeroStickMoveVidcomic *)&hero).move = stick;
        (*(HeroStickMoveVidcomic *)&hero).target_speed = max_speed * vec_length_xy(&stick);
        return;
    }
    if (mode == 1) {
        if (fabs_asm(stick.y) > 0.7f && fabs_asm(stick.x) < 0.12f) {
            stick.x = 0.0f;
        }
        if (fabs_asm(stick.x) > 0.7f && fabs_asm(stick.y) < 0.12f) {
            stick.y = 0.0f;
        }
    }
    length = vec_length_xy(&stick);
    if (1.0f < length) {
        divide_vector_xyz(&stick, &stick, length);
    }
    if (stick.x == 0.0f && stick.y == 0.0f) {
        (*(HeroStickMoveVidcomic *)&hero).target_speed = 0.0f;
        if ((*(HeroStickMoveVidcomic *)&hero).strafe_active) {
            (*(HeroStickMoveVidcomic *)&hero).move_angle = hero_facing_yaw();
        } else {
            (*(HeroStickMoveVidcomic *)&hero).move_angle = (*(HeroStickMoveVidcomic *)&hero).f98;
        }
        *(vu0_q *)&forward = 0;
        forward.x = 1.0f;
        vec_rotate_by_matrix(&(*(HeroStickMoveVidcomic *)&hero).move, &forward,
                      (*(HeroStickMoveVidcomic *)&hero).res25C0 + 0xC0);
        return;
    }
    angle = fast_atan2(-stick.y, -stick.x);
    (*(HeroStickMoveVidcomic *)&hero).move_angle = angle;
    if ((*(HeroStickMoveVidcomic *)&hero).h1434 != 0 ||
        ((*(HeroStickMoveVidcomic *)&hero).f16B0 == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) {
        strafe = 2;
        stick_angle = fast_atan2(stick.x, stick.y);
        if (angle_between(stick_angle, 1.5707964f) < 0.78539819f) {
            strafe = 3;
        } else if (angle_between(stick_angle, 0.0f) < 0.78539819f) {
            strafe = 1;
        } else if (angle_between(stick_angle, 3.1415927f) < 0.78539819f) {
            strafe = 0;
        }
        (*(HeroStickMoveVidcomic *)&hero).strafe_side = strafe;
        if (strafe == 3 && 0.15f < (*(HeroStickMoveVidcomic *)&hero).stick_mag) {
            (*(HeroStickMoveVidcomic *)&hero).backpedal = 1;
        } else {
            (*(HeroStickMoveVidcomic *)&hero).backpedal = 0;
        }
    }
    zero = 0.0f;
    (*(HeroStickMoveVidcomic *)&hero).move_angle =
        angle_add((*(HeroStickMoveVidcomic *)&hero).move_angle, ((CameraYawView *)camera_transform_vidcomic)->x18);
    stick_x = stick.x;
    stick_y = stick.y;
    stick.y = -stick_x;
    stick.x = -stick_y;
    stick.w = zero;
    stick.z = zero;
    vec_rotate_by_matrix(&(*(HeroStickMoveVidcomic *)&hero).move, &stick, camera_transform_vidcomic + 0x380);
    hero_set_up_component(&(*(HeroStickMoveVidcomic *)&hero).move, &(*(HeroStickMoveVidcomic *)&hero).move, zero);
    vec_set_length(&(*(HeroStickMoveVidcomic *)&hero).move, &(*(HeroStickMoveVidcomic *)&hero).move, 1.0f);
    (*(HeroStickMoveVidcomic *)&hero).target_speed = max_speed * vec_length_xy(&stick);
}
/* localdecomp:end func_L30_004BCB20 */
