#include "common.h"

/* localdecomp:start func_L39_0059A1F0 */
/*
 * Returns the 16-bit value at D_L39_0025F4C4. The only caller (func_L39_0068BA10) moves the
 * menu to state 6 when it is 2 and to state 7 otherwise.
 */
extern s16 D_L39_0025F4C4[];

s16 func_L39_0059A1F0(void) {
    return D_L39_0025F4C4[0];
}
/* localdecomp:end func_L39_0059A1F0 */
