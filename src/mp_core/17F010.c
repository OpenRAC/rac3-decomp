#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern s32 func_0017DFA8(s32, s32, s32, void *);

/* localdecomp:start func_0017F010 */
s32 func_0017F010(u8 *request) {
    request[0x10] = 0;
    request[0x5B] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    return func_0017DFA8(1, 0, 0x180, request) ? -5 : 0;
}
/* localdecomp:end func_0017F010 */
