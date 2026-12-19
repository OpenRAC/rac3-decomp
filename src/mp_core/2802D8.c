#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_002802D8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_002802D8 */
void func_002802D8(void *out, void *a, void *b) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%1)\n"
        "lqc2 $vf2, 0(%2)\n"
        "vopmula.xyz ACC, $vf2, $vf1\n"
        "vopmsub.xyz $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0(%0)\n"
        : : "r"(out), "r"(a), "r"(b) : "memory");
}
/* localdecomp:end func_002802D8 */
