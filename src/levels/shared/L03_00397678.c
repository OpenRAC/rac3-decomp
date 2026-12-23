#include "common.h"

/* localdecomp:start func_L03_00397678 */
extern s32 D_L03_001DE2F8[2];

/* When a1 is 0, stores 12 in *a2 and returns the table at D_L03_001DE2F8; otherwise returns 0. */
s32 *func_L03_00397678(s32 a0, s32 a1, s32 *count) {
    if (a1 == 0) {
        *count = 12;
        return D_L03_001DE2F8;
    }
    return 0;
}
/* localdecomp:end func_L03_00397678 */
