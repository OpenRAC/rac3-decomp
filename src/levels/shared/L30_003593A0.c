#include "common.h"

/* localdecomp:start func_L30_003593A0 */
extern s32 D_00142BC0[];
extern u8 D_L30_001E8DC0[];
extern void func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
/* Level 31 start-up: plays the level's opening scene unless its seen bit is already set, and
   marks the controller as waiting for it. */
void func_L30_003593A0(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    unsigned long seen_bits;
    *(s32 *)(vars + 164) = 0;
    seen_bits = D_00142BC0[0];
    if (!((seen_bits >> 1) & 1)) {
        func_00392B20(D_L30_001E8DC0, 33);
        func_00392C78(D_L30_001E8DC0);
        *(s32 *)(vars + 212) = 1;
    }
}
/* localdecomp:end func_L30_003593A0 */
