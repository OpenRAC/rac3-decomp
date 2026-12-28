#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/is_crate_class.h"
#include "pvars/frontbin.h"
#include "structs/boot_elf_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void vec_jitter(f32 *v, f32 r);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C4EF8 */
/* Returns 1 if the class id is in the range 500 to 540, probably the crate classes. */
s32 moby_class_is_500_to_540(s32 oclass) {
    return (u32)(oclass - 500) < 41;
}
/* localdecomp:end func_003C4EF8 */

/* localdecomp:start func_003C4F08 */
extern s32 moby_class_is_500_to_540_003C4F08(s16);
extern u32 moby_table_start[];
extern u32 D_001DA4A4[];
/* Returns 1 if the address lies in the moby table and that moby's class id is in the 500 to 540
   range (probably a crate). */
s32 moby_is_class_500_to_540(u32 moby) {
    if (moby == 0) return 0;
    if (moby < moby_table_start[0]) return 0;
    if (D_001DA4A4[0] >= moby) {
        return moby_class_is_500_to_540_003C4F08(((struct Moby *)moby)->oclass) != 0;
    }
    return 0;
}
/* localdecomp:end func_003C4F08 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4F58);

/* localdecomp:start func_003C4F68 */
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
/* Shortens the vector in place to max_length if it is longer. */
void vec_clamp_length(s32 vec, f32 max_length) {
    if (max_length < vec_length(vec)) vec_set_length(vec, vec, max_length);
}
/* localdecomp:end func_003C4F68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4FB8);

/* localdecomp:start func_003C4FD0 */
extern f32 rand_range(f32, f32);
/* Adds an independent random offset between -r and r to each of x, y and z. */
void vec_jitter(f32 *vec, f32 range) {
    vec[0] += rand_range(-range, range);
    vec[1] += rand_range(-range, range);
    vec[2] += rand_range(-range, range);
}
/* localdecomp:end func_003C4FD0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5050);

/* localdecomp:start func_003C50A0 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 half_cosine;
} IsCrateClassQuat;

/* Builds a quaternion from an axis: scales the xyz part to length f, the sine of half the angle,
   and sets w to the matching cosine. The axis is passed through from the caller's second
   argument. */
void quaternion_from_axis_sine(IsCrateClassQuat *quat, f32 half_sine) {
    f32 half_cosine;
    ((void (*)(void *, f32))vec_set_length)(quat, half_sine);
    half_cosine = 1.0f - half_sine * half_sine;
    half_cosine = sqrt_asm(half_cosine);
    quat->half_cosine = half_cosine;
}
/* localdecomp:end func_003C50A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C50F0);

/* localdecomp:start func_003C5110 */
/* from rac4-decomp's func_00477FE0, with this game's field offset */
/* Returns the third word of the moby's pvars when its flag 0x20 is set, else 0. */
u32 moby_moving_collision(struct Moby *moby) {
    struct MobyMovingCollisionVars *pvars;
    if (moby != 0)
        goto present;
empty:
    return 0;
present:
    if (!(moby->mode_flags & 0x20))
        goto empty;
    pvars = moby->pvar;
    if (pvars == 0)
        goto empty;
    return pvars->unk_08;
}
/* localdecomp:end func_003C5110 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5148);

/* localdecomp:start func_003C5160 */
extern void matrix_from_angles();
extern void matrix_transpose_rotation();
extern void mat4_multiply();
extern void matrix_to_angles();
/*
 * Records in a motion record how a moby moved this tick: the position change, the Euler angles of
 * its rotation change at the start, and the old rotation if flag 2 is set.
 */
void moby_record_motion(struct MatrixToAnglesRecord *record, vu0_q *delta_pos, vu0_q *old_rot, void *new_rot) {
    MovingCollisionMatrix m0, m1, m2, m3;
    matrix_from_angles(&m0, old_rot);
    matrix_transpose_rotation(&m1, &m0);
    matrix_from_angles(&m2, new_rot);
    mat4_multiply(&m3, &m1, &m2);
    matrix_to_angles(&m3, record);
    if (record->unk_3C & 2) {
        *(vu0_q *)&record->unk_20 = *old_rot;
    }
    *(vu0_q *)&record->unk_10 = *delta_pos;
}
/* localdecomp:end func_003C5160 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5220);

extern s32 vector_to_packed_chars(f32 *);
/* localdecomp:start func_003C5238 */
#include "vu0.h"
/* Packs a vector into four bytes: x, y and z as offsets from 127 and a fourth byte holding the
   scale, chosen from the largest component. */
void vec_pack_scaled_bytes(void *vec, void *packed) {
    f32 *v = vec;
    f32 t[4];
    f32 x, y, z, ax, ay, az, largest, s;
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
    t[3] = scale_byte;
    s = 1.0f / (t[3] * BY_VERSION(0.006f / 60.0f, 0.006f / 60.0f, 0.0001f));
    t[0] = x * s + 127.0f;
    t[1] = y * s + 127.0f;
    t[2] = z * s + 127.0f;
    *(s32 *)packed = vector_to_packed_chars(t);
}
/* localdecomp:end func_003C5238 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5340);

/* localdecomp:start func_003C5418 */
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
/* Transforms the vector c by the given matrix, or, when it is null, by the transpose of the
   moby's rotation matrix, which takes it into the moby's local frame. The result goes to b. */
void vec_to_moby_space(u8 *moby, void *out, void *in, MobySpaceMatrix *matrix) {
MobySpaceMatrix inverse; if (matrix == 0) { matrix_transpose_rotation(&inverse, moby + 0xC0); vec_rotate_by_matrix(out, in, &inverse); } else { vec_rotate_by_matrix(out, in, matrix); }
}
/* localdecomp:end func_003C5418 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5480);

/* localdecomp:start func_003C54A0 */
/* Returns the z component of the vector b transformed as `vec_to_moby_space` does, by default into the
   moby's local frame. */
f32 vec_moby_space_z(s32 moby, s32 vec, s32 matrix) {
    f32 v[4];
    vec_to_moby_space(moby, v, vec, matrix);
    return v[2];
}
/* localdecomp:end func_003C54A0 */
