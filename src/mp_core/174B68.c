#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A30C0;
extern s32 D_001A30BC;

/* localdecomp:start func_00174B68 */
s32 func_00174B68(void) {
    if (D_001A30C0 == 1) {
        D_001A30BC = 0;
    }
    D_001A30C0--;
    return 0;
}
/* localdecomp:end func_00174B68 */
