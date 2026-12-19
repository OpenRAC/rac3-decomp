#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_0012CD60(void);
extern void func_0012CDB0(void);
extern s32 func_0012DDE8(s32 value);

/* localdecomp:start func_0012DE88 */
s32 func_0012DE88(s32 value) {
    s32 disabled = func_0012CD60();
    s32 result = func_0012DDE8(value);

    if (disabled) {
        func_0012CDB0();
    }
    return result;
}
/* localdecomp:end func_0012DE88 */
