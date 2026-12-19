#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013D508 */
void func_0013D508(void *out, void *src) {
    __asm__ __volatile__(
        "sqc2 $vf9, 0(%0)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "sqc2 $vf6, 0(%0)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "lqc2 $vf4, 0(%1)\n"
        "vmul.xyz $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        "vsqrt Q, $vf5x\n"
        "vwaitq\n"
        "vaddq.x $vf5, $vf0, Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf5x\n"
        "vsub.xyzw $vf6, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf6, $vf4, Q\n"
        "sqc2 $vf6, 0(%0)\n"
        : : "r"(out), "r"(src) : "memory");
}
/* localdecomp:end func_0013D508 */
