#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016AA80();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern s32 func_0016B620(void *, s32);

/* localdecomp:start func_0016AA80 */
s32 func_0016AA80(void *handle, s32 value) {
    s32 status = func_0016A6F8();
    s32 result;

    if (status) {
        return status;
    }
    result = func_0016B620(handle, value);
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016AA80 */
