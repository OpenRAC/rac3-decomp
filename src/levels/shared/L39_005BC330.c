#include "common.h"

/* localdecomp:start func_L39_005BC330 */
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");
extern void func_0038CE20(f32 *, void *, f32);

/* Writes the world up direction (0, 0, 1) to out, negated when up is 0. While D_L39_002429BC is
   set, out keeps its contents before the negation; the point is not read. */
void func_L39_005BC330(void *point, void *out, s32 up) {
    if (D_L39_002429BC == 0) {
        __asm__ __volatile__(
            "vmr32.xyzw $vf1, $vf0\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out) : "memory");
    }
    if (up == 0) {
        func_0038CE20(out, out, -1.0f);
    }
}
/* localdecomp:end func_L39_005BC330 */
