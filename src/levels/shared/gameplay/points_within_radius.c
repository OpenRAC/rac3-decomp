#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003E71A8 */
/* Returns 1 when points a and b are no farther apart than r (compares squared distances in x, y
   and z on VU0). */
s32 points_within_radius(void *a, void *b, f32 radius) {
    long x;

    __asm__ __volatile__(
        ".set noat\n"
        "lqc2 $vf1, 0(%1)\n"
        "lqc2 $vf2, 0(%2)\n"
        "mfc1 $at, %3\n"
        "vsub.xyz $vf1, $vf1, $vf2\n"
        "qmtc2.ni $at, $vf4\n"
        "vaddw.xyz $vf3, $vf0, $vf0w\n"
        "vmul.x $vf4, $vf4, $vf4\n"
        "vmul.xyz $vf1, $vf1, $vf1\n"
        "vadday.x ACC, $vf1, $vf1y\n"
        "vmaddaz.x ACC, $vf3, $vf1z\n"
        "vmsubx.x $vf1, $vf3, $vf4x\n"
        "qmfc2.ni %0, $vf1\n"
        "dsll32 %0, %0, 0\n"
        "nop\n"
        ".set at\n"
        : "=r"(x)
        : "r"(a), "r"(b), "f"(radius)
        : "memory");
    return x < 1;
}
/* localdecomp:end func_L02_003E71A8 */
