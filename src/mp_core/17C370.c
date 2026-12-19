#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_0017C370(void);
/* --- end of declarations from other files --- */

extern u32 D_001A30D0;
extern u32 D_001A30D4;
extern u32 func_0017C360(void);

/* localdecomp:start func_0017C370 */
u32 func_0017C370(void) {
    u32 now = func_0017C360();
    s32 elapsed;
    u32 periods;

    if (D_001A30D0 == 1 && D_001A30D4 == 0) {
        D_001A30D4 = now;
    }
    elapsed = now - D_001A30D4;
    if (elapsed > 0x47FFF) {
        periods = (u32)elapsed / 0x48000;
        D_001A30D0 += periods;
        D_001A30D4 += periods * 0x48000;
    } else if (elapsed < 0) {
        D_001A30D0 += (u32)elapsed / 0x48000;
        D_001A30D4 = now;
    }
    return D_001A30D0 ? D_001A30D0 : 1;
}
/* localdecomp:end func_0017C370 */
