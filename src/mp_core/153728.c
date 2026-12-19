#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00153728(void);
/* --- end of declarations from other files --- */

extern DmeClockState D_001D2218;
extern u8 D_001A27DD;
extern u32 func_001536B8(void);
extern s32 func_001536C8(void);

/* localdecomp:start func_00153728 */
s32 func_00153728(void) {
    u32 now;
    u32 delta;

    if (!D_001A27DD) {
        if (func_001536C8()) {
            return 1;
        }
    }
    now = func_001536B8();
    delta = now - D_001D2218.previous;
    D_001D2218.previous = now;
    if (delta) {
        D_001D2218.cycles += delta;
        while (D_001D2218.cycles > 294912000) {
            D_001D2218.seconds++;
            D_001D2218.cycles -= 294912000;
        }
        D_001D2218.microseconds = D_001D2218.cycles * (1000000.0f / 294912000.0f);
    }
    return 0;
}
/* localdecomp:end func_00153728 */
