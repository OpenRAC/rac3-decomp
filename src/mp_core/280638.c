#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280638 */
void func_00280638(void *matrix, f32 scale) {
    __asm__ __volatile__(
        ".set push\n\t.set noat\n\t"
        "mfc1 $at, %1\n"
        "qmtc2.ni $at, $vf5\n"
        "vmulx.xyzw $vf1, $vf0, $vf0x\n"
        "vmulx.xyzw $vf2, $vf0, $vf0x\n"
        "vmulx.xyzw $vf3, $vf0, $vf0x\n"
        "vmove.xyzw $vf4, $vf0\n"
        "vaddx.x $vf1, $vf1, $vf5x\n"
        "vaddx.y $vf2, $vf2, $vf5x\n"
        "vaddx.z $vf3, $vf3, $vf5x\n"
        "sqc2 $vf1, 0(%0)\n"
        "sqc2 $vf2, 16(%0)\n"
        "sqc2 $vf3, 32(%0)\n"
        "sqc2 $vf4, 48(%0)\n"
        ".set pop\n"
        : : "r"(matrix), "f"(scale) : "$1", "memory");
}
/* localdecomp:end func_00280638 */

/* localdecomp:start func_00280670 */
void func_00280670(void *out, void *src) {
    __asm__ __volatile__(
        ".set push\n\t.set noat\n\t"
        ".set noreorder\n"
        "lqc2 $vf1, 0(%1)\n"
        "vcallms 0xC80\n"
        "qmfc2.i $at, $vf20\n"
        "sqc2 $vf20, 0(%0)\n"
        "sqc2 $vf21, 16(%0)\n"
        "sqc2 $vf22, 32(%0)\n"
        ".set reorder\n"
        ".set pop\n"
        : : "r"(out), "r"(src) : "$1", "memory");
}
/* localdecomp:end func_00280670 */
