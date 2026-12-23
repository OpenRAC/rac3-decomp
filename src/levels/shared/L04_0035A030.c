#include "common.h"

/* localdecomp:start func_L04_0035A030 */
extern s32 D_L04_001DD558[2];

/* When the second argument is 0, stores 8 in *a2 and returns the table D_L04_001DD558; otherwise
   returns 0. */
s32 *func_L04_0035A030(s32 a0, s32 a1, s32 *count) {
    if (a1 == 0) {
        *count = 8;
        return D_L04_001DD558;
    }
    return 0;
}
/* localdecomp:end func_L04_0035A030 */
