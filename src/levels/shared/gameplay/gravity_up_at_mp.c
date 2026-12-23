#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005BC330 */
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");
extern void vec_scale(f32 *, void *, f32);

/* Writes the world up direction (0, 0, 1) to out, negated when up is 0. While `non_flat_gravity_mp` is
   set, out keeps its contents before the negation; the point is not read. */
void gravity_up_at_mp(void *point, void *out, s32 up) {
    if (non_flat_gravity_mp == 0) {
        __asm__ __volatile__(
            "vmr32.xyzw $vf1, $vf0\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out) : "memory");
    }
    if (up == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_L39_005BC330 */
