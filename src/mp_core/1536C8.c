#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeClockState D_001D2218;
extern u8 D_001A27DD;
extern u32 func_001536B8(void);

/* localdecomp:start func_001536C8 */
s32 func_001536C8(void) {
    if (!D_001A27DD) {
        D_001D2218.seconds = 0;
        D_001D2218.cycles = 0;
        D_001D2218.microseconds = 0;
        D_001D2218.previous = func_001536B8();
        D_001A27DD = 1;
    }
    return 0;
}
/* localdecomp:end func_001536C8 */
