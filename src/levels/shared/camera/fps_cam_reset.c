#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/camera/fps_cam_reset.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/pad.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00412FE0 */
#include "vu0.h"

extern void mat3_from_euler_vu0(void *, void *);
extern void fps_cam_place(void *, void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);

/* Resets the first-person camera to the eye position and angles given: clears its speeds and
   target, places the camera and clamps the pitch to its limits. */
void fps_cam_reset(void *camera, void *eye, f32 yaw, f32 pitch) {
    struct FpsCamResetCamState *cam_state = camera;
    vu0_v4 angles;
    vu0_v4 eye_copy;
    vu0_v4 pivot;
    f32 new_pitch;

    *(vu0_q *)&angles = 0;
    cam_state->unk_44 = 0;
    qzero(&cam_state->unk_A0);
    cam_state->unk_64 = 0;
    cam_state->unk_80 = 0;
    cam_state->unk_8C = 0;
    cam_state->unk_B0 = 0;
    cam_state->yaw = yaw;
    cam_state->pitch = pitch;
    angles.y = pitch;
    angles.z = yaw;
    mat3_from_euler_vu0(cam_state, &angles);
    cam_state->unk_30 = *(vu0_v4 *)eye;
    cam_state->unk_140 = *(vu0_v4 *)eye;
    eye_copy = *(vu0_v4 *)eye;
    pivot = eye_copy;
    fps_cam_place(cam_state, &eye_copy, &pivot);
    new_pitch = cam_state->pitch;
    if (cam_state->pitch2 < new_pitch) {
        cam_state->pitch = cam_state->pitch2;
    } else if (new_pitch < cam_state->pitch22) {
        cam_state->pitch = cam_state->pitch22;
    }
    dir_from_angles(cam_state->unk_F0, 1.0f, cam_state->yaw, -cam_state->pitch);
}
/* localdecomp:end func_L01_00412FE0 */

/* localdecomp:start func_L01_004130C0 */
/*
 * Clears flag 2, so the camera's look direction is again taken through its frame matrix, if it has
 * one.
 */
void fps_cam_frame_matrix_on(struct CameraBoomCollideCam *cam_state) {
    cam_state->flags &= ~2;
}
/* localdecomp:end func_L01_004130C0 */

/* localdecomp:start func_L01_004130D0 */
extern f32 vec_length_xy(void *v);
extern f32 fast_atan2(f32 a, f32 b);

/*
 * Sets flag 2 (the camera stops using its frame matrix) and, if it was clear, takes the yaw and
 * pitch from the current look direction so the view does not jump.
 */
void fps_cam_frame_matrix_off(struct FpsCamFrameCamState *cam_state)
{
    if (!(cam_state->unk_E0 & 2)) {
        cam_state->unk_E0 |= 2;
        cam_state->unk_60 = -fast_atan2(vec_length_xy(&cam_state->unk_F0), cam_state->unk_F0.z);
        cam_state->angle = fast_atan2(cam_state->unk_F0.x, cam_state->unk_F0.y);
    }
}
/* localdecomp:end func_L01_004130D0 */

/* localdecomp:start func_L01_00413138 */


__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6528, 4");
__asm__(".extern D_L01_001D652C, 4");
extern f32 fps_cam_probe_radius;
extern f32 fps_cam_pitch_assist_full_distance;
extern f32 fps_cam_pitch_assist_zero_distance;
extern struct CameraTransform camera_transform[];
extern s32 camera_speed_options[][8];
extern s32 camera_invert_v_options[][8];
extern s32 camera_invert_h_options[][8];

extern f32 approach_float(f32 *, f32, f32);
extern f32 vec_length(void *);
extern f32 lerp(f32, f32, f32);
extern void fps_cam_find_target(struct FpsCamCamState *);
extern s32 timer_tick_short(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern s32 fps_cam_target_side(struct FpsCamTargetCamState *, f32);
extern f32 angle_sub(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 angle_add(f32, f32);
extern void vec3_cross(void *, void *, void *);

/* Per-frame update of the first-person camera. Turns the squared right-stick input (with the
   invert options and target assist) into yaw and pitch speeds, updates the angles and look
   direction, then places the camera. time_scale is eased into a global first. */
void fps_cam_update(struct CameraBoomCollideCam *cam_state, struct Pad *pad, vu0_v4 *eye, vu0_v4 *velocity, vu0_v4 *up, s32 setting, f32 time_scale) {
    f32 turn_scale;
    f32 stick_x, stick_y;
    f32 raw_stick_x;
    f32 yaw_goal, pitch_goal;
    f32 yaw_accel, pitch_accel;
    s32 profile;
    s32 turn_latch;
    struct Moby *target;
    f32 next_yaw_speed;
    vu0_v4 a;
    vu0_v4 b;

    approach_float((f32 *)(&cam_state->unk_134[0]), time_scale * fps_cam_probe_radius, 0.0400000028f);
    if (setting == -1) {
        profile = (vec_length(&cam_state->boom) != 0.0f) ? 1 : 2;
    } else {
        profile = setting;
    }
    turn_scale = (&camera_transform[cam_state->mp_game_camera_index])->fov / 1.11002934f;
    turn_scale *= lerp(0.25f, 1.25f, (f32)camera_speed_options[profile][cam_state->player] * 0.015625f);
    fps_cam_find_target(cam_state);
    timer_tick_short(&cam_state->timer);
    if (cam_state->unk_E8 != 0 && !(cam_state->flags & 2)) {
        vec_rotate_by_matrix(&cam_state->unk_F0, &cam_state->unk_F0, cam_state->unk_EC);
        cam_state->angle = fast_atan2(cam_state->unk_F0.x, cam_state->unk_F0.y);
        cam_state->angle2 = -fast_atan2(vec_length_xy(&cam_state->unk_F0), cam_state->unk_F0.z);
    }
    stick_x = -pad->rx;
    stick_y = pad->ry;
    if (cam_state->flags & 1) {
        if (fabs_asm(stick_y) < fabs_asm(pad->ly)) {
            stick_y = pad->ly;
        }
        if (fabs_asm(stick_x) < fabs_asm(pad->lx)) {
            stick_x = -pad->lx;
        }
        if (stick_y * stick_y + stick_x * stick_x < 0.25f) {
            s32 buttons = pad->raw_held;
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
    if (camera_invert_v_options[profile][cam_state->player] != 0) {
        stick_y = -stick_y;
    }
    if (!(cam_state->flags & 8) && camera_invert_h_options[profile][cam_state->player] != 0) {
        stick_x = -stick_x;
    }
    stick_x = stick_x * fabs_asm(stick_x);
    stick_y = stick_y * fabs_asm(stick_y);
    raw_stick_x = stick_x;
    if (cam_state->timer != 0 && fabs_asm(stick_x) < fabs_asm(cam_state->stick_x)) {
        if (fps_cam_target_side(cam_state, cam_state->unk_44) != 0) {
            stick_x = cam_state->stick_x;
        } else {
            cam_state->timer = 0;
        }
    }
    switch (cam_state->turn_state) {
    case 1:
        if (fabs_asm(stick_x) <= 0.99000001f) {
            cam_state->turn_state = 0;
        }
        break;
    case 0:
        if (0.99000001f < fabs_asm(stick_x)) {
            if (cam_state->target == 0 || cam_state->counter >= 8) {
                cam_state->turn_state = 1;
            } else {
                cam_state->counter += 1;
            }
        } else {
            cam_state->counter = 0;
        }
        break;
    }
    if (0.850000024f <= fabs_asm(raw_stick_x)) {
        if (fps_cam_target_side(cam_state, stick_x)) {
            cam_state->stick_x = stick_x;
            cam_state->timer = 6;
        }
    } else if (cam_state->timer != 0) {
        if (fps_cam_target_side(cam_state, cam_state->unk_44) == 0) {
            cam_state->timer = 0;
        }
    }
    turn_latch = cam_state->turn_state;
    switch (turn_latch) {
    case 1: {
        f32 sign = -1.0f;
        if (0.0f < stick_x) {
            sign = 1.0f;
        }
        yaw_goal = cam_state->unk_48 * sign;
        target = cam_state->target;
        yaw_accel = cam_state->yaw_accel;
        if (target != 0) {
            yaw_accel *= 0.333000004f;
        }
        break;
    }
    case 0:
    default: {
        f32 absX = fabs_asm(stick_x);
        yaw_goal = cam_state->unk_4C * stick_x;
        target = cam_state->target;
        yaw_accel = cam_state->unk_54 * absX;
        if (fabs_asm(raw_stick_x) < absX) {
            yaw_accel += yaw_accel;
        }
        break;
    }
    }
    yaw_accel *= turn_scale;
    pitch_goal = cam_state->unk_68 * stick_y;
    pitch_accel = cam_state->unk_6C * fabs_asm(stick_y);
    pitch_goal *= turn_scale;
    yaw_goal *= turn_scale;
    pitch_accel *= turn_scale;
    if (cam_state->target_weight != 0.0f) {
        f32 limit;
        f32 damp = turn_latch == 0 ? cam_state->unk_5C : cam_state->unk_58;
        limit = yaw_goal * (1.0f - damp * cam_state->target_weight);
        limit = fabs_asm(limit);
        if (limit < yaw_goal) {
            yaw_goal = limit;
        } else {
            limit = -limit;
            if (yaw_goal < limit) {
                yaw_goal = limit;
            }
        }
        limit = pitch_goal * (1.0f - cam_state->unk_70 * cam_state->target_weight);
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
    if (fabs_asm(raw_stick_x) < 0.850000024f && cam_state->timer != 0) {
        f32 angle_to_target;
        if (target == 0) {
            goto apply;
        }
        angle_to_target = angle_sub(fast_atan2(target->position.x - eye->x, target->position.y - eye->y), cam_state->angle);
        next_yaw_speed = cam_state->unk_44;
        approach_float(&next_yaw_speed, yaw_goal, yaw_accel);
        if (yaw_goal < next_yaw_speed) {
            next_yaw_speed = yaw_goal;
        } else if (next_yaw_speed < -yaw_goal) {
            next_yaw_speed = -yaw_goal;
        }
        if (fabs_asm(angle_to_target) < fabs_asm(next_yaw_speed)) {
            cam_state->timer = 0;
            yaw_goal = angle_to_target;
        }
    }
    if (cam_state->target != 0 && cam_state->turn_state != 1 && !(cam_state->flags & 0x20)
        && !(pad->rx == 0.0f && pad->ry == 0.0f && pad->lx == 0.0f && pad->ly == 0.0f)) {
        f32 assist_scale = 1.0f;
        f32 target_distance;
        f32 yaw_assist;
        f32 pitch_factor;
        vec_sub_ab(&a, velocity, &cam_state->target_motion);
        if (cam_state->flags & 0x20) {
            assist_scale = 0.5f;
        }
        if (0.160000011f < vec_length(&a)) {
            vec_set_length(&a, &a, 0.160000011f);
        }
        target_distance = vec_distance(eye, ((u8 *)cam_state->target) + 0x10);
        yaw_assist = -(vec3_dot(&a, &cam_state->unk_10) / target_distance) * cam_state->unk_74 * cam_state->target_weight * assist_scale;
        if (0.0314159282f < yaw_assist) {
            yaw_assist = 0.0314159282f;
        } else if (yaw_assist < -0.0314159282f) {
            yaw_assist = -0.0314159282f;
        }
        yaw_accel += fabs_asm(yaw_assist);
        pitch_factor = cam_state->pitch_factor;
        yaw_goal += yaw_assist;
        if (target_distance < fps_cam_pitch_assist_full_distance) {
            f32 t = (target_distance - fps_cam_pitch_assist_zero_distance) / (fps_cam_pitch_assist_full_distance - fps_cam_pitch_assist_zero_distance);
            if (t < 0.0f) {
                t = 0.0f;
            }
            pitch_factor *= t;
        }
        {
            f32 pitch_assist = vec3_dot(&a, &cam_state->unk_20) / target_distance * pitch_factor * cam_state->target_weight * assist_scale;
            pitch_accel += fabs_asm(pitch_assist);
            pitch_goal += pitch_assist;
        }
    }
apply:
    if (fabs_asm(pitch_goal) < fabs_asm(cam_state->pitch_speed)) {
        cam_state->pitch_speed = pitch_goal;
    } else {
        approach_float((&cam_state->pitch_speed), pitch_goal, pitch_accel);
    }
    if (fabs_asm(yaw_goal) < fabs_asm(cam_state->unk_44)) {
        cam_state->unk_44 = yaw_goal;
    } else {
        approach_float((&cam_state->unk_44), yaw_goal, yaw_accel);
    }
    cam_state->angle2 = angle_add(cam_state->angle2, cam_state->pitch_speed);
    cam_state->angle = angle_add(cam_state->angle, cam_state->unk_44);
    if (cam_state->angle2 > cam_state->angle3) {
        cam_state->angle2 = cam_state->angle3;
    } else if (cam_state->angle2 < cam_state->angle22) {
        cam_state->angle2 = cam_state->angle22;
    }
    dir_from_angles(&cam_state->unk_F0, 1.0f, cam_state->angle, -cam_state->angle2);
    if (cam_state->unk_E8 != 0 && !(cam_state->flags & 2)) {
        vec_rotate_by_matrix(&cam_state->unk_F0, &cam_state->unk_F0, cam_state->unk_E8);
        *(vu0_v4 *)cam_state = cam_state->unk_F0;
        vec3_cross(&cam_state->unk_10, cam_state, ((u8 *)cam_state->unk_E8) + 0x20);
        vec_set_length(&cam_state->unk_10, &cam_state->unk_10, 1.0f);
        vec3_cross(&cam_state->unk_20, &cam_state->unk_10, cam_state);
        vec_set_length(&cam_state->unk_20, &cam_state->unk_20, 1.0f);
    } else {
        *(vu0_q *)&b = 0;
        b.y = cam_state->angle2;
        b.z = cam_state->angle;
        a = b;
        mat3_from_euler_vu0(cam_state, &a);
    }
    a = *eye;
    b = *up;
    fps_cam_place(cam_state, &a, &b);
}
/* localdecomp:end func_L01_00413138 */

/* localdecomp:start func_L01_00413AE0 */
extern f32 angle_sub(f32 a, f32 b);
/* Returns 1 if the camera has a target and it lies on the side that the turn value points to,
   else 0. */
s32 fps_cam_target_side(struct FpsCamTargetCamState *cam_state, f32 turn) {
    struct Moby *target;
    target = cam_state->target;
    if (target != 0) {
        return turn * angle_sub(fast_atan2(target->position.x - cam_state->unk_30, target->position.y - cam_state->unk_34), cam_state->angle) > 0.0f;
    }
    return 0;
}
/* localdecomp:end func_L01_00413AE0 */

/* localdecomp:start func_L01_00413B68 */
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern f32 fps_cam_end_sphere_radius;
__asm__(".extern D_L01_001D6530, 4");
__asm__(".extern D_L01_001D6534, 4");
extern struct CollResult coll_result;

/* Places the first-person camera for the given eye and pivot: pulls the eye in where the sweep
   from the pivot hits something and, if the camera has an offset, puts it that far back,
   shortening the distance smoothly around obstacles. */
void fps_cam_place(void *camera, void *eye, void *pivot) {
    struct CameraBoomCollideCam *cam_state = camera;
    vu0_v4 eye_pos;
    vu0_v4 pivot_pos;
    vu0_v4 pivot_to_eye;
    vu0_v4 eye_start;
    vu0_v4 v40;
    vu0_v4 back_point;
    vu0_v4 hit_point;
    vu0_v4 basis[3];
    f32 pivot_distance_sq;
    f32 back_distance;
    f32 hit_fraction;
    vu0_v4 *eye_pos_ptr = &eye_pos;
    vu0_v4 *pivot_pos_ptr = &pivot_pos;

    eye_pos = *(vu0_v4 *)eye;
    pivot_pos = *(vu0_v4 *)pivot;
    eye_start = eye_pos;
    vec_sub_ab(&pivot_to_eye, &eye_pos, &pivot_pos);
    pivot_distance_sq = vec3_dot(&pivot_to_eye, &pivot_to_eye);
    back_distance = vec_length(&cam_state->boom);
    if (fabs_asm(pivot_distance_sq) > 0.01f) {
        hit_fraction = coll_sphere_cast(pivot_pos_ptr, &eye_pos, 0x84, fps_cam_probe_radius, cam_state->skip_moby);
        if (hit_fraction < 1.0f) {
            if (coll_result.moby == 0 || hit_fraction > 0.0f) {
                eye_pos = coll_result.corrected;
            }
        }
    }
    if (back_distance == 0.0f) {
        cam_state->pos = *eye_pos_ptr;
        return;
    }
    if (cam_state->flags & 4) {
        cam_state->flags &= ~4;
        approach_eased((&cam_state->boom_length), &cam_state->vel_x, 0.0f, 0.032f, 0.064f, 1.6000001f);
    } else {
        vec_rotate_by_matrix(&back_point, &cam_state->boom, cam_state);
        vec_set_length(&back_point, &back_point, back_distance + 0.5f);
        vec_add_ab(&back_point, &back_point, &eye_start);
        if (coll_line(eye_pos_ptr, &back_point, 4, cam_state->skip_moby, 0) != 0) {
            *(vu0_q *)&hit_point = *(vu0_q *)&coll_result.pos;
            if (coll_result.moby != 0 && coll_result.moby->oclass != 0xD54 && ball_damage(&cam_state->pos, 0, 0.51f, cam_state->skip_moby, 0) != 0) {
                back_distance = vec_distance(&eye_start, &hit_point) - 0.5f;
            } else if (coll_line(eye_pos_ptr, &back_point, 2, cam_state->skip_moby, 0) != 0) {
                back_distance = vec_distance(&eye_start, &coll_result.pos) - 0.5f;
            }
            if (back_distance < 0.0f) {
                cam_state->pos = *eye_pos_ptr;
                return;
            }
        }
        if (back_distance < cam_state->boom_length) {
            cam_state->boom_length = back_distance;
            cam_state->vel_x = 0.0f;
        } else if (back_distance > cam_state->boom_length) {
            if (cam_state->vel_x < 0.0f) {
                cam_state->vel_x = 0.0f;
            }
            approach_eased((&cam_state->boom_length), &cam_state->vel_x, back_distance, 0.008f, 0.008f, 0.40000004f);
        }
    }
    vec_rotate_by_matrix(&cam_state->pos, &cam_state->boom, cam_state);
    vec_set_length(&v40, &cam_state->pos, cam_state->boom_length - 1.0f);
    vec_set_length(&cam_state->pos, &cam_state->pos, cam_state->boom_length);
    vec_add_ba(&cam_state->pos, &cam_state->pos, &eye_start);
    vec_add_ba(&v40, &v40, eye_pos_ptr);
    if (coll_sphere_cast(&v40, &cam_state->pos, 0x104, fps_cam_end_sphere_radius, cam_state->skip_moby) < 1.0f) {
        *(vu0_q *)&cam_state->pos = *(vu0_q *)&coll_result.corrected;
    }
    mat3_from_euler_vu0(basis, &cam_state->unk_D0[0]);
    matrix_multiply(cam_state, cam_state, basis);
}
/* localdecomp:end func_L01_00413B68 */

/* localdecomp:start func_L01_00413F48 */
#include "vu0.h"
extern struct CollResult coll_result_00413F48;
extern vu0_q coll_hit_point_l01;
extern u8 *target_mobys[];
extern struct CameraTransform camera_transform_00413F48[];
extern f32 fast_cos(f32);
extern f32 *moby_damage_record(struct Moby *);
extern void vec_scale(void *, void *, f32);
extern s32 moby_is_class_500_to_540(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} FpsCamCamStateTarg;


/*
 * Picks the camera's aim-assist target and its weight: the category-5 moby that a ray along the
 * view hits, otherwise the cheapest visible one within range and inside the view cone. A callback,
 * if set, replaces all of this.
 */
void fps_cam_find_target(struct FpsCamCamState *cam_state) {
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
    struct CameraTransform *tab;
    struct Moby *moby;
    s32 count;
    s32 i;
    f32 min_dot;
    f32 best_cost;
    f32 distance;
    f32 cost;
    f32 weight;
    f32 dot;
    void (*custom_finder)(u8 *) = (*(void (**)(u8 *))&cam_state->custom_finder);

    if (custom_finder != 0) {
        custom_finder(cam_state);
        return;
    }
    previous_target = cam_state->targ;
    cam_state->targ = 0;
    cam_state->target_weight = 0;
    vec_set_length(&aim_end, cam_state, cam_state->range);
    vec_add_ab(&aim_end, &aim_end, &cam_state->pos);
    if (coll_line(&cam_state->pos, &aim_end, 0, cam_state->owner, 0) != 0) {
        struct Moby *p = coll_result_00413F48.moby;
        if (p != 0 && p->pclass != 0 && p->pclass->kind == 5) {
            s32 class_id = p->oclass;
            if (class_id != 0x19C0 && class_id != 0x1AE6) {
                cam_state->targ = p;
                cam_state->target_weight = 1.0f;
            }
        }
        *(vu0_q *)&cam_state->aim_end = coll_hit_point_l01;
    } else {
        cam_state->aim_end = aim_end;
    }
    if (cam_state->targ == 0) {
        count = 0;
        best_cost = 37000000.0f;
        tab = &camera_transform_00413F48[cam_state->camera_transform_index];
#ifdef VERSION_KR
        {
            f32 zoom = tab->fov / DEG_TO_RAD(63.6f);
            min_dot = fast_cos(cam_state->assist_angle * zoom);
        }
#else
        min_dot = fast_cos(cam_state->assist_angle * (tab->fov / DEG_TO_RAD(63.6f)));
#endif
        moby = target_mobys[0];
        if (moby != 0) {
            moby_index = 0;
            pt = &point;
            vp = candidate_points;
            do {
                if (moby->in_view != 0 && moby->pclass != 0 && moby->pclass->kind == 5 &&
                    moby->collision != 0 && moby != cam_state->owner && moby->oclass != 0x19C0 &&
                    moby->oclass != 0x1AE6) {
                    struct DamageRecord *r = moby_damage_record(moby);
                    if (r != 0) {
                        *(vu0_q *)&offset = 0;
                        offset.z = r->aim_height;
                        point = offset;
                        vec_rotate_by_matrix(pt, pt, moby->matrix);
                        vec_add_ab(&point, &point, &moby->position);
                        vec_sub_ab(&offset, &point, &cam_state->pos);
                        distance = vec_length(&offset);
                        if (cam_state->range < distance) {
                        } else {
                            vec_scale(&offset, &offset, 1.0f / distance);
                            dot = vec3_dot(&offset, cam_state);
                            if (dot < min_dot) {
                            } else {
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
            if (coll_line(&cam_state->pos, &candidate_points[i], 0, cam_state->owner, 0) == 0 ||
                coll_result_00413F48.moby == candidates[i]) {
                cam_state->targ = candidates[i];
                cam_state->target_weight = candidate_weights[i];
                break;
            }
        }
    }
    if (cam_state->targ != 0) {
        if (cam_state->targ == previous_target) {
            vec_sub_ab(&cam_state->target_motion, (u8 *)cam_state->targ + 0x10, &cam_state->target_last_pos);
        }
        *(vu0_q *)&cam_state->target_last_pos = ((FpsCamCamStateTarg *)cam_state->targ)->unk_10;
    } else {
        qzero(&cam_state->target_motion);
    }
}
/* localdecomp:end func_L01_00413F48 */

LINKER_REMNANT("asm/levels", func_L01_00414360);
