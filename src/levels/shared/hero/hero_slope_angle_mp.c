#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} S_0062F240;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} S_62FD10;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);
extern f32 fast_atan2(f32, f32);
extern void matrix_from_angles(float *, void *);
extern void matrix_transpose_rotation(float *, float *);
extern f32 hero_up_component_mp(u8 *, f32 *);

/* localdecomp:start func_L39_00632100 */

extern f32 vec_length_xy(Vec4 *);
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
extern f32 fast_atan2(f32, f32);

/* Returns the angle of v away from the hero's up axis, which for a surface normal is its slope. */
f32 hero_slope_angle_mp(u8 *ratchet, Vec4 *dir) {
    Vec4 local_dir;

    switch (ratchet[6662]) {
    case 0:
        return fast_atan2(dir->f[2], vec_length_xy(dir));
    case 1:
    case 2:
        local_dir.q = dir->q;
        vec4_transform(&local_dir, &local_dir, ratchet + 96);
        return fast_atan2(local_dir.f[2], vec_length_xy(&local_dir));
    }
    return 0.0f;
}
/* localdecomp:end func_L39_00632100 */

/* localdecomp:start func_L39_00632180 */
#include "vu0.h"
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);

/* Writes the point (x, y, z) rotated into the hero's frame to out, adding his position when add
   is set. */
void hero_point_local_mp(u8 *ratchet, f32 *out, s32 add, f32 x, f32 y, f32 z) {
    qzero(out);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    vec4_transform((Vec4 *)out, (Vec4 *)out, ratchet + 0x20);
    if (add) {
        __asm__ __volatile__(
            "lqc2 $vf2, %1\n"
            "lqc2 $vf1, 0(%0)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "m"(*(vu0_v4 *)(ratchet + 0xA0)) : "memory");
    }
}
/* localdecomp:end func_L39_00632180 */

/* localdecomp:start func_L39_006321F0 */
#include "vu0.h"
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);

/* Writes the point at the given radius, angle and height around the hero, rotated into his
   frame, to out, adding his position when add is set. */
void hero_point_polar_mp(u8 *ratchet, Vec4 *out, s32 add, f32 radius, f32 angle, f32 height) {
    out->f[0] = fast_cos(angle) * radius;
    out->f[1] = fast_sin(angle) * radius;
    out->f[2] = height;
    vec4_transform(out, out, ratchet + 0x20);
    if (add) {
        __asm__ __volatile__(
            "lqc2 $vf2, %1\n"
            "lqc2 $vf1, 0(%0)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "m"(*(vu0_v4 *)(ratchet + 0xA0)) : "memory");
    }
}
/* localdecomp:end func_L39_006321F0 */

/* localdecomp:start func_L39_00632298 */
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);

extern void set_vector_length_xy(f32 *, f32 *, f32);

/* Copies src to dst with the length of its horizontal part, in the hero's frame, set to length. */
void hero_set_flat_length_mp(HeroGravityFrame *ratchet, f32 *dst, f32 *src, f32 length) {
    switch (ratchet->mode) {
    case 0:
        set_vector_length_xy(dst, src, length);
        break;
    case 1:
    case 2:
        ((void (*)(f32 *, f32 *, void *))vec4_transform)(dst, src, ratchet->m1);
        set_vector_length_xy(dst, dst, length);
        ((void (*)(f32 *, f32 *, void *))vec4_transform)(dst, dst, ratchet->m0);
        break;
    }
}
/* localdecomp:end func_L39_00632298 */

/* localdecomp:start func_L39_00632328 */
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
/* Copies src to dst with the up component, in the hero's frame, multiplied by factor. */
void hero_scale_up_component_mp(u8 *ratchet, Vec4 *dst, Vec4 *src, f32 factor) {
    switch (ratchet[0x1A06]) {
    case 0:
        *dst = *src;
        dst->f[2] *= factor;
        break;
    case 1:
    case 2:
        vec4_transform(dst, src, ratchet + 0x60);
        dst->f[2] *= factor;
        vec4_transform(dst, dst, ratchet + 0x20);
        break;
    }
}
/* localdecomp:end func_L39_00632328 */

/* localdecomp:start func_L39_006323B8 */
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
/* Scales the horizontal part of a vector, in the hero's frame, by factor. With normal gravity it
   scales out in place and ignores src; otherwise it takes src, scales it and writes the world
   result to out. */
void hero_scale_flat_mp(u8 *ratchet, float *out, void *src, float factor) {
    switch (ratchet[6662]) {
    case 0:
        out[0] *= factor;
        out[1] *= factor;
        break;
    case 1:
    case 2:
        ((void (*)(float *, void *, void *))vec4_transform)(out, src, ratchet + 96);
        out[0] *= factor;
        out[1] *= factor;
        ((void (*)(float *, void *, void *))vec4_transform)(out, out, ratchet + 32);
        break;
    }
}
/* localdecomp:end func_L39_006323B8 */

/* localdecomp:start func_L39_00632458 */
extern f32 hero_up_component_mp(u8 *, f32 *);

/* Estimates the top of a rise from position, velocity and gravity per frame, returning its
   height and, through frames_out, the number of frames to reach it. In the other gravity modes
   the height is only approximated from the world z values. */
f32 hero_jump_apex_mp(u8 *ratchet, f32 *position, f32 *velocity, s32 *frames_out, f32 gravity) {
    s32 frames;
    s32 local_frames;
    f32 apex_z;

    switch (ratchet[6662]) {
    case 0:
        frames = (s32)(velocity[2] / gravity);
        apex_z = position[2] + velocity[2] * (f32)frames - (f32)((frames * frames + frames) >> 1) * gravity;
        if (frames_out != 0) {
            *frames_out = frames;
        }
        return apex_z;
    case 1:
    case 2:
        local_frames = (s32)(hero_up_component_mp(ratchet, velocity) / gravity);
        if (frames_out != 0) {
            *frames_out = local_frames;
        }
        return position[2] + velocity[2] * 0.5f;
    }
    return 0.0f;
}
/* localdecomp:end func_L39_00632458 */

/* localdecomp:start func_L39_00632558 */
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);



/* Copies in to out with the up component, in the hero's frame, replaced by up. */
void hero_set_up_component_mp(S_62FD10 *ratchet, Vec4 *out, Vec4 *in, f32 up) {
    s32 gravity_mode = ratchet->mode;

    if (gravity_mode == 0) {
        out->q = in->q;
        out->f[2] = up;
        return;
    }
    if (gravity_mode < 0) {
        return;
    }
    if (gravity_mode < 3) {
        ((void (*)(Vec4 *, Vec4 *, void *))vec4_transform)(out, in, ratchet->m60);
        out->f[2] = up;
        ((void (*)(Vec4 *, Vec4 *, void *))vec4_transform)(out, out, ratchet->m20);
    }
}
/* localdecomp:end func_L39_00632558 */

/* localdecomp:start func_L39_006325D8 */
extern void vec4_transform(Vec4 *, Vec4 *, u8 *);
extern f32 vec_length_xy(Vec4 *);
extern void matrix_from_angles(float *, void *);
extern void matrix_transpose_rotation(float *, float *);
/* Returns the length of the horizontal part of v, relative to the hero's body moby when gravity
   is not normal. */
float hero_flat_length_mp(u8 *ratchet, float *dir) {
    float body_matrix[16];
    float inverse[16];
    float local_dir[4];
    switch (ratchet[6662]) {
    case 0:
        return ((float (*)(float *))vec_length_xy)(dir);
    case 1:
    case 2:
        matrix_from_angles(body_matrix, (void *)(*(s32 *)(ratchet + 9508) + 240));
        matrix_transpose_rotation(inverse, body_matrix);
        ((void (*)(float *, void *, void *))vec4_transform)(local_dir, dir, inverse);
        return ((float (*)(float *))vec_length_xy)(local_dir);
    }
    return 0.0f;
}
/* localdecomp:end func_L39_006325D8 */

/* localdecomp:start func_L39_00632678 */
extern void vec_rotate_by_matrix(f32 *, f32 *, u8 *);
/* Returns the up component of b in the hero's frame. */
f32 hero_up_component_mp(u8 *ratchet, f32 *dir) {
    f32 local_dir[4];
    switch (ratchet[6662]) {
    case 0:
        return dir[2];
    case 1:
    case 2:
        vec_rotate_by_matrix(local_dir, dir, ratchet + 96);
        return local_dir[2];
    }
    return 0.0f;
}
/* localdecomp:end func_L39_00632678 */

/* localdecomp:start func_L39_006326C8 */
#include "vu0.h"
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);

/* Returns the hero's facing direction as a world yaw, after removing the tilt of the ground
   normal at +0x230 from it. */
f32 hero_facing_yaw_mp(u8 *ratchet) {
    f32 matrix[16];
    Vec4 facing;
    Vec4 angles;
    Vec4 tilt_angles;
    Vec4 normal;
    facing.f[0] = fast_cos(0.0f);
    facing.f[1] = fast_sin(0.0f);
    facing.f[2] = 0.0f;
    matrix_from_angles(matrix, ratchet + 0xB0);
    vec4_transform(&facing, &facing, (u8 *)matrix);
    if (*(f32 *)(ratchet + 0x230) != 0.0f || *(f32 *)(ratchet + 0x234) != 0.0f) {
        qzero(&angles);
        normal.q = *(u128_t *)(ratchet + 0x230);
        qzero(&tilt_angles);
        angles.f[2] = -fast_atan2(*(f32 *)(ratchet + 0x230), *(f32 *)(ratchet + 0x234));
        matrix_from_angles(matrix, &angles);
        vec4_transform(&facing, &facing, (u8 *)matrix);
        vec4_transform(&normal, &normal, (u8 *)matrix);
        tilt_angles.f[1] = -fast_atan2(normal.f[2], normal.f[0]);
        matrix_from_angles(matrix, &tilt_angles);
        vec4_transform(&facing, &facing, (u8 *)matrix);
        angles.f[2] = -angles.f[2];
        matrix_from_angles(matrix, &angles);
        vec4_transform(&facing, &facing, (u8 *)matrix);
    }
    return fast_atan2(facing.f[0], facing.f[1]);
}
/* localdecomp:end func_L39_006326C8 */

/* localdecomp:start func_L39_00632818 */
#include "vu0.h"
extern void hero_add_forward_mp(void *, void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* Returns how much of the vector dir points along the hero's facing direction (their dot
   product). */
f32 hero_forward_component_mp(void *ratchet, u128_t *dir) {
    u128_t vectors[2];

    vectors[0] = *dir;
    qzero(&vectors[1]);
    hero_add_forward_mp(ratchet, &vectors[1], &vectors[1], 1.0f);
    return vec3_dot(&vectors[0], &vectors[1]);
}
/* localdecomp:end func_L39_00632818 */
