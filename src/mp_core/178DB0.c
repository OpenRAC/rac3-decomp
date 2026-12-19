#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 D_001A30CC;
extern u32 func_0017C370(void);

/* localdecomp:start func_00178DB0 */
u32 func_00178DB0(void) {
    if (!D_001A30CC) {
        D_001A30CC = func_0017C370();
    }
    D_001A30CC = D_001A30CC * 214013u + 2531011u;
    return ((s32)D_001A30CC >> 16) & 0x7FFF;
}
/* localdecomp:end func_00178DB0 */
