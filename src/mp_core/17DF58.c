#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern char D_001A30E8[17];
extern s16 D_001A30D8_0017E480;
extern void *func_0011D534(void *, s32, u32);

LINKER_REMNANT("asm/mp_core/remnants", func_0017DF58);

/* localdecomp:start func_0017DF60 */
s32 func_0017DF60(void) {
    func_0011D534(D_001A30E8, 0, sizeof(D_001A30E8));
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    D_001A30D8_0017E480 = 0;
    return 0;
}
/* localdecomp:end func_0017DF60 */
