#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_gravity_direction.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_gravity_direction(void *);
extern void matrix_align_up_from_down(s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3C4D90.c's earlier functions (tools/port_from_us.py) */
extern s32 moby_class_is_500_to_540(s16);
extern u32 moby_table_start[];
extern u32 D_001DA4A4[];
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 rand_range(f32, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
typedef int u128_3BF838 __attribute__((mode(TI)));
typedef struct { u128_3BF838 r[4]; } MovingCollisionMatrix;
extern void matrix_from_angles();
extern void matrix_transpose_rotation();
extern void mat4_multiply();
extern void matrix_to_angles();
extern s32 vector_to_packed_chars(f32 *);
typedef struct { u8 pad[0x40]; } MobySpaceMatrix;
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFBA8;
typedef int Q_3BFBA8 __attribute__((mode(TI)));
extern f32 gravity_axis_point;
extern void vec_scale(f32 *, void *, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFC18;
typedef int Q_3BFC18 __attribute__((mode(TI)));
extern s32 gravity_is_local_003C5538;
extern s32 gravity_is_cylinder;
typedef struct { u8 p0[0xB0]; V4_3BFC18 v; } HeroGravityView;
extern HeroGravityView hero;
extern void vec_scale(f32 *, void *, f32);
extern void gravity_dir_around_axis(void *, void *, s32);

/* localdecomp:start func_003C5608 */
extern void gravity_direction(void *);
 
/* Gets the gravity direction at the position of the moby p (its +0x10). */
void moby_gravity_direction(void *moby) {
    gravity_direction((u8 *)moby + 0x10);
}
/* localdecomp:end func_003C5608 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5628);

/* localdecomp:start func_003C5630 */
extern s32 gravity_is_local[];
extern void gravity_direction_003C5630();
extern void vec_set_length(s32, s32, f32);
/* Moves the point in by f along the local down direction at a0 and writes it to out. With flat
   gravity only out's z is written. */
void offset_down_gravity(void *pos, f32 *out, f32 *point, f32 distance) {
    f32 down[4];
    if (gravity_is_local[0] == 0) {
        out[2] = point[2] - distance;
    } else {
        gravity_direction_003C5630(pos, down, 0);
        vec_set_length((s32)down, (s32)down, distance);
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%1)\n"
            "lqc2 $vf2, 0(%2)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "r"(point), "r"(down) : "memory");
    }
}
/* localdecomp:end func_003C5630 */

/* localdecomp:start func_003C56B0 */
extern void offset_down_gravity_003C56B0(void *);
 
/* Calls `offset_down_gravity` using the position of the moby p (its +0x10) as the place where the down
   direction is taken. */
void moby_offset_down_gravity(void *moby) {
    offset_down_gravity_003C56B0((u8 *)moby + 0x10);
}
/* localdecomp:end func_003C56B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C56D0);

/* localdecomp:start func_003C56D8 */
extern void vec_scale(f32 *, void *, f32);
extern void matrix_align_up(s32, f32 *, s32);
/* Negates the vector b and passes it to `matrix_align_up` to tilt the matrix at a toward it. */
void matrix_align_up_from_down(s32 matrix, s32 vec, s32 rotation_out) {
    f32 negated[4];
    ((void (*)(f32 *, f32))vec_scale)(negated, -1.0f);
    matrix_align_up(matrix, negated, rotation_out);
}
/* localdecomp:end func_003C56D8 */

extern void vec3_cross(f32 *, f32 *, s32);
extern void front_mat3_from_quat(f32 *, f32 *);
extern void matrix_multiply(s32, f32 *, s32);
extern void copy_memory_aligned(s32, f32 *, s32);
/* localdecomp:start func_003C5728 */
#include "vu0.h"

/* Rotates the matrix at a0 so that its third row turns toward the direction a1; the half-angle
   shortcut makes it exact only for small angles. Copies the applied rotation to a2 if it is not
   0. */
void matrix_align_up(s32 matrix, f32 *dir, s32 rotation_out)
{
    float rotation[12];
    float quat[4];
    float unit_dir[4];
    float half_sine;
    vec_set_length(unit_dir, dir, 1.0f);
    vec3_cross(quat, unit_dir, (char *)matrix + 32);
    vec_scale(quat, quat, 0.5f);
    half_sine = vec_length(quat);
    quat[3] = -sqrt_asm(1.0f - half_sine * half_sine);
    front_mat3_from_quat(quat, rotation);
    matrix_multiply((void *)matrix, rotation, (void *)matrix);
    if (rotation_out != 0)
        copy_memory_aligned((void *)rotation_out, rotation, 48);
}
/* localdecomp:end func_003C5728 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C5800);
