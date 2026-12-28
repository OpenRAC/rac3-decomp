#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_blend_step_world.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_render.h"
#include "structs/camera_types.h"
#include "structs/collision_types.h"
#include "structs/globals_camera.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 383AA8.c's earlier functions */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern struct CameraViews camera_views[];
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();

/* localdecomp:start func_00383E48 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ u8 unk_10[0x1C0 - 0x10];
    /* 0x1C0 */ vu0_v4 unk_1C0;
    /* 0x1D0 */ u8 unk_1D0[0x380 - 0x1D0];
    /* 0x380 */ u8 unk_380[0x40];
    /* 0x3C0 */ u8 unk_3C0[0x460 - 0x3C0];
} E_00383E48;
extern E_00383E48 camera_views_00383E48[];
extern void matrix_rotation_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_00383E48(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Advances a mode 0 camera blend by one frame: eases the position from the stored start (which
   moves along with the hero) to cam's position, and interpolates the rotation towards cam's.
   Writes the result into the player's camera. Returns 1 once both progress values have reached
   1, else 0. */
s32 camera_blend_lerp(void *cam_ptr, void *blend_ptr) {
    CameraWorldBlendGoalUs *cam = cam_ptr;
    CameraBlendWorld *blend = blend_ptr;
    vu0_v4 cam_rotation;
    vu0_q matrix[4];
    f32 ease;

    if (blend->unk_10 == 1.0f && blend->unk_00 == 1.0f) {
        return 1;
    }
    ease = cosine_ease(0.0f, 1.0f, blend->unk_10);
    vec_add_ba(&blend->unk_30, &camera_views_00383E48[cam->camera_view_slot_index].unk_1C0, &blend->unk_30);
    blend->unk_40.v.x = blend->unk_30.x + (cam->unk_30 - blend->unk_30.x) * ease;
    blend->unk_40.v.y = blend->unk_30.y + (cam->unk_34 - blend->unk_30.y) * ease;
    blend->unk_40.v.z = blend->unk_30.z + (cam->unk_38 - blend->unk_30.z) * ease;
    qcopy_00383E48(&camera_views_00383E48[cam->camera_view_slot_index].unk_00, &blend->unk_40);
    matrix_rotation_to_quaternion(&cam_rotation, cam);
    ease = cosine_ease(0.0f, 1.0f, blend->unk_00);
    quat_nlerp_shortest(blend->unk_50, &blend->unk_20, &cam_rotation, ease);
    mat4_from_quat_frontbin(blend->unk_50, matrix);
    copy_matrix_rows3(camera_views_00383E48[cam->camera_view_slot_index].unk_380, matrix);
    blend->unk_10 += blend->unk_14 * 1.2f;
    if (blend->unk_10 > 1.0f) {
        blend->unk_10 = 1.0f;
    }
    blend->unk_00 += blend->unk_04 * 1.2f;
    if (blend->unk_00 > 1.0f) {
        blend->unk_00 = 1.0f;
    }
    return 0;
}
/* localdecomp:end func_00383E48 */

extern void matrix_rotation_to_quaternion();
/* localdecomp:start func_00384028 */
#include "vu0.h"
extern void vec3_cross(void *, void *, void *);
extern void front_mat3_from_quat_00384028(void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern void quaternion_from_axis_angle(f32 *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern s32 timer_tick(void *);
/* Advances a hero-relative camera blend by one frame: eases the stored yaw, pitch and distance
   towards cam's, rebuilds the camera position from them, and turns the camera axes towards
   cam's. Returns 1 if no frames remain, else 0. */
s32 camera_blend_orbit(struct CameraBlendCam *cam, struct CameraBlendOrbitRecord *blend) {
    vu0_v4 orbit, a, side, b, centre, orbit_offset, flat_offset, plane_point;
    vu0_v4 basis[3], turnedA, turnedB, full, rotation;
    f32 step_fraction, yaw_diff, angle, sign, step, dot, plane_dist;
    struct CameraBlendOrbitRecord2 *camera;
    struct CameraBlendOrbitHeroInfo *hero_info;
    if (blend->timer <= 0) return 1;
    camera = (struct CameraBlendOrbitRecord2 *)&camera_views[cam->camera_view_index];
    step_fraction = 1.0f / cosine_ease(1.0f, (f32)blend->unk_14, (f32)blend->timer * blend->unk_10);
    hero_info = (struct CameraBlendOrbitHeroInfo *)&camera->unk_10[320];
    if (camera->unk_2A2 == 2) {
        centre = camera->centre;
        a = blend->unk_20;
        b = blend->unk_30;
        vec3_cross(&side, &a, &b);
        camera_blend_orbit_setup(&orbit, &cam->centre, &centre, &a, &side, &b);
    } else {
        centre = cam->centre;
        vec_set_length((s32)&a, hero_info->unk_F0 + 0xC0, 1.0f);
        vec_set_length((s32)&b, hero_info->unk_F0 + 0xE0, 1.0f);
        orbit.z = 0.0f; orbit.x = 3.1415927f; orbit.y = 0.0f;
    }
    yaw_diff = angle_sub(orbit.x, blend->angle);
    blend->angle = ((f32 (*)(f32, f32))angle_add)(blend->angle, yaw_diff * step_fraction);
    blend->angle2 = ((f32 (*)(f32, f32))angle_add)(blend->angle2, angle_sub(orbit.y, blend->angle2) * step_fraction);
    blend->unk_08 += (orbit.z - blend->unk_08) * step_fraction;
    vec_set_length((s32)&orbit_offset, (s32)&a, blend->unk_08);
    vec_rotate_axis(&orbit_offset, &orbit_offset, &b, blend->angle);
    vec3_cross(&side, &orbit_offset, &b);
    vec_set_length((s32)&side, (s32)&side, 1.0f);
    vec_rotate_axis(&orbit_offset, &orbit_offset, &side, blend->angle2);
    vec_add_ba(&blend->unk_50, &centre, &orbit_offset);
    camera->unk_00 = blend->unk_50;
    front_mat3_from_quat_00384028(blend->quat, basis);
    plane_dist = vec3_dot(&basis[2], cam);
    vec_scale((f32 *)&plane_point, &basis[2], plane_dist);
    vec_sub_ba(&flat_offset, cam, &plane_point);
    dot = vec3_dot(&basis[0], &flat_offset);
    angle = BY_VERSION(DEG_TO_RAD(90.0f), DEG_TO_RAD(90.0f), 1.5707964f) - fast_asin(dot / vec_length(&flat_offset));
    sign = vec3_dot(&flat_offset, &basis[1]) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    if (fabs_asm(yaw_diff) > BY_VERSION(1.5707964f, 1.5707964f, DEG_TO_RAD(90.0f)) && ((yaw_diff >= 0.0f && sign < 0.0f) || (yaw_diff < 0.0f && sign >= 0.0f))) {
        if (angle < 0.0f) angle += DEG_TO_RAD(360.0f);
        else angle -= DEG_TO_RAD(360.0f);
    }
    step = angle * step_fraction;
    if (fabs_asm(step) < 0.00001f) {
        turnedA = basis[0]; turnedB = basis[1];
    } else {
        quaternion_from_axis_angle((f32 *)&full, &basis[2], step);
        quat_rotate_vec(&turnedA, &basis[0], &full);
        quat_rotate_vec(&turnedB, &basis[1], &full);
    }
    if (fabs_asm(angle) < 0.00001f) full = basis[0];
    else {
        quaternion_from_axis_angle((f32 *)&rotation, &basis[2], angle);
        quat_rotate_vec(&full, &basis[0], &rotation);
    }
    angle = 1.5707964f - fast_asin(vec3_dot(&full, cam));
#ifdef VERSION_KR
    {
        f32 way = vec3_dot(&full, &cam->unk_20) >= 0.0f ? 1.0f : -1.0f;
        angle *= way;
    }
#else
    sign = vec3_dot(&full, &cam->unk_20) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
#endif
    vec_rotate_axis(&turnedA, &turnedA, &turnedB, angle * step_fraction);
    vec_set_length((s32)(&camera->unk_380), (s32)&turnedA, 1.0f);
    vec3_cross(&camera->unk_390, &camera->unk_380, hero_info->unk_80);
    vec_set_length((s32)(&camera->unk_390), (s32)(&camera->unk_390), -1.0f);
    vec3_cross(&camera->unk_3A0, &camera->unk_390, &camera->unk_380);
    matrix_rotation_to_quaternion(&blend->unk_60, &camera->unk_380);
    matrix_rotation_to_quaternion(blend->quat, &camera->unk_380);
    timer_tick(&blend->timer);
    return 0;
}
/* localdecomp:end func_00384028 */

extern u8 camera_views_00384598[];
extern s32 camera_blend_orbit();
/* localdecomp:start func_00384598 */

typedef struct {
    /* 0x000 */ u8 pad_00[0x380];
    /* 0x380 */ vu0_q unk_380;
    /* 0x390 */ vu0_q unk_390;
    /* 0x3A0 */ vu0_q unk_3A0;
} CameraBlendStepWorldCamera;

/* Runs one frame of the player's camera blend, using the world-space step when the previous mode
   is 0 and the hero-relative step otherwise. When the blend finishes, copies cam's matrix and
   position into the player's camera and clears the blend state. */
void camera_blend_step(struct CameraBlendCam *cam) {
    extern s32 camera_blend_lerp(void *,void *);
    extern s32 camera_blend_orbit();
    u8 *blend = camera_views_00384598 + 0x2A0 + cam->camera_view_index*0x460;
    s32 finished;
    if(blend[2]==0) finished=camera_blend_lerp(cam,blend+0x10);
    else finished=camera_blend_orbit(cam,blend+0x70);
    if(finished) {
        CameraBlendStepWorldCamera *camera = camera_views_00384598 + cam->camera_view_index*0x460;
        camera->unk_380=*(vu0_q *)&cam->cam;
        camera->unk_390=*(vu0_q *)&cam->unk_10;
        camera->unk_3A0=*(vu0_q *)&cam->unk_20;
        *(vu0_q *)(camera)=*(vu0_q *)&cam->centre;
        *(s16 *)blend=0;
        blend[2]=0;
    }
}
/* localdecomp:end func_00384598 */

/* localdecomp:start func_00384640 */
#include "vu0.h"
extern f32 camera_shake_roll_frequency_degrees;
__asm__(".extern D_001D57B4, 4");
extern f32 angle_wrap_front(f32);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void front_mat3_from_quat_00384640(void *, void *);
extern void matrix_multiply(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraViewRecordUnk50;

/* Applies one of a player's camera shakes for this frame and counts its timer down; the
   amplitude fades as the timer runs out. Mode 0 moves the camera along its third axis (up), mode
   1 along its first (forward), and mode 2 rolls it about the first axis with a decaying sine.
   Camera type 6 cancels the shake. */
void camera_shake_apply(s32 player, CameraShake *shake, s32 mode) {
    vu0_v4 offset;
    vu0_v4 matrix[3];
    struct CameraViewRecord *camera = (struct CameraViewRecord *)&camera_views[player];
    f32 ratio, cube, elapsed, fade, angle;
    if ((u8 *)camera->rgb && ((CameraViewRecordUnk50 *)camera->rgb)->unk_86 == 6) {
        shake->timer = 0;
        shake->duration = 0;
    } else if (shake->timer != 0) {
        if (shake->duration < shake->timer) shake->duration = shake->timer;
        timer_tick(&shake->timer);
        ratio = (f32)shake->timer / (f32)shake->duration;
        switch (mode) {
        case 0:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&offset, (s32)(&camera->unk_3A0), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 1:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&offset, (s32)(&camera->unk_380), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 2:
            cube = ratio * ratio * ratio;
            elapsed = (f32)(shake->duration - shake->timer) / 50.33333206176758f;
            fade = elapsed * 6.0f;
            angle = camera_shake_roll_frequency_degrees * 0.01745329238474369f;
            if (fade > 1.0f) fade = 1.0f;
            shake->value = shake->strength * fast_sin(angle_wrap_front(elapsed * angle - angle * 8.0f)) * cube * fade;
            quaternion_from_axis_sine(&offset, &camera->unk_380, shake->value);
            front_mat3_from_quat_00384640(&offset, matrix);
            matrix_multiply(&camera->unk_380, matrix, &camera->unk_380);
            break;
        }
    } else {
        shake->duration = 0;
    }
}
/* localdecomp:end func_00384640 */
