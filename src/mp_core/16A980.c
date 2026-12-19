#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016A980();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern s32 func_0016B5C8(void);
extern void func_0016A738(void);

/* localdecomp:start func_0016A980 */
s32 func_0016A980(void) {
    s32 result = func_0016A6F8();

    if (result) {
        return result;
    }
    result = func_0016B5C8();
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016A980 */
