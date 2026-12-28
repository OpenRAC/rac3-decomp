#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L30_004BCB20 */
/* from this repository's `hero_stick_move` (L01_004E7338.c), plus the body_kind 5 path */
#include "vu0.h"


typedef struct CameraYawView {
    u8 pad0[0x18];
    f32 angle;
} CameraYawView;

extern struct Hero hero;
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
    vu0_v4 stick;
    vu0_v4 forward;
    f32 length;
    f32 angle;
    s32 strafe;
    f32 stick_angle;
    f32 zero;
    f32 stick_y;
    f32 stick_x;

    stick.x = hero.stick_x;
    stick.y = -hero.stick_y;
    if (hero.body_kind == 5) {
        f32 z = 0.0f;
        stick.w = z;
        stick.z = z;
        stick.y = z;
        hero.move_angle = fast_atan2(stick.x, z);
        hero.move_dir = stick;
        hero.speed_target = max_speed * vec_length_xy(&stick);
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
        hero.speed_target = 0.0f;
        if (hero.gravity_mode) {
            hero.move_angle = hero_facing_yaw();
        } else {
            hero.move_angle = hero.rot.z;
        }
        *(vu0_q *)&forward = 0;
        forward.x = 1.0f;
        vec_rotate_by_matrix(&hero.move_dir, &forward,
                      ((u8 *)hero.body_moby) + 0xC0);
        return;
    }
    angle = fast_atan2(-stick.y, -stick.x);
    hero.move_angle = angle;
    if (hero.lockon_strafing != 0 ||
        (hero.look_cam_mode == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) {
        strafe = 2;
        stick_angle = fast_atan2(stick.x, stick.y);
        if (angle_between(stick_angle, DEG_TO_RAD(90.0f)) < DEG_TO_RAD(45.0f)) {
            strafe = 3;
        } else if (angle_between(stick_angle, 0.0f) < DEG_TO_RAD(45.0f)) {
            strafe = 1;
        } else if (angle_between(stick_angle, DEG_TO_RAD(180.0f)) < DEG_TO_RAD(45.0f)) {
            strafe = 0;
        }
        hero.lockon_strafe_dir = strafe;
        if (strafe == 3 && 0.15f < hero.stick_mag) {
            hero.lockon_strafe_back = 1;
        } else {
            hero.lockon_strafe_back = 0;
        }
    }
    zero = 0.0f;
    hero.move_angle =
        angle_add(hero.move_angle, ((CameraYawView *)camera_transform_vidcomic)->angle);
    stick_x = stick.x;
    stick_y = stick.y;
    stick.y = -stick_x;
    stick.x = -stick_y;
    stick.w = zero;
    stick.z = zero;
    vec_rotate_by_matrix(&hero.move_dir, &stick, camera_transform_vidcomic + 0x380);
    hero_set_up_component(&hero.move_dir, &hero.move_dir, zero);
    vec_set_length(&hero.move_dir, &hero.move_dir, 1.0f);
    hero.speed_target = max_speed * vec_length_xy(&stick);
}
/* localdecomp:end func_L30_004BCB20 */
