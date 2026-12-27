#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/moby.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_00595C18 */
#include "vu0.h"



__asm__(".extern D_001D7168_sda, 4");
__asm__(".extern D_001D7160_sda, 4");
__asm__(".extern D_001D7164_sda, 4");
extern f32 D_001D7168_sda;
extern f32 D_001D7160_sda;
extern f32 D_001D7164_sda;
extern struct GameCamera mp_game_cameras[];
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
extern s32 fps_cam_target_side(struct CameraBoomCollideCam *, f32);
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
void fps_cam_update_mp(struct CameraBoomCollideCam *cam, struct FpsCamRecord *pad, vu0_v4 *pivot, vu0_v4 *player_motion, vu0_v4 *anchor, s32 settings_set, f32 dt) {
    f32 scale;
    f32 stick_x, stick_y;
    f32 raw_stick_x;
    f32 yaw_speed, pitch_speed;
    f32 yaw_accel, pitch_accel;
    s32 set;
    s32 turn_state;
    struct Moby *target;
    f32 eased_speed;
    vu0_v4 a;
    vu0_v4 b;

    approach_float((f32 *)cam->unk_134, dt * D_001D7168_sda, 0.0400000028f);
    if (settings_set == -1) {
        set = (vec_length(&cam->boom) != 0.0f) ? 1 : 2;
    } else {
        set = settings_set;
    }
    scale = (&mp_game_cameras[cam->mp_game_camera_index])->fov / 1.11002934f;
    scale *= lerp(0.25f, 1.25f, (f32)net_camera_speeds[set][cam->player] * 0.015625f);
    fps_cam_find_target_mp(cam);
    timer_tick_short(&cam->timer);
    if (cam->unk_E8 != 0 && !(cam->flags & 2)) {
        vec_rotate_by_matrix(&cam->unk_F0, &cam->unk_F0, cam->unk_EC);
        cam->angle = fast_atan2(cam->unk_F0.x, cam->unk_F0.y);
        cam->angle2 = -fast_atan2(vec_length_xy(&cam->unk_F0), cam->unk_F0.z);
    }
    stick_x = -pad->unk_100;
    stick_y = pad->stick_y_104;
    if (cam->flags & 1) {
        if (fabs_asm(stick_y) < fabs_asm(pad->stick_y_10C)) {
            stick_y = pad->stick_y_10C;
        }
        if (fabs_asm(stick_x) < fabs_asm(pad->unk_108)) {
            stick_x = -pad->unk_108;
        }
        if (stick_y * stick_y + stick_x * stick_x < 0.25f) {
            s32 buttons = pad->buttons;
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
    if (net_camera_invert_y[set][cam->player] != 0) {
        stick_y = -stick_y;
    }
    if (!(cam->flags & 8) && net_camera_invert_x[set][cam->player] != 0) {
        stick_x = -stick_x;
    }
    stick_x = stick_x * fabs_asm(stick_x);
    stick_y = stick_y * fabs_asm(stick_y);
    raw_stick_x = stick_x;
    if (cam->timer != 0 && fabs_asm(stick_x) < fabs_asm(cam->stick_x)) {
        if (fps_cam_target_side(cam, cam->unk_44) != 0) {
            stick_x = cam->stick_x;
        } else {
            cam->timer = 0;
        }
    }
    switch (cam->turn_state) {
    case 1:
        if (fabs_asm(stick_x) <= 0.99000001f) {
            cam->turn_state = 0;
        }
        break;
    case 0:
        if (0.99000001f < fabs_asm(stick_x)) {
            if (cam->target == 0 || cam->counter >= 8) {
                cam->turn_state = 1;
            } else {
                cam->counter += 1;
            }
        } else {
            cam->counter = 0;
        }
        break;
    }
    if (0.850000024f <= fabs_asm(raw_stick_x)) {
        if (fps_cam_target_side(cam, stick_x)) {
            cam->stick_x = stick_x;
            cam->timer = 6;
        }
    } else if (cam->timer != 0) {
        if (fps_cam_target_side(cam, cam->unk_44) == 0) {
            cam->timer = 0;
        }
    }
    turn_state = cam->turn_state;
    switch (turn_state) {
    case 1: {
        f32 sign = -1.0f;
        if (0.0f < stick_x) {
            sign = 1.0f;
        }
        yaw_speed = cam->unk_48 * sign;
        target = cam->target;
        yaw_accel = cam->yaw_accel;
        if (target != 0) {
            yaw_accel *= 0.333000004f;
        }
        break;
    }
    case 0:
    default: {
        f32 absX = fabs_asm(stick_x);
        yaw_speed = cam->unk_4C * stick_x;
        target = cam->target;
        yaw_accel = cam->unk_54 * absX;
        if (fabs_asm(raw_stick_x) < absX) {
            yaw_accel += yaw_accel;
        }
        break;
    }
    }
    yaw_accel *= scale;
    pitch_speed = cam->unk_68 * stick_y;
    pitch_accel = cam->unk_6C * fabs_asm(stick_y);
    pitch_speed *= scale;
    yaw_speed *= scale;
    pitch_accel *= scale;
    if (cam->target_weight != 0.0f) {
        f32 lim;
        f32 damp = turn_state == 0 ? cam->unk_5C : cam->unk_58;
        lim = yaw_speed * (1.0f - damp * cam->target_weight);
        lim = fabs_asm(lim);
        if (lim < yaw_speed) {
            yaw_speed = lim;
        } else {
            lim = -lim;
            if (yaw_speed < lim) {
                yaw_speed = lim;
            }
        }
        lim = pitch_speed * (1.0f - cam->unk_70 * cam->target_weight);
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
    if (fabs_asm(raw_stick_x) < 0.850000024f && cam->timer != 0) {
        f32 ang;
        if (target == 0) {
            goto apply;
        }
        ang = angle_sub(fast_atan2(target->position.x - pivot->x, target->position.y - pivot->y), cam->angle);
        eased_speed = cam->unk_44;
        approach_float(&eased_speed, yaw_speed, yaw_accel);
        if (yaw_speed < eased_speed) {
            eased_speed = yaw_speed;
        } else if (eased_speed < -yaw_speed) {
            eased_speed = -yaw_speed;
        }
        if (fabs_asm(ang) < fabs_asm(eased_speed)) {
            cam->timer = 0;
            yaw_speed = ang;
        }
    }
    if (cam->target != 0 && cam->turn_state != 1 && !(cam->flags & 0x20)
        && !(pad->unk_100 == 0.0f && pad->stick_y_104 == 0.0f && pad->unk_108 == 0.0f && pad->stick_y_10C == 0.0f)) {
        f32 half = 0.5f;
        f32 dist;
        f32 d;
        f32 k;
        vec_sub_ab(&a, player_motion, &cam->target_motion);
        if (0.0800000057f < vec_length(&a)) {
            vec_set_length(&a, &a, 0.0800000057f);
        }
        dist = vec_distance(pivot, (u8 *)cam->target + 0x10);
        d = -(vec3_dot(&a, &cam->unk_10) / dist) * cam->unk_74 * cam->target_weight * half;
        if (0.0157079641f < d) {
            d = 0.0157079641f;
        } else if (d < -0.0157079641f) {
            d = -0.0157079641f;
        }
        yaw_accel += fabs_asm(d);
        k = cam->pitch_factor;
        yaw_speed += d;
        if (dist < D_001D7160_sda) {
            f32 t = (dist - D_001D7164_sda) / (D_001D7160_sda - D_001D7164_sda);
            if (t < 0.0f) {
                t = 0.0f;
            }
            k *= t;
        }
        {
            f32 e = vec3_dot(&a, &cam->unk_20) / dist * k * cam->target_weight * half;
            pitch_accel += fabs_asm(e);
            pitch_speed += e;
        }
    }
apply:
    if (fabs_asm(pitch_speed) < fabs_asm(cam->pitch_speed)) {
        cam->pitch_speed = pitch_speed;
    } else {
        approach_float(&cam->pitch_speed, pitch_speed, pitch_accel);
    }
    if (fabs_asm(yaw_speed) < fabs_asm(cam->unk_44)) {
        cam->unk_44 = yaw_speed;
    } else {
        approach_float(&cam->unk_44, yaw_speed, yaw_accel);
    }
    cam->angle2 = angle_add(cam->angle2, cam->pitch_speed);
    cam->angle = angle_add(cam->angle, cam->unk_44);
    if (cam->angle2 > cam->angle3) {
        cam->angle2 = cam->angle3;
    } else if (cam->angle2 < cam->angle22) {
        cam->angle2 = cam->angle22;
    }
    dir_from_angles(&cam->unk_F0, 1.0f, cam->angle, -cam->angle2);
    if (cam->unk_E8 != 0 && !(cam->flags & 2)) {
        vec_rotate_by_matrix(&cam->unk_F0, &cam->unk_F0, cam->unk_E8);
        *(vu0_v4 *)&cam->cam_state = *(vu0_v4 *)&cam->unk_F0;
        vec3_cross(&cam->unk_10, cam, (u8 *)cam->unk_E8 + 0x20);
        vec_set_length(&cam->unk_10, &cam->unk_10, 1.0f);
        vec3_cross(&cam->unk_20, &cam->unk_10, cam);
        vec_set_length(&cam->unk_20, &cam->unk_20, 1.0f);
    } else {
        *(vu0_q *)&b = 0;
        b.y = cam->angle2;
        b.z = cam->angle;
        a = b;
        mat3_from_euler_vu0(cam, &a);
    }
    a = *pivot;
    b = *anchor;
    camera_boom_collide_mp(cam, &a, &b);
}
/* localdecomp:end func_L39_00595C18 */
