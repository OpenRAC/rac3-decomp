#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern s32 func_0014B218(void *);

/* localdecomp:start func_0017E140 */
s32 func_0017E140(void) {
    s32 status;

    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    status = func_0014B218(D_001A30DC);
    D_001A30DC = 0;
    return status ? -3 : 0;
}
/* localdecomp:end func_0017E140 */
