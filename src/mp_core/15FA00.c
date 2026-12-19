#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0015FA00();
/* --- end of declarations from other files --- */

extern s32 D_001A2A50;
extern u8 D_001D3A18[0x220];
extern s32 func_00160FB0(void);
extern void func_00160D28(void);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0015FA00 */
s32 func_0015FA00(void) {
    s32 result;

    if (D_001A2A50 == 0) {
        result = func_00160FB0();
        if (result != 0) {
            return result;
        }
        func_00160D28();
        func_0011D534(D_001D3A18, 0, sizeof(D_001D3A18));
    }
    D_001A2A50++;
    return 0;
}
/* localdecomp:end func_0015FA00 */
