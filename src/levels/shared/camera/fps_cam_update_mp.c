#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00595C18 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00595C18;

typedef struct {
    s8 pad0[0x424];
    f32 f424;
    s8 pad428[0x460 - 0x428];
} MpFpsCamGameCamera;

__asm__(".extern D_001D7168_sda, 4");
__asm__(".extern D_001D7160_sda, 4");
__asm__(".extern D_001D7164_sda, 4");
extern f32 D_001D7168_sda;
extern f32 D_001D7160_sda;
extern f32 D_001D7164_sda;
extern MpFpsCamGameCamera mp_game_cameras[];
extern s32 net_camera_speeds[][8];
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];

extern f32 approach_float(f32 *, f32, f32);
extern f32 vec_length(void *);
extern f32 lerp(f32, f32, f32);
extern void fps_cam_find_target_mp(void *);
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
extern void camera_boom_collide_mp(void *, void *, void *);

/* Updates a first-person camera for one frame: reads the sticks (or the d-pad) with the player's
   speed and inversion settings, eases the yaw and pitch speeds, applies aim assist toward the
   current target, then turns the camera and places it. Angles are in radians. */
void fps_cam_update_mp(u8 *cam, u8 *pad, V4_00595C18 *pivot, V4_00595C18 *player_motion, V4_00595C18 *anchor, s32 settings_set, f32 dt) {
    f32 scale;
    f32 stick_x, stick_y;
    f32 raw_stick_x;
    f32 yaw_speed, pitch_speed;
    f32 yaw_accel, pitch_accel;
    s32 set;
    s32 turn_state;
    u8 *target;
    f32 eased_speed;
    V4_00595C18 a;
    V4_00595C18 b;

    approach_float((f32 *)(cam + 0x134), dt * D_001D7168_sda, 0.0400000028f);
    if (settings_set == -1) {
        set = (vec_length(cam + 0xC0) != 0.0f) ? 1 : 2;
    } else {
        set = settings_set;
    }
    scale = (&mp_game_cameras[*(s32 *)(cam + 0x12C)])->f424 / 1.11002934f;
    scale *= lerp(0.25f, 1.25f, (f32)net_camera_speeds[set][*(s32 *)(cam + 0x138)] * 0.015625f);
    fps_cam_find_target_mp(cam);
    timer_tick_short(cam + 0x86);
    if (*(void **)(cam + 0xE8) != 0 && !(*(u16 *)(cam + 0xE0) & 2)) {
        vec_rotate_by_matrix(cam + 0xF0, cam + 0xF0, *(void **)(cam + 0xEC));
        *(f32 *)(cam + 0x40) = fast_atan2(*(f32 *)(cam + 0xF0), *(f32 *)(cam + 0xF4));
        *(f32 *)(cam + 0x60) = -fast_atan2(vec_length_xy(cam + 0xF0), *(f32 *)(cam + 0xF8));
    }
    stick_x = -*(f32 *)(pad + 0x100);
    stick_y = *(f32 *)(pad + 0x104);
    if (*(u16 *)(cam + 0xE0) & 1) {
        if (fabs_asm(stick_y) < fabs_asm(*(f32 *)(pad + 0x10C))) {
            stick_y = *(f32 *)(pad + 0x10C);
        }
        if (fabs_asm(stick_x) < fabs_asm(*(f32 *)(pad + 0x108))) {
            stick_x = -*(f32 *)(pad + 0x108);
        }
        if (stick_y * stick_y + stick_x * stick_x < 0.25f) {
            s32 buttons = *(s32 *)(pad + 0x1B0);
            s32 down = (buttons >> 14) & 1;
            s32 anchor = (buttons >> 12) & 1;
            s32 left = (buttons >> 15) & 1;
            s32 right = (buttons >> 13) & 1;
            anchor = down - anchor;
            right = left - right;
            stick_y = anchor;
            stick_x = right;
        }
    }
    if (net_camera_invert_y[set][*(s32 *)(cam + 0x138)] != 0) {
        stick_y = -stick_y;
    }
    if (!(*(u16 *)(cam + 0xE0) & 8) && net_camera_invert_x[set][*(s32 *)(cam + 0x138)] != 0) {
        stick_x = -stick_x;
    }
    stick_x = stick_x * fabs_asm(stick_x);
    stick_y = stick_y * fabs_asm(stick_y);
    raw_stick_x = stick_x;
    if (*(s16 *)(cam + 0x86) != 0 && fabs_asm(stick_x) < fabs_asm(*(f32 *)(cam + 0x88))) {
        if (fps_cam_target_side(cam, *(f32 *)(cam + 0x44)) != 0) {
            stick_x = *(f32 *)(cam + 0x88);
        } else {
            *(s16 *)(cam + 0x86) = 0;
        }
    }
    switch (*(s32 *)(cam + 0x80)) {
    case 1:
        if (fabs_asm(stick_x) <= 0.99000001f) {
            *(s32 *)(cam + 0x80) = 0;
        }
        break;
    case 0:
        if (0.99000001f < fabs_asm(stick_x)) {
            if (*(void **)(cam + 0x8C) == 0 || *(s16 *)(cam + 0x84) >= 8) {
                *(s32 *)(cam + 0x80) = 1;
            } else {
                *(s16 *)(cam + 0x84) += 1;
            }
        } else {
            *(s16 *)(cam + 0x84) = 0;
        }
        break;
    }
    if (0.850000024f <= fabs_asm(raw_stick_x)) {
        if (fps_cam_target_side(cam, stick_x)) {
            *(f32 *)(cam + 0x88) = stick_x;
            *(s16 *)(cam + 0x86) = 6;
        }
    } else if (*(s16 *)(cam + 0x86) != 0) {
        if (fps_cam_target_side(cam, *(f32 *)(cam + 0x44)) == 0) {
            *(s16 *)(cam + 0x86) = 0;
        }
    }
    turn_state = *(s32 *)(cam + 0x80);
    switch (turn_state) {
    case 1: {
        f32 sign = -1.0f;
        if (0.0f < stick_x) {
            sign = 1.0f;
        }
        yaw_speed = *(f32 *)(cam + 0x48) * sign;
        target = *(u8 **)(cam + 0x8C);
        yaw_accel = *(f32 *)(cam + 0x50);
        if (target != 0) {
            yaw_accel *= 0.333000004f;
        }
        break;
    }
    case 0:
    default: {
        f32 absX = fabs_asm(stick_x);
        yaw_speed = *(f32 *)(cam + 0x4C) * stick_x;
        target = *(u8 **)(cam + 0x8C);
        yaw_accel = *(f32 *)(cam + 0x54) * absX;
        if (fabs_asm(raw_stick_x) < absX) {
            yaw_accel += yaw_accel;
        }
        break;
    }
    }
    yaw_accel *= scale;
    pitch_speed = *(f32 *)(cam + 0x68) * stick_y;
    pitch_accel = *(f32 *)(cam + 0x6C) * fabs_asm(stick_y);
    pitch_speed *= scale;
    yaw_speed *= scale;
    pitch_accel *= scale;
    if (*(f32 *)(cam + 0xB0) != 0.0f) {
        f32 lim;
        f32 damp = turn_state == 0 ? *(f32 *)(cam + 0x5C) : *(f32 *)(cam + 0x58);
        lim = yaw_speed * (1.0f - damp * *(f32 *)(cam + 0xB0));
        lim = fabs_asm(lim);
        if (lim < yaw_speed) {
            yaw_speed = lim;
        } else {
            lim = -lim;
            if (yaw_speed < lim) {
                yaw_speed = lim;
            }
        }
        lim = pitch_speed * (1.0f - *(f32 *)(cam + 0x70) * *(f32 *)(cam + 0xB0));
        lim = fabs_asm(lim);
        if (lim < pitch_speed) {
            pitch_speed = lim;
        } else {
            lim = -lim;
            if (pitch_speed < lim) {
                pitch_speed = lim;
            }
        }
    }
    if (fabs_asm(raw_stick_x) < 0.850000024f && *(s16 *)(cam + 0x86) != 0) {
        f32 ang;
        if (target == 0) {
            goto apply;
        }
        ang = angle_sub(fast_atan2(*(f32 *)(target + 0x10) - pivot->x, *(f32 *)(target + 0x14) - pivot->y), *(f32 *)(cam + 0x40));
        eased_speed = *(f32 *)(cam + 0x44);
        approach_float(&eased_speed, yaw_speed, yaw_accel);
        if (yaw_speed < eased_speed) {
            eased_speed = yaw_speed;
        } else if (eased_speed < -yaw_speed) {
            eased_speed = -yaw_speed;
        }
        if (fabs_asm(ang) < fabs_asm(eased_speed)) {
            *(s16 *)(cam + 0x86) = 0;
            yaw_speed = ang;
        }
    }
    if (*(void **)(cam + 0x8C) != 0 && *(s32 *)(cam + 0x80) != 1 && !(*(u16 *)(cam + 0xE0) & 0x20)
        && !(*(f32 *)(pad + 0x100) == 0.0f && *(f32 *)(pad + 0x104) == 0.0f && *(f32 *)(pad + 0x108) == 0.0f && *(f32 *)(pad + 0x10C) == 0.0f)) {
        f32 half = 0.5f;
        f32 dist;
        f32 d;
        f32 k;
        vec_sub_ab(&a, player_motion, cam + 0xA0);
        if (0.0800000057f < vec_length(&a)) {
            vec_set_length(&a, &a, 0.0800000057f);
        }
        dist = vec_distance(pivot, *(u8 **)(cam + 0x8C) + 0x10);
        d = -(vec3_dot(&a, cam + 0x10) / dist) * *(f32 *)(cam + 0x74) * *(f32 *)(cam + 0xB0) * half;
        if (0.0157079641f < d) {
            d = 0.0157079641f;
        } else if (d < -0.0157079641f) {
            d = -0.0157079641f;
        }
        yaw_accel += fabs_asm(d);
        k = *(f32 *)(cam + 0x78);
        yaw_speed += d;
        if (dist < D_001D7160_sda) {
            f32 t = (dist - D_001D7164_sda) / (D_001D7160_sda - D_001D7164_sda);
            if (t < 0.0f) {
                t = 0.0f;
            }
            k *= t;
        }
        {
            f32 e = vec3_dot(&a, cam + 0x20) / dist * k * *(f32 *)(cam + 0xB0) * half;
            pitch_accel += fabs_asm(e);
            pitch_speed += e;
        }
    }
apply:
    if (fabs_asm(pitch_speed) < fabs_asm(*(f32 *)(cam + 0x64))) {
        *(f32 *)(cam + 0x64) = pitch_speed;
    } else {
        approach_float((f32 *)(cam + 0x64), pitch_speed, pitch_accel);
    }
    if (fabs_asm(yaw_speed) < fabs_asm(*(f32 *)(cam + 0x44))) {
        *(f32 *)(cam + 0x44) = yaw_speed;
    } else {
        approach_float((f32 *)(cam + 0x44), yaw_speed, yaw_accel);
    }
    *(f32 *)(cam + 0x60) = angle_add(*(f32 *)(cam + 0x60), *(f32 *)(cam + 0x64));
    *(f32 *)(cam + 0x40) = angle_add(*(f32 *)(cam + 0x40), *(f32 *)(cam + 0x44));
    if (*(f32 *)(cam + 0x60) > *(f32 *)(cam + 0xB4)) {
        *(f32 *)(cam + 0x60) = *(f32 *)(cam + 0xB4);
    } else if (*(f32 *)(cam + 0x60) < *(f32 *)(cam + 0xB8)) {
        *(f32 *)(cam + 0x60) = *(f32 *)(cam + 0xB8);
    }
    dir_from_angles(cam + 0xF0, 1.0f, *(f32 *)(cam + 0x40), -*(f32 *)(cam + 0x60));
    if (*(void **)(cam + 0xE8) != 0 && !(*(u16 *)(cam + 0xE0) & 2)) {
        vec_rotate_by_matrix(cam + 0xF0, cam + 0xF0, *(void **)(cam + 0xE8));
        *(V4_00595C18 *)cam = *(V4_00595C18 *)(cam + 0xF0);
        vec3_cross(cam + 0x10, cam, *(u8 **)(cam + 0xE8) + 0x20);
        vec_set_length(cam + 0x10, cam + 0x10, 1.0f);
        vec3_cross(cam + 0x20, cam + 0x10, cam);
        vec_set_length(cam + 0x20, cam + 0x20, 1.0f);
    } else {
        *(vu0_q *)&b = 0;
        b.y = *(f32 *)(cam + 0x60);
        b.z = *(f32 *)(cam + 0x40);
        a = b;
        mat3_from_euler_vu0(cam, &a);
    }
    a = *pivot;
    b = *anchor;
    camera_boom_collide_mp(cam, &a, &b);
}
/* localdecomp:end func_L39_00595C18 */
