#include "common.h"

/* localdecomp:start func_L31_003A5A88 */
extern void func_L31_003A55A0(u8 *a0, s32 a1);
/* Returns the enemy to the state for its behavior mode: 0 walks (state 2), 1 goes to state 8 and
   2 idles (state 9). */
void func_L31_003A5A88(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 456) == 0) {
        func_L31_003A55A0(moby, 2);
    }
    if (*(s32 *)(vars + 456) == 1) {
        func_L31_003A55A0(moby, 8);
    }
    if (*(s32 *)(vars + 456) == 2) {
        func_L31_003A55A0(moby, 9);
    }
}
/* localdecomp:end func_L31_003A5A88 */
