#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A3124;
extern s32 func_00183B08(char *, s32, s32, char *);

/* localdecomp:start func_0017F2E0 */
s32 func_0017F2E0(char *entry, s32 data, char *context) {
    entry[0x10] = 0;
    context[0x14] = 0;
    func_00183B08(entry, D_001A3124, data, context);
    if (D_001A3124 >= 999) {
        D_001A3124 = 0;
    } else {
        D_001A3124++;
    }
    return 0;
}
/* localdecomp:end func_0017F2E0 */
TEXT_PADDING(8);
