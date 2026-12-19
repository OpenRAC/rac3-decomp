#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_0019DDAC;
extern u8 D_001C6B00[64];
extern s32 D_001C6B40;
extern s32 D_001C6B80;
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_0012BA30 */
s32 func_0012BA30(s32 value) {
    if (D_0019DDAC < 0) {
        return 0;
    }

    D_001C6B80 = value;
    if (func_00129E18(D_001C6B00, 2, 0, &D_001C6B80, 4, &D_001C6B40, 4, 0, 0) < 0) {
        return -1;
    }

    return D_001C6B40;
}
/* localdecomp:end func_0012BA30 */
