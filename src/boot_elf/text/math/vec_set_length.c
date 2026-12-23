#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/vec_set_length.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void vec4_transform();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_0038D348);

ASM_FUNC("asm/boot_elf/handwritten", func_0038D394);

ASM_FUNC("asm/boot_elf/handwritten", func_0038D398);

/* localdecomp:start func_0038D3E0 */
/* Transforms the vector at the second argument by the three rows at the third: v.x * row0 + v.y
   * row1 + v.z * row2, with v.w added to w. Writes the result to the first argument. */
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
/* localdecomp:end func_0038D3E0 */

/* localdecomp:start func_0038D408 */
/* Transforms the vector at the second argument by the 4x4 matrix at the third (v.x * row0 + v.y
   * row1 + v.z * row2 + v.w * row3) and writes the result to the first. */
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
/* localdecomp:end func_0038D408 */

ASM_FUNC("asm/boot_elf/handwritten", func_0038D438);

/* localdecomp:start func_0038D460 */
/* Converts four packed signed 16-bit integers to four floats and stores them. */
void vec4_from_s16(vu0_v4 *out, vu0_q packed) {
    vu0_q floats;
    __asm__("qmtc2.ni %1, %0" : "=j"(floats) : "r"(psraw_asm(pextlh_asm(packed, 0), 16)));
    __asm__("vitof0.xyzw %0, %1" : "=j"(floats) : "j"(floats));
    __asm__("sqc2 %1, %0" : "=m"(*out) : "j"(floats));
}
/* localdecomp:end func_0038D460 */
