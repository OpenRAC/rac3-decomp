#include "common.h"

/* localdecomp:start func_L39_005A5AA0 */
extern int D_002403F8[] __attribute__((section(".sdata")));
extern int D_001A43E8[];

/* Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. */
void func_L39_005A5AA0(void) {
    if (D_001A43E8[0] != 2)
        D_002403F8[0] = 4;
}
/* localdecomp:end func_L39_005A5AA0 */
