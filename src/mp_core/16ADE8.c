#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016ADE8();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);

/* localdecomp:start func_0016ADE8 */
s32 func_0016ADE8(void) {
    s32 status = func_0016A6F8();

    if (!status) {
        func_0016A738();
        return 3;
    }
    return status;
}
/* localdecomp:end func_0016ADE8 */
