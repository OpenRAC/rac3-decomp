#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00377118 */
typedef int u128_00377118 __attribute__((mode(TI)));
extern s32 func_L01_00366FC8(void);
extern void func_0038CE20(void *, void *, f32);
extern u128_00377118 D_L04_001E1AD0[];
extern u128_00377118 D_L04_001E1AC0[];

/* Gets the beam-catching point of the held laser gadget (0.2 units in front of its origin) and
   its facing direction. Returns 0 when the gadget is not in play. Probably the Refractor. */
s32 func_L04_00377118(u128_00377118 *point, u128_00377118 *direction) {
    if (func_L01_00366FC8() == 0) {
        return 0;
    }
    func_0038CE20(point, D_L04_001E1AD0, 0.200000003f);
    vec_add_ab(point, point, D_L04_001E1AC0);
    *direction = D_L04_001E1AC0[1];
    return 1;
}
/* localdecomp:end func_L04_00377118 */
