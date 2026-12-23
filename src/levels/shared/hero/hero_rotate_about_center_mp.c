#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } HeroMoveSpeedView;

typedef struct {
    u8 pad0[0x474];
    s32 mode;
    s32 kind;
    u8 pad1[0x142F - 0x47C];
    u8 alternate;
    u8 pad2[0x1A07 - 0x1430];
    u8 special;
    u8 pad3[0x2468 - 0x1A08];
    f32 speed;
} HeroTurnView;

/* declared by functions of L39_00632888.c, which this file was cut from */
extern void vec4_transform(Vec4 *out, void *a, void *b);
extern f32 fast_atan2(f32, f32);
extern f32 fast_atan2(f32 x, f32 y);

/* localdecomp:start func_L39_00633980 */
#include "vu0.h"

extern void hero_rotate_about_point_mp(void *, Vec4 *);

/* Rotates the hero by the angles passed in the float argument registers about a point 0.6 above
   his origin. */
void hero_rotate_about_center_mp(void *ratchet) {
    Vec4 pivot;

    qzero(&pivot);
    pivot.f[2] = 0.6f;
    hero_rotate_about_point_mp(ratchet, &pivot);
}
/* localdecomp:end func_L39_00633980 */

/* localdecomp:start func_L39_006339B0 */
#include "vu0.h"

extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void mat4_from_euler_ee(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern f32 angle_spring(f32 *, void *, s32, f32, f32, f32, f32);

/* Rotates the hero's orientation matrix so that its up axis moves towards target_up. With
   angles_out set the whole angle is applied and the resulting angles go there; otherwise it
   springs by gain, damping and cap, and the angles go to the hero at +0xB0. matrix_out receives
   the new matrix. */
void hero_align_up_mp(void *hero_ptr, Vec4 *target_up, f32 *matrix_out, s32 angles_out, f32 gain, f32 damping, f32 cap) {
    u8 *ratchet = hero_ptr;
    u8 *matrix = (u8 *)matrix_out;
    Vec4 pitch_matrix[4];
    Vec4 rotation[4];
    Vec4 angles;
    Vec4 axis;
    f32 step = 0.0f;
    f32 cos_angle;
    f32 angle;
    f32 yaw;
    f32 pitch;

    *(u128_t *)(matrix + 0x00) = *(u128_t *)(ratchet + 0x20);
    *(u128_t *)(matrix + 0x10) = *(u128_t *)(ratchet + 0x30);
    *(u128_t *)(matrix + 0x20) = *(u128_t *)(ratchet + 0x40);
    *(u128_t *)(matrix + 0x30) = *(u128_t *)(ratchet + 0x50);
    cos_angle = vec3_dot(target_up, matrix + 0x20);
    angle = fast_atan2(cos_angle, sqrt_asm(1.0f - cos_angle * cos_angle));
    vec3_cross(&axis, target_up, matrix + 0x20);
    if (axis.f[2] < 0.99f) {
        yaw = fast_atan2(axis.f[0], axis.f[1]);
        angles.f[0] = 0.0f;
        angles.f[1] = 0.0f;
        angles.f[2] = -yaw;
        mat4_from_euler_ee(rotation, &angles);
        mat4_multiply((Vec4 *)matrix, rotation, (Vec4 *)matrix);
        vec4_transform(&axis, &axis, rotation);
        pitch = fast_atan2(axis.f[2], axis.f[0]);
        angles.f[0] = 0.0f;
        angles.f[1] = -pitch;
        angles.f[2] = 0.0f;
        mat4_from_euler_ee(pitch_matrix, &angles);
        mat4_multiply((Vec4 *)matrix, pitch_matrix, (Vec4 *)matrix);
        vec4_transform(&axis, &axis, pitch_matrix);
    } else {
        yaw = 0.0f;
        pitch = yaw;
    }
    if (angles_out != 0) {
        angles.f[0] = 0.0f;
        angles.f[2] = angle;
    } else {
        angle_spring(&step, ratchet + 0xC4, 0, angle, gain, damping, cap);
        angles.f[0] = 0.0f;
        angles.f[2] = step;
    }
    angles.f[1] = 0.0f;
    mat4_from_euler_ee(rotation, &angles);
    mat4_multiply((Vec4 *)matrix, rotation, (Vec4 *)matrix);
    angles.f[1] = pitch;
    angles.f[2] = 0.0f;
    mat4_from_euler_ee(pitch_matrix, &angles);
    mat4_multiply((Vec4 *)matrix, pitch_matrix, (Vec4 *)matrix);
    angles.f[2] = yaw;
    angles.f[1] = 0.0f;
    mat4_from_euler_ee(rotation, &angles);
    mat4_multiply((Vec4 *)matrix, rotation, (Vec4 *)matrix);
    if (angles_out != 0) {
        matrix_to_angles((Vec4 *)matrix, (void *)angles_out);
    } else {
        matrix_to_angles((Vec4 *)matrix, (Vec4 *)(ratchet + 0xB0));
    }
}
/* localdecomp:end func_L39_006339B0 */

/* localdecomp:start func_L39_00633C78 */
extern void vec4_transform(Vec4 *out, void *a, void *b);
extern f32 fast_atan2(f32, f32);
extern void angle_sub_directed(s32, f32, f32);

/* Passes the yaw of world vector dir in the hero's frame to `angle_sub_directed` with the given
   direction, leaving its angle result as the return value. */
void hero_local_heading_mp(u8 *ratchet, s32 dir, s32 direction) {
    f32 local_dir[4];

    ((void (*)(f32 *, s32, void *))vec4_transform)(local_dir, dir, ratchet + 96);
    angle_sub_directed(direction, fast_atan2(local_dir[0], local_dir[1]), 0.0f);
}
/* localdecomp:end func_L39_00633C78 */
