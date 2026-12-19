#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016ABD0();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern s32 func_0016C068(void);
extern void func_0016A738(void);

/* localdecomp:start func_0016ABD0 */
s32 func_0016ABD0(void) {
    s32 result = func_0016A6F8();

    if (result) {
        return result;
    }
    result = func_0016C068();
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016ABD0 */
