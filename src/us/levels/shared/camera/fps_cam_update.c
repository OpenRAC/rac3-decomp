#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_camera.h"
extern void mat3_from_euler_vu0_us(void *, void *);
extern void fps_cam_place_us(void *, void *, void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 vec_length_xy_us(void *v);
extern f32 fast_atan2_us(f32 a, f32 b);

/* localdecomp:start func_L01_00410B08 */


__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6528, 4");
__asm__(".extern D_L01_001D652C, 4");
extern f32 fps_cam_probe_radius_us;
extern f32 fps_cam_pitch_assist_full_distance_us;
extern f32 fps_cam_pitch_assist_zero_distance_us;
extern struct CameraTransform camera_transform_us[];
extern s32 camera_speed_options[][8];
extern s32 camera_invert_v_options_us[][8];
extern s32 camera_invert_h_options_us[][8];

extern f32 approach_float_us(f32 *, f32, f32);
extern f32 vec_length_us(void *);
extern f32 lerp_us(f32, f32, f32);
extern void fps_cam_find_target(struct FpsCamCamState *);
extern s32 timer_tick_short_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern s32 fps_cam_target_side(struct FpsCamCamState *, f32);
extern f32 angle_sub_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern void vec3_cross_us(void *, void *, void *);

/* Per-frame update of the first-person camera. Turns the squared right-stick input (with the
   invert options and target assist) into yaw and pitch speeds, updates the angles and look
   direction, then places the camera. time_scale is eased into a global first. */
void fps_cam_update_us(struct FpsCamCamState *o, struct FpsCamRecord *pad, vu0_v4 *pos, vu0_v4 *tgt, vu0_v4 *up, s32 idx, f32 dt) {
    f32 scale;
    f32 sx, sy;
    f32 yawIn;
    f32 yaw, pitch;
    f32 yawRate, pitchRate;
    s32 i;
    s32 mode;
    struct FpsCamTarg *targ;
    f32 tmp;
    vu0_v4 a;
    vu0_v4 b;

    approach_float_us((f32 *)o->unk_134, dt * fps_cam_probe_radius_us, 0.03333333507180214f);
    if (idx == -1) {
        i = (vec_length_us(&o->boom) != 0.0f) ? 1 : 2;
    } else {
        i = idx;
    }
    scale = (&camera_transform_us[o->camera_transform_index])->fov / DEG_TO_RAD(63.6f);
    scale *= lerp_us(0.25f, 1.25f, (f32)camera_speed_options[i][o->player] * 0.015625f);
    fps_cam_find_target(o);
    timer_tick_short_us(&o->timer);
    if (o->unk_E8 != 0 && !(o->flags & 2)) {
        vec_rotate_by_matrix_us(&o->unk_F0, &o->unk_F0, o->unk_EC);
        o->angle = fast_atan2_us(o->unk_F0.x, o->unk_F0.y);
        o->angle2 = -fast_atan2_us(vec_length_xy_us(&o->unk_F0), o->unk_F0.z);
    }
    sx = -pad->unk_100;
    sy = pad->stick_y_104;
    if (o->flags & 1) {
        if (fabs_asm(sy) < fabs_asm(pad->stick_y_10C)) {
            sy = pad->stick_y_10C;
        }
        if (fabs_asm(sx) < fabs_asm(pad->unk_108)) {
            sx = -pad->unk_108;
        }
        if (sy * sy + sx * sx < 0.25f) {
            s32 buttons = pad->buttons;
            s32 down = (buttons >> 14) & 1;
            s32 up = (buttons >> 12) & 1;
            s32 left = (buttons >> 15) & 1;
            s32 right = (buttons >> 13) & 1;
            up = down - up;
            right = left - right;
            sy = up;
            sx = right;
        }
    }
    if (camera_invert_v_options_us[i][o->player] != 0) {
        sy = -sy;
    }
    if (!(o->flags & 8) && camera_invert_h_options_us[i][o->player] != 0) {
        sx = -sx;
    }
    sx = sx * fabs_asm(sx);
    sy = sy * fabs_asm(sy);
    yawIn = sx;
    if (o->timer != 0 && fabs_asm(sx) < fabs_asm(o->stick_x)) {
        if (fps_cam_target_side(o, o->unk_44) != 0) {
            sx = o->stick_x;
        } else {
            o->timer = 0;
        }
    }
    switch (o->turn_latch) {
    case 1:
        if (fabs_asm(sx) <= 0.99000001f) {
            o->turn_latch = 0;
        }
        break;
    case 0:
        if (0.99000001f < fabs_asm(sx)) {
            if (o->targ == 0 || o->counter >= 9) {
                o->turn_latch = 1;
            } else {
                o->counter += 1;
            }
        } else {
            o->counter = 0;
        }
        break;
    }
    if (0.850000024f <= fabs_asm(yawIn)) {
        if (fps_cam_target_side(o, sx)) {
            o->stick_x = sx;
            o->timer = 7;
        }
    } else if (o->timer != 0) {
        if (fps_cam_target_side(o, o->unk_44) == 0) {
            o->timer = 0;
        }
    }
    mode = o->turn_latch;
    switch (mode) {
    case 1: {
        f32 sign = -1.0f;
        if (0.0f < sx) {
            sign = 1.0f;
        }
        yaw = o->unk_48 * sign;
        targ = o->targ;
        yawRate = o->yaw_accel;
        if (targ != 0) {
            yawRate *= 0.333000004f;
        }
        break;
    }
    case 0:
    default: {
        f32 absX = fabs_asm(sx);
        yaw = o->unk_4C * sx;
        targ = o->targ;
        yawRate = o->unk_54 * absX;
        if (fabs_asm(yawIn) < absX) {
            yawRate += yawRate;
        }
        break;
    }
    }
    yawRate *= scale;
    pitch = o->unk_68 * sy;
    pitchRate = o->unk_6C * fabs_asm(sy);
    pitch *= scale;
    yaw *= scale;
    pitchRate *= scale;
    if (o->target_weight != 0.0f) {
        f32 lim;
        f32 damp = mode == 0 ? o->unk_5C : o->unk_58;
        lim = yaw * (1.0f - damp * o->target_weight);
        lim = fabs_asm(lim);
        if (lim < yaw) {
            yaw = lim;
        } else {
            lim = -lim;
            if (yaw < lim) {
                yaw = lim;
            }
        }
        lim = pitch * (1.0f - o->unk_70 * o->target_weight);
        lim = fabs_asm(lim);
        if (lim < pitch) {
            pitch = lim;
        } else {
            lim = -lim;
            if (pitch < lim) {
                pitch = lim;
            }
        }
    }
    if (fabs_asm(yawIn) < 0.850000024f && o->timer != 0) {
        f32 ang;
        if (targ == 0) {
            goto apply;
        }
        ang = angle_sub_us(fast_atan2_us(targ->unk_10 - pos->x, targ->unk_14 - pos->y), o->angle);
        tmp = o->unk_44;
        approach_float_us(&tmp, yaw, yawRate);
        if (yaw < tmp) {
            tmp = yaw;
        } else if (tmp < -yaw) {
            tmp = -yaw;
        }
        if (fabs_asm(ang) < fabs_asm(tmp)) {
            o->timer = 0;
            yaw = ang;
        }
    }
    if (o->targ != 0 && o->turn_latch != 1 && !(o->flags & 0x20)
        && !(pad->unk_100 == 0.0f && pad->stick_y_104 == 0.0f && pad->unk_108 == 0.0f && pad->stick_y_10C == 0.0f)) {
        f32 half = 1.0f;
        f32 dist;
        f32 d;
        f32 k;
        vec_sub_ab(&a, tgt, &o->target_motion);
        if (o->flags & 0x20) {
            half = 0.5f;
        }
        if (0.13333334028720856f < vec_length_us(&a)) {
            vec_set_length_us(&a, &a, 0.13333334028720856f);
        }
        dist = vec_distance_us(pos, (u8 *)o->targ + 0x10);
        d = -(vec3_dot_us(&a, &o->unk_10) / dist) * o->unk_74 * o->target_weight * half;
        if ((DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME) < d) {
            d = DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME;
        } else if (d < -(DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME)) {
            d = -(DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
        }
        yawRate += fabs_asm(d);
        k = o->pitch_factor;
        yaw += d;
        if (dist < fps_cam_pitch_assist_full_distance_us) {
            f32 t = (dist - fps_cam_pitch_assist_zero_distance_us) / (fps_cam_pitch_assist_full_distance_us - fps_cam_pitch_assist_zero_distance_us);
            if (t < 0.0f) {
                t = 0.0f;
            }
            k *= t;
        }
        {
            f32 e = vec3_dot_us(&a, &o->unk_20) / dist * k * o->target_weight * half;
            pitchRate += fabs_asm(e);
            pitch += e;
        }
    }
apply:
    if (fabs_asm(pitch) < fabs_asm(o->pitch_goal)) {
        o->pitch_goal = pitch;
    } else {
        approach_float_us(&o->pitch_goal, pitch, pitchRate);
    }
    if (fabs_asm(yaw) < fabs_asm(o->unk_44)) {
        o->unk_44 = yaw;
    } else {
        approach_float_us(&o->unk_44, yaw, yawRate);
    }
    o->angle2 = angle_add_us(o->angle2, o->pitch_goal);
    o->angle = angle_add_us(o->angle, o->unk_44);
    if (o->angle2 > o->angle3) {
        o->angle2 = o->angle3;
    } else if (o->angle2 < o->angle22) {
        o->angle2 = o->angle22;
    }
    dir_from_angles_us(&o->unk_F0, 1.0f, o->angle, -o->angle2);
    if (o->unk_E8 != 0 && !(o->flags & 2)) {
        vec_rotate_by_matrix_us(&o->unk_F0, &o->unk_F0, o->unk_E8);
        *(vu0_v4 *)&o->cam_state = *(vu0_v4 *)&o->unk_F0;
        vec3_cross_us(&o->unk_10, o, (u8 *)o->unk_E8 + 0x20);
        vec_set_length_us(&o->unk_10, &o->unk_10, 1.0f);
        vec3_cross_us(&o->unk_20, &o->unk_10, o);
        vec_set_length_us(&o->unk_20, &o->unk_20, 1.0f);
    } else {
        *(vu0_q *)&b = 0;
        b.y = o->angle2;
        b.z = o->angle;
        a = b;
        mat3_from_euler_vu0_us(o, &a);
    }
    a = *pos;
    b = *up;
    fps_cam_place_us(o, &a, &b);
}
/* localdecomp:end func_L01_00410B08 */
