#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_gravity_direction.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_gravity_direction(void *);
extern void matrix_align_up_from_down(s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3C4B40.c's earlier functions */
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 rand_range(f32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void vec_pack_scaled_bytes(void *a, void *b);
extern f32 vec_moby_space_z(s32 a, s32 b, s32 c);

/* localdecomp:start func_003C5250 */
extern void gravity_direction(void *);
 
/* Calls `gravity_direction` on the position (+0x10) of a moby; the output vector and flag pass
   straight through. */
void moby_gravity_direction(void *moby) {
    gravity_direction((u8 *)moby + 0x10);
}
/* localdecomp:end func_003C5250 */

LINKER_REMNANT("asm/remnants", func_003C5270);

/* localdecomp:start func_003C5278 */
extern s32 front_special_gravity[];
extern void gravity_direction_003C5278();
extern void vec_set_length(s32, s32, f32);
/* Writes in moved distance units down the local gravity direction at pos to out. With ordinary
   gravity only out's z is written. */
void offset_down_gravity(void *pos, f32 *out, f32 *in, f32 distance) {
    f32 down[4];
    if (front_special_gravity[0] == 0) {
        out[2] = in[2] - distance;
    } else {
        gravity_direction_003C5278(pos, down, 0);
        vec_set_length((s32)down, (s32)down, distance);
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%1)\n"
            "lqc2 $vf2, 0(%2)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "r"(in), "r"(down) : "memory");
    }
}
/* localdecomp:end func_003C5278 */

/* localdecomp:start func_003C52F8 */
extern void offset_down_gravity_003C52F8(void *);
 
/* Calls `offset_down_gravity` with the moby's position (+0x10); the other arguments pass straight
   through. */
void moby_offset_down_gravity(void *moby) {
    offset_down_gravity_003C52F8((u8 *)moby + 0x10);
}
/* localdecomp:end func_003C52F8 */

LINKER_REMNANT("asm/remnants", func_003C5318);

/* localdecomp:start func_003C5320 */
extern void vec_scale(f32 *, void *, f32);
extern void matrix_align_up(s32, f32 *, s32);
/* Turns a matrix towards the negation of the vector b, through `matrix_align_up`. */
void matrix_align_up_from_down(s32 matrix, s32 down, s32 matrix_copy) {
    f32 up[4];
    ((void (*)(f32 *, f32))vec_scale)(up, -1.0f);
    matrix_align_up(matrix, up, matrix_copy);
}
/* localdecomp:end func_003C5320 */

extern void vec3_cross(f32 *, f32 *, s32);
extern void front_mat3_from_quat(f32 *, f32 *);
extern void matrix_multiply(s32, f32 *, s32);
extern void copy_memory_aligned(s32, f32 *, s32);
/* localdecomp:start func_003C5370 */
#include "vu0.h"

/* Rotates a matrix so that its third row turns towards direction, building the turn as a
   quaternion from half the cross product (exact only for small angles). Also copies 48 bytes of
   the turn matrix to turn_copy if given. */
void matrix_align_up(s32 matrix, f32 *direction, s32 turn_copy)
{
    float turn[12];
    float quat[4];
    float unit_dir[4];
    float sin_half;
    vec_set_length(unit_dir, direction, 1.0f);
    vec3_cross(quat, unit_dir, (char *)matrix + 32);
    vec_scale(quat, quat, 0.5f);
    sin_half = vec_length(quat);
    quat[3] = -sqrt_asm(1.0f - sin_half * sin_half);
    front_mat3_from_quat(quat, turn);
    matrix_multiply((void *)matrix, turn, (void *)matrix);
    if (turn_copy != 0)
        copy_memory_aligned((void *)turn_copy, turn, 48);
}
/* localdecomp:end func_003C5370 */

LINKER_REMNANT("asm/remnants", func_003C5448);
