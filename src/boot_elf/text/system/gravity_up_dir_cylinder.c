#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/gravity_up_dir_cylinder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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

/* localdecomp:start func_003C54C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFBA8;
typedef int Q_3BFBA8 __attribute__((mode(TI)));
extern f32 gravity_axis_point;
extern void vec_scale(f32 *, void *, f32);
/* Writes the unit horizontal direction from pos towards the point in `gravity_axis_point`, or the opposite
   direction when up is 0. This is the up direction for cylindrical gravity. */
void gravity_dir_around_axis(void *pos, f32 *out, s32 up) {
    Q_3BFBA8 p, q, r;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(gravity_axis_point));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(V4_3BFBA8 *)pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_3BFBA8 *)out) : "j"(r));
    out[2] = 0;
    ((void (*)(void *, f32))vec_set_length)(out, 1.0f);
    if (up == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_003C54C8 */
