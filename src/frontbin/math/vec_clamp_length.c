#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/vec_clamp_length.h"
#include "pvars/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void quaternion_from_axis_sine(void *, void *, f32);
extern void vec_jitter(f32 *v, f32 r);
/* --- end of declarations from other files --- */

extern int moby_moving_collision(struct Moby *);

/* localdecomp:start func_003C4B40 */
/* Returns 1 if class_id is in the range 500 to 540. */
s32 moby_class_is_500_to_540(s32 class_id) {
    return (u32)(class_id - 500) < 41;
}
/* localdecomp:end func_003C4B40 */

/* localdecomp:start func_003C4B50 */
extern s32 moby_class_is_500_to_540_003C4B50(s16);
extern u32 moby_array_begin[];
extern u32 D_001DA4A4[];
/* Returns 1 if moby points into the moby array and its class id is in the range 500 to 540. */
s32 moby_is_class_500_to_540(u32 moby) {
    if (moby == 0) return 0;
    if (moby < moby_array_begin[0]) return 0;
    if (D_001DA4A4[0] >= moby) {
        return moby_class_is_500_to_540_003C4B50(((struct Moby *)moby)->oclass) != 0;
    }
    return 0;
}
/* localdecomp:end func_003C4B50 */

LINKER_REMNANT("asm/remnants", func_003C4BA0);

/* localdecomp:start func_003C4BB0 */
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
/* Shortens vec to max_length if it is longer. */
void vec_clamp_length(s32 vec, f32 max_length) {
    if (max_length < vec_length(vec)) vec_set_length(vec, vec, max_length);
}
/* localdecomp:end func_003C4BB0 */

LINKER_REMNANT("asm/remnants", func_003C4C00);

/* localdecomp:start func_003C4C18 */
extern f32 rand_range(f32, f32);
/* Adds a separate random offset in [-amount, amount) to each of x, y and z. */
void vec_jitter(f32 *vec, f32 amount) {
    vec[0] += rand_range(-amount, amount);
    vec[1] += rand_range(-amount, amount);
    vec[2] += rand_range(-amount, amount);
}
/* localdecomp:end func_003C4C18 */

LINKER_REMNANT("asm/remnants", func_003C4C98);

/* localdecomp:start func_003C4CE8 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} VecClampLengthQuat;

/* Builds a quaternion from an axis and the sine of half the angle: xyz is the axis at length
   sin_half, w is sqrt(1 - sin_half squared). */
void quaternion_from_axis_sine(void *quat, void *axis, f32 sin_half) {
    f32 w;
    vec_set_length((s32)quat, (s32)axis, sin_half);
    w = 1.0f - sin_half * sin_half;
    w = sqrt_asm(w);
    ((VecClampLengthQuat *)quat)->unk_0C = w;
}
/* localdecomp:end func_003C4CE8 */

LINKER_REMNANT("asm/remnants", func_003C4D38);

/* localdecomp:start func_003C4D58 */
/*
 * Returns the moby's moving-collision record (the word at +8 of its pvars), or 0 if it has no
 * pvars or lacks flag 0x20.
 */
int moby_moving_collision(struct Moby *moby) {
    struct MobyMovingCollisionVars *pvars;
    int flags;

    if (moby != 0)
        goto check_flags;
failure:
    return 0;
check_flags:
    flags = moby->mode_flags & 0x20;
    if (flags == 0)
        goto failure;
    pvars = moby->pvar;
    if (pvars == 0)
        goto failure;
    return pvars->unk_08;
}
/* localdecomp:end func_003C4D58 */

LINKER_REMNANT("asm/remnants", func_003C4D90);

/* localdecomp:start func_003C4DA8 */
extern void matrix_from_angles();
extern void matrix_transpose_rotation();
extern void mat4_multiply();
extern void matrix_to_angles();
/*
 * Fills a moving-collision record with a moby's motion this frame: the angles of the turn from
 * old_angles to new_angles, and the movement vector. With flag 2 the old angles are also stored.
 */
void moby_record_motion(struct MatrixToAnglesRecord2 *record, vu0_q *movement, vu0_q *old_angles, void *new_angles) {
    MovingCollisionMatrix old_matrix, old_inverse, new_matrix, turn_matrix;
    matrix_from_angles(&old_matrix, old_angles);
    matrix_transpose_rotation(&old_inverse, &old_matrix);
    matrix_from_angles(&new_matrix, new_angles);
    mat4_multiply(&turn_matrix, &old_inverse, &new_matrix);
    matrix_to_angles(&turn_matrix, record);
    if (record->unk_3C & 2) {
        *(vu0_q *)&record->unk_20 = *old_angles;
    }
    *(vu0_q *)&record->unk_10 = *movement;
}
/* localdecomp:end func_003C4DA8 */

LINKER_REMNANT("asm/remnants", func_003C4E68);

extern s32 vector_to_packed_chars(f32 *);
/* localdecomp:start func_003C4E80 */
#include "vu0.h"
/* Packs a vector into four bytes: x, y and z offset by 127 and a shared scale byte n (1 to 255),
   so that each component is (byte - 127) * n * 0.0001. */
void vec_pack_scaled_bytes(void *in, void *packed) {
    f32 *v = in;
    f32 bytes[4];
    f32 x, y, z, ax, ay, az, largest, to_bytes;
    s32 scale_byte;
    x = v[0];
    y = v[1];
    z = v[2];
    ax = fabs_asm(x);
    ay = fabs_asm(y);
    az = fabs_asm(z);
#ifdef VERSION_KR
    ay = ay < ax ? ax : ay;
    az = az < ay ? ay : az;
    scale_byte = (s32)(az * (10000.0f / 63.0f));
#else
    if (ay < ax) ay = ax;
    largest = ay;
    largest = (az < largest) ? largest : az;
    scale_byte = (s32)(largest * 10000.0f / 63.0f);
#endif
    if (scale_byte >= 256) scale_byte = 255;
    if (scale_byte <= 0) scale_byte = 1;
    bytes[3] = scale_byte;
    to_bytes = 1.0f / (bytes[3] * BY_VERSION(0.006f / 60.0f, 0.006f / 60.0f, 0.0001f));
    bytes[0] = x * to_bytes + 127.0f;
    bytes[1] = y * to_bytes + 127.0f;
    bytes[2] = z * to_bytes + 127.0f;
    *(s32 *)packed = vector_to_packed_chars(bytes);
}
/* localdecomp:end func_003C4E80 */

LINKER_REMNANT("asm/remnants", func_003C4F88);

/* localdecomp:start func_003C5060 */
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
/*
 * Writes in rotated by matrix to out. With no matrix, uses the one derived from the moby's matrix
 * by `matrix_transpose_rotation`, probably its inverse, which takes a world vector into the moby's
 * own space.
 */
void vec_to_moby_space(struct Moby *moby, void *out, void *in, MobySpaceMatrix *matrix) {
MobySpaceMatrix inverse; if (matrix == 0) { matrix_transpose_rotation(&inverse, moby->matrix); vec_rotate_by_matrix(out, in, &inverse); } else { vec_rotate_by_matrix(out, in, matrix); }
}
/* localdecomp:end func_003C5060 */

LINKER_REMNANT("asm/remnants", func_003C50C8);

/* localdecomp:start func_003C50E8 */
/* Returns the z component of vec after `vec_to_moby_space`, probably its height in the moby's own
   space. */
f32 vec_moby_space_z(s32 moby, s32 vec, s32 matrix) {
    f32 local[4];
    vec_to_moby_space(moby, local, vec, matrix);
    return local[2];
}
/* localdecomp:end func_003C50E8 */

extern f32 gravity_axis_point;
extern void vec_scale(f32 *, void *, f32);
/* localdecomp:start func_003C5110 */
/* Writes the unit horizontal direction from pos towards the vertical axis through `gravity_axis_point`,
   reversed when up is zero. This is the up or down direction for gravity around an axis. Same
   code as boot_elf's `gravity_dir_around_axis`. */
void gravity_dir_around_axis(void *pos, f32 *out, s32 up) {
    vu0_q axis_point, position, toward;
    __asm__("lqc2 %0, %1" : "=j"(axis_point) : "m"(gravity_axis_point));
    __asm__("lqc2 %0, %1" : "=j"(position) : "m"(*(vu0_v4 *)pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(toward) : "j"(axis_point), "j"(position));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(toward));
    out[2] = 0;
    ((void (*)(void *, f32))vec_set_length)(out, 1.0f);
    if (up == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_003C5110 */
