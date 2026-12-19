#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 D_001A2A48;
extern void func_00152820(u32 seed);

/* localdecomp:start func_0015EC80 */
void func_0015EC80(void) {
    if (!D_001A2A48) {
        D_001A2A48 = 1;
        func_00152820(0x35D2325);
    }
}
/* localdecomp:end func_0015EC80 */
