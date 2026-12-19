#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012BAC8 */
extern s32 D_0019DDAC[];
extern u8 D_001C6B00[];
extern s32 D_001C6B40[];
extern s32 func_00129E18();

u32 func_0012BAC8(void) {
    s32 r;

    if (D_0019DDAC[0] < 0) {
        return 0;
    }
    r = func_00129E18(D_001C6B00, 6, 0, 0, 0, D_001C6B40, 4, 0, 0);
    if (r < 0) {
        return 0xFFFFFFFF;
    }
    return D_001C6B40[0];
}
/* localdecomp:end func_0012BAC8 */

/* localdecomp:start func_0012BB38 */
extern s32 func_00129E18();
extern s32 D_0019DDAC[];
extern u8 D_001C6B00[];
extern s32 D_001C6B40[];
u32 func_0012BB38(void) {
    if (D_0019DDAC[0] < 0) {
        return 0;
    }
    if (func_00129E18(D_001C6B00, 7, 0, 0, 0, D_001C6B40, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return D_001C6B40[0];
}
/* localdecomp:end func_0012BB38 */
