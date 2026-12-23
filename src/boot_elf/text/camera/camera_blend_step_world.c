#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/camera_blend_step_world.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 383AA8.c's earlier functions */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_views[];
extern void (*camera_view_callbacks[2])(s32);
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
typedef int u128_t __attribute__((mode(TI)));
extern u8 camera_blend_states[];

/* localdecomp:start func_00383E48 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00383E48;
typedef union { u128_t q; struct { f32 x, y, z, w; } v; } U_00383E48;
typedef struct {
    f32 f0, f4; u8 p8[8]; f32 f10, f14; u8 p18[8];
    V_00383E48 v20; V_00383E48 v30; U_00383E48 u40; u8 m50[0x40];
} CameraBlendWorld;
typedef struct { u8 p0[0x30]; f32 f30, f34, f38; u8 p3C[0x94 - 0x3C]; s32 f94; } O_00383E48;
typedef struct { u128_t q0; u8 p10[0x1C0 - 0x10]; V_00383E48 v1C0; u8 p1D0[0x380 - 0x1D0]; u8 m380[0x40]; u8 p3C0[0x460 - 0x3C0]; } E_00383E48;
extern E_00383E48 camera_views_00383E48[];
extern void matrix_rotation_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void quat_nlerp_shortest_00383E48(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin_00383E48(void *, void *);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_00383E48(void *d, void *s) {
    *(u128_t *)d = *(u128_t *)s;
}

/* Advances a mode 0 camera blend by one frame: eases the position from the stored start (which
   moves along with the hero) to cam's position, and interpolates the rotation towards cam's.
   Writes the result into the player's camera. Returns 1 once both progress values have reached
   1, else 0. */
s32 camera_blend_lerp(void *cam_ptr, void *blend_ptr) {
    O_00383E48 *cam = cam_ptr;
    CameraBlendWorld *blend = blend_ptr;
    V_00383E48 cam_rotation;
    u128_t matrix[4];
    f32 ease;

    if (blend->f10 == 1.0f && blend->f0 == 1.0f) {
        return 1;
    }
    ease = cosine_ease(0.0f, 1.0f, blend->f10);
    vec_add_ba(&blend->v30, &camera_views_00383E48[cam->f94].v1C0, &blend->v30);
    blend->u40.v.x = blend->v30.x + (cam->f30 - blend->v30.x) * ease;
    blend->u40.v.y = blend->v30.y + (cam->f34 - blend->v30.y) * ease;
    blend->u40.v.z = blend->v30.z + (cam->f38 - blend->v30.z) * ease;
    qcopy_00383E48(&camera_views_00383E48[cam->f94].q0, &blend->u40);
    matrix_rotation_to_quaternion(&cam_rotation, cam);
    ease = cosine_ease(0.0f, 1.0f, blend->f0);
    quat_nlerp_shortest_00383E48(blend->m50, &blend->v20, &cam_rotation, ease);
    mat4_from_quat_frontbin_00383E48(blend->m50, matrix);
    copy_matrix_rows3(camera_views_00383E48[cam->f94].m380, matrix);
    blend->f10 += blend->f14 * 1.2f;
    if (blend->f10 > 1.0f) {
        blend->f10 = 1.0f;
    }
    blend->f0 += blend->f4 * 1.2f;
    if (blend->f0 > 1.0f) {
        blend->f0 = 1.0f;
    }
    return 0;
}
/* localdecomp:end func_00383E48 */

typedef struct { f32 f0, f4, f8, fC, f10, f14, f18, f1C; } A_37F588;
typedef struct { s32 p0[3]; s32 fC; f32 f10; s32 f14; } CameraBlendHeroRelative;
typedef struct {
    s16 f0; u8 b2; u8 b3; u8 p4[0xC]; A_37F588 a; u128_t q30; u128_t q40; u128_t q50; u128_t q60; CameraBlendHeroRelative r;
} CameraBlendState;
extern u8 camera_views_00383C18[];
extern void matrix_rotation_to_quaternion();
typedef int Q_37F7A8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F7A8;
typedef struct { f32 f0, f4; u8 p8[8]; f32 f10, f14; u8 p18[8]; V_37F7A8 v20; V_37F7A8 v30; u128_t q40; u8 m50[0x40]; } B_37F7A8;
typedef struct { u8 p0[0x30]; f32 f30, f34, f38; u8 p3C[0x94 - 0x3C]; s32 f94; } O_37F7A8;
typedef struct { u128_t q0; u8 p10[0x1C0 - 0x10]; V_37F7A8 v1C0; u8 p1D0[0x380 - 0x1D0]; u8 m380[0x40]; u8 p3C0[0x460 - 0x3C0]; } E_37F7A8;
extern E_37F7A8 camera_views_00383E38[];
extern void matrix_rotation_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern void quat_nlerp_shortest_00383E38(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin_00383E38(void *, void *);
extern f32 cosine_ease(f32, f32, f32);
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
s32 camera_blend_orbit(u8 *cam, u8 *blend) {
    vu0_v4 orbit, a, side, b, centre, orbit_offset, flat_offset, plane_point;
    vu0_v4 basis[3], turnedA, turnedB, full, rotation;
    f32 step_fraction, yaw_diff, angle, sign, step, dot, plane_dist;
    u8 *camera, *hero_info;
    if (*(s32 *)(blend + 0xC) <= 0) return 1;
    camera = (u8 *)&camera_views[*(s32 *)(cam + 0x94)];
    step_fraction = 1.0f / cosine_ease(1.0f, (f32)*(s32 *)(blend + 0x14), (f32)*(s32 *)(blend + 0xC) * *(f32 *)(blend + 0x10));
    hero_info = camera + 0x150;
    if (camera[0x2A2] == 2) {
        centre = *(vu0_v4 *)(camera + 0x190);
        a = *(vu0_v4 *)(blend + 0x20);
        b = *(vu0_v4 *)(blend + 0x30);
        vec3_cross(&side, &a, &b);
        camera_blend_orbit_setup(&orbit, cam + 0x30, &centre, &a, &side, &b);
    } else {
        centre = *(vu0_v4 *)(cam + 0x30);
        vec_set_length((s32)&a, *(s32 *)(hero_info + 0xF0) + 0xC0, 1.0f);
        vec_set_length((s32)&b, *(s32 *)(hero_info + 0xF0) + 0xE0, 1.0f);
        orbit.z = 0.0f; orbit.x = 3.1415927f; orbit.y = 0.0f;
    }
    yaw_diff = angle_sub(orbit.x, *(f32 *)blend);
    *(f32 *)blend = ((f32 (*)(f32, f32))angle_add)(*(f32 *)blend, yaw_diff * step_fraction);
    *(f32 *)(blend + 4) = ((f32 (*)(f32, f32))angle_add)(*(f32 *)(blend + 4), angle_sub(orbit.y, *(f32 *)(blend + 4)) * step_fraction);
    *(f32 *)(blend + 8) += (orbit.z - *(f32 *)(blend + 8)) * step_fraction;
    vec_set_length((s32)&orbit_offset, (s32)&a, *(f32 *)(blend + 8));
    vec_rotate_axis(&orbit_offset, &orbit_offset, &b, *(f32 *)blend);
    vec3_cross(&side, &orbit_offset, &b);
    vec_set_length((s32)&side, (s32)&side, 1.0f);
    vec_rotate_axis(&orbit_offset, &orbit_offset, &side, *(f32 *)(blend + 4));
    vec_add_ba(blend + 0x50, &centre, &orbit_offset);
    *(vu0_v4 *)camera = *(vu0_v4 *)(blend + 0x50);
    front_mat3_from_quat_00384028(blend + 0x40, basis);
    plane_dist = vec3_dot(&basis[2], cam);
    vec_scale((f32 *)&plane_point, &basis[2], plane_dist);
    vec_sub_ba(&flat_offset, cam, &plane_point);
    dot = vec3_dot(&basis[0], &flat_offset);
    angle = 1.5707964f - fast_asin(dot / vec_length(&flat_offset));
    sign = vec3_dot(&flat_offset, &basis[1]) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    if (fabs_asm(yaw_diff) > 1.5707964f && ((yaw_diff >= 0.0f && sign < 0.0f) || (yaw_diff < 0.0f && sign >= 0.0f))) {
        if (angle < 0.0f) angle += 6.2831855f;
        else angle -= 6.2831855f;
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
    sign = vec3_dot(&full, cam + 0x20) >= 0.0f ? 1.0f : -1.0f;
    angle *= sign;
    vec_rotate_axis(&turnedA, &turnedA, &turnedB, angle * step_fraction);
    vec_set_length((s32)(camera + 0x380), (s32)&turnedA, 1.0f);
    vec3_cross(camera + 0x390, camera + 0x380, hero_info + 0x80);
    vec_set_length((s32)(camera + 0x390), (s32)(camera + 0x390), -1.0f);
    vec3_cross(camera + 0x3A0, camera + 0x390, camera + 0x380);
    matrix_rotation_to_quaternion(blend + 0x60, camera + 0x380);
    matrix_rotation_to_quaternion(blend + 0x40, camera + 0x380);
    timer_tick(blend + 0xC);
    return 0;
}
/* localdecomp:end func_00384028 */

extern u8 camera_blend_states[];
extern u8 camera_views_00384598[];
extern s32 camera_blend_orbit();
/* localdecomp:start func_00384598 */
typedef int Q_00384598 __attribute__((mode(TI)));
extern u8 camera_blend_states[];
extern u8 camera_views_00384598[];
/* Runs one frame of the player's camera blend, using the world-space step when the previous mode
   is 0 and the hero-relative step otherwise. When the blend finishes, copies cam's matrix and
   position into the player's camera and clears the blend state. */
void camera_blend_step(u8 *cam) {
    extern s32 camera_blend_lerp(void *,void *);
    extern s32 camera_blend_orbit();
    u8 *blend = camera_views_00384598 + 0x2A0 + *(s32 *)(cam+0x94)*0x460;
    s32 finished;
    if(blend[2]==0) finished=camera_blend_lerp(cam,blend+0x10);
    else finished=camera_blend_orbit(cam,blend+0x70);
    if(finished) {
        u8 *camera = camera_views_00384598 + *(s32 *)(cam+0x94)*0x460;
        *(Q_00384598 *)(camera+0x380)=*(Q_00384598 *)(cam+0);
        *(Q_00384598 *)(camera+0x390)=*(Q_00384598 *)(cam+0x10);
        *(Q_00384598 *)(camera+0x3A0)=*(Q_00384598 *)(cam+0x20);
        *(Q_00384598 *)(camera)=*(Q_00384598 *)(cam+0x30);
        *(s16 *)blend=0;
        blend[2]=0;
    }
}
/* localdecomp:end func_00384598 */

/* localdecomp:start func_00384640 */
#include "vu0.h"
typedef struct { f32 strength, value; s32 timer, duration; } CameraShake;
extern f32 camera_shake_roll_frequency_degrees;
__asm__(".extern D_001D57B4, 4");
extern s32 timer_tick(void *);
extern f32 angle_wrap_front(f32);
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void front_mat3_from_quat_00384640(void *, void *);
extern void matrix_multiply(void *, void *, void *);
/* Applies one of a player's camera shakes for this frame and counts its timer down; the
   amplitude fades as the timer runs out. Mode 0 moves the camera along its third axis (up), mode
   1 along its first (forward), and mode 2 rolls it about the first axis with a decaying sine.
   Camera type 6 cancels the shake. */
void camera_shake_apply(s32 player, CameraShake *shake, s32 mode) {
    vu0_v4 offset;
    vu0_v4 matrix[3];
    u8 *camera = (u8 *)&camera_views[player];
    f32 ratio, cube, elapsed, fade, angle;
    if (*(u8 **)(camera + 0x50) && *(s16 *)(*(u8 **)(camera + 0x50) + 0x86) == 6) {
        shake->timer = 0;
        shake->duration = 0;
    } else if (shake->timer != 0) {
        if (shake->duration < shake->timer) shake->duration = shake->timer;
        timer_tick(&shake->timer);
        ratio = (f32)shake->timer / (f32)shake->duration;
        switch (mode) {
        case 0:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&offset, (s32)(camera + 0x3A0), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 1:
            shake->value = shake->strength * fast_cos(angle_wrap_front((f32)shake->timer * 2.0f)) * ratio * ratio;
            vec_set_length((s32)&offset, (s32)(camera + 0x380), shake->value);
            vec_add_ab(camera, camera, &offset);
            break;
        case 2:
            cube = ratio * ratio * ratio;
            elapsed = (f32)(shake->duration - shake->timer) / 50.33333206176758f;
            fade = elapsed * 6.0f;
            angle = camera_shake_roll_frequency_degrees * 0.01745329238474369f;
            if (fade > 1.0f) fade = 1.0f;
            shake->value = shake->strength * fast_sin(angle_wrap_front(elapsed * angle - angle * 8.0f)) * cube * fade;
            quaternion_from_axis_sine(&offset, camera + 0x380, shake->value);
            front_mat3_from_quat_00384640(&offset, matrix);
            matrix_multiply(camera + 0x380, matrix, camera + 0x380);
            break;
        }
    } else {
        shake->duration = 0;
    }
}
/* localdecomp:end func_00384640 */
