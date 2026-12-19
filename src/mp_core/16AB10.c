#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016AB10();
/* --- end of declarations from other files --- */

extern u32 D_001A2AAC;
extern s32 func_0016A6F8(void);
extern void func_0016C468(s32);
extern void func_0016A738(void);

/* localdecomp:start func_0016AB10 */
s32 func_0016AB10(void) {
    s32 result;
    u32 i;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }

    for (i = 0; i < D_001A2AAC; i++)
        func_0016C468(i);

    func_0016A738();
    return 0;
}
/* localdecomp:end func_0016AB10 */
