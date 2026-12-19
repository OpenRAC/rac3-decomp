#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern s32 func_0016A488(s32 cause, s32 handler, s32 *count);
/* --- end of declarations from other files --- */

extern s32 func_00125F60(s32, s32);

/* localdecomp:start func_0016A488 */
s32 func_0016A488(s32 cause, s32 handler, s32 *count) {
    if (handler >= 0) {
        s32 result = func_00125F60(cause, handler);
        if (result > 0) {
            *count += result;
        }
    }
    return 0;
}
/* localdecomp:end func_0016A488 */
