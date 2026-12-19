#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016AAD0();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern void func_0016C468(s32);
extern void func_0016A738(void);

/* localdecomp:start func_0016AAD0 */
s32 func_0016AAD0(s32 handle) {
    s32 result = func_0016A6F8();

    if (result) {
        return result;
    }
    func_0016C468(handle);
    func_0016A738();
    return 0;
}
/* localdecomp:end func_0016AAD0 */
