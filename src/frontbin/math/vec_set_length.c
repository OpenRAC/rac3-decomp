#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/vec_set_length.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void vec4_transform();
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_0038CF68);

ASM_FUNC("asm/handwritten", func_0038CFB8);

/* localdecomp:start func_0038D000 */
/* Transforms the vector at the second argument by the 3x3 matrix (three quadword columns) at the
   third and stores the result in the first; w is carried over unchanged. */
void vec_rotate_by_matrix(void) {
    __asm__ __volatile__(
        "lqc2 $vf5, 0($5)\n"
        "lqc2 $vf1, 0($6)\n"
        "lqc2 $vf2, 16($6)\n"
        "lqc2 $vf3, 32($6)\n"
        "vmulax.xyzw ACC, $vf1, $vf5x\n"
        "vmadday.xyzw ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf6, $vf0, $vf5w\n"
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0038D000 */

/* localdecomp:start func_0038D028 */
/* Transforms the vector at the second argument by the 4x4 matrix (four quadword columns) at the
   third and stores the result in the first. */
void vec4_transform(void) {
    __asm__ __volatile__(
        "lqc2 $vf5, 0($5)\n"
        "lqc2 $vf1, 0($6)\n"
        "lqc2 $vf2, 16($6)\n"
        "lqc2 $vf3, 32($6)\n"
        "lqc2 $vf4, 48($6)\n"
        "nop\n"
        "vmulax.xyzw ACC, $vf1, $vf5x\n"
        "vmadday.xyzw ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf6, $vf4, $vf5w\n"
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0038D028 */

ASM_FUNC("asm/handwritten", func_0038D058);

/* localdecomp:start func_0038D080 */
/* Unpacks the four signed 16-bit values in the low half of packed and stores them in out as
   floats. */
void vec4_from_s16(vu0_v4 *out, vu0_q packed) {
    vu0_q values;
    __asm__("qmtc2.ni %1, %0" : "=j"(values) : "r"(psraw_asm(pextlh_asm(packed, 0), 16)));
    __asm__("vitof0.xyzw %0, %1" : "=j"(values) : "j"(values));
    __asm__("sqc2 %1, %0" : "=m"(*out) : "j"(values));
}
/* localdecomp:end func_0038D080 */
