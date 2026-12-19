#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00280280(f32 *, void *, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280280 */
void func_00280280(f32 *out, void *src, f32 scale) {
    __asm__ __volatile__(
        ".set noat\n\t"
        "mfc1 $at, %2\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "qmtc2.ni $at, $vf2\n\t"
        "vmulx.xyz $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, 0(%0)\n\t"
        ".set at"
        : : "r"(out), "r"(src), "f"(scale) : "$1", "memory");
}
/* localdecomp:end func_00280280 */

/* localdecomp:start func_00280298 */
void func_00280298(void *out, void *src, f32 scale) {
    __asm__ __volatile__(
        ".set noat\n\t"
        "mfc1 $at, %2\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "qmtc2.ni $at, $vf2\n\t"
        "vmulx.xyzw $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, 0(%0)\n\t"
        ".set at"
        : : "r"(out), "r"(src), "f"(scale) : "$1", "memory");
}
/* localdecomp:end func_00280298 */
