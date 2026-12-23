#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0040E408 */
/* Divides the x, y and z of the vector at src by f and writes the result to dst, using VU0. */
void divide_vector_xyz(f32 *dst, f32 *src, f32 divisor) {
    __asm__ __volatile__(
        ".set noat\n\t"
        "mfc1 $at, %2\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "qmtc2.ni $at, $vf2\n\t"
        "vdiv Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, 0(%0)\n\t"
        ".set at"
        : : "r"(dst), "r"(src), "f"(divisor) : "$1", "memory");
}
/* localdecomp:end func_L01_0040E408 */
