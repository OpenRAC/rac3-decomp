#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct { u8 pad[288]; u8 sub[4020 - 288]; f32 f; } S630;

typedef struct { u8 pad0[0xFB0]; f32 f0FB0; u8 pad1[0x2468 - 0xFB4]; f32 f2468; } S_00633160;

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
} View_00633428;

/* declared by functions of L39_00632888.c, which this file was cut from */
extern void func_0038D028(Vec4 *out, void *a, void *b);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D160(f32 x, f32 y);

/* localdecomp:start func_L39_00633980 */
#include "vu0.h"

extern void func_L39_00633888(void *, Vec4 *);

/* Rotates the hero by the angles passed in the float argument registers about a point 0.6 above
   his origin. */
void func_L39_00633980(void *hero) {
    Vec4 pivot;

    qzero(&pivot);
    pivot.f[2] = 0.6f;
    func_L39_00633888(hero, &pivot);
}
/* localdecomp:end func_L39_00633980 */

/* localdecomp:start func_L39_006339B0 */
#include "vu0.h"

extern f32 func_0038CE68(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D348(void *, void *);
extern void func_0038D640(void *, void *, void *);
extern void func_003C48A8(void *, void *);
extern f32 func_L01_00448728(f32 *, void *, s32, f32, f32, f32, f32);

/* Rotates the hero's orientation matrix so that its up axis moves towards target_up. With
   angles_out set the whole angle is applied and the resulting angles go there; otherwise it
   springs by gain, damping and cap, and the angles go to the hero at +0xB0. matrix_out receives
   the new matrix. */
void func_L39_006339B0(void *hero_ptr, Vec4 *target_up, f32 *matrix_out, s32 angles_out, f32 gain, f32 damping, f32 cap) {
    u8 *hero = hero_ptr;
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

    *(u128_t *)(matrix + 0x00) = *(u128_t *)(hero + 0x20);
    *(u128_t *)(matrix + 0x10) = *(u128_t *)(hero + 0x30);
    *(u128_t *)(matrix + 0x20) = *(u128_t *)(hero + 0x40);
    *(u128_t *)(matrix + 0x30) = *(u128_t *)(hero + 0x50);
    cos_angle = func_0038CE68(target_up, matrix + 0x20);
    angle = func_0038D160(cos_angle, sqrt_asm(1.0f - cos_angle * cos_angle));
    func_0038CE90(&axis, target_up, matrix + 0x20);
    if (axis.f[2] < 0.99f) {
        yaw = func_0038D160(axis.f[0], axis.f[1]);
        angles.f[0] = 0.0f;
        angles.f[1] = 0.0f;
        angles.f[2] = -yaw;
        func_0038D348(rotation, &angles);
        func_0038D640((Vec4 *)matrix, rotation, (Vec4 *)matrix);
        func_0038D028(&axis, &axis, rotation);
        pitch = func_0038D160(axis.f[2], axis.f[0]);
        angles.f[0] = 0.0f;
        angles.f[1] = -pitch;
        angles.f[2] = 0.0f;
        func_0038D348(pitch_matrix, &angles);
        func_0038D640((Vec4 *)matrix, pitch_matrix, (Vec4 *)matrix);
        func_0038D028(&axis, &axis, pitch_matrix);
    } else {
        yaw = 0.0f;
        pitch = yaw;
    }
    if (angles_out != 0) {
        angles.f[0] = 0.0f;
        angles.f[2] = angle;
    } else {
        func_L01_00448728(&step, hero + 0xC4, 0, angle, gain, damping, cap);
        angles.f[0] = 0.0f;
        angles.f[2] = step;
    }
    angles.f[1] = 0.0f;
    func_0038D348(rotation, &angles);
    func_0038D640((Vec4 *)matrix, rotation, (Vec4 *)matrix);
    angles.f[1] = pitch;
    angles.f[2] = 0.0f;
    func_0038D348(pitch_matrix, &angles);
    func_0038D640((Vec4 *)matrix, pitch_matrix, (Vec4 *)matrix);
    angles.f[2] = yaw;
    angles.f[1] = 0.0f;
    func_0038D348(rotation, &angles);
    func_0038D640((Vec4 *)matrix, rotation, (Vec4 *)matrix);
    if (angles_out != 0) {
        func_003C48A8((Vec4 *)matrix, (void *)angles_out);
    } else {
        func_003C48A8((Vec4 *)matrix, (Vec4 *)(hero + 0xB0));
    }
}
/* localdecomp:end func_L39_006339B0 */

/* localdecomp:start func_L39_00633C78 */
extern void func_0038D028(Vec4 *out, void *a, void *b);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004485E0(s32, f32, f32);

/* Passes the yaw of world vector dir in the hero's frame to func_L01_004485E0 with the given
   direction, leaving its angle result as the return value. */
void func_L39_00633C78(u8 *hero, s32 dir, s32 direction) {
    f32 local_dir[4];

    ((void (*)(f32 *, s32, void *))func_0038D028)(local_dir, dir, hero + 96);
    func_L01_004485E0(direction, func_0038D160(local_dir[0], local_dir[1]), 0.0f);
}
/* localdecomp:end func_L39_00633C78 */
