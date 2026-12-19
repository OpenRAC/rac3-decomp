#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280448 */
void func_00280448(void *out, void *src, void *matrix) {
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n"
        "lqc2 $vf1, 0(%2)\n"
        "lqc2 $vf2, 16(%2)\n"
        "lqc2 $vf3, 32(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf5x\n"
        "vmadday.xyzw ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf6, $vf0, $vf5w\n"
        "sqc2 $vf6, 0(%0)\n"
        : : "r"(out), "r"(src), "r"(matrix) : "memory");
}
/* localdecomp:end func_00280448 */
