#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012B9B0 */
extern s32 D_0019DDAC_0012B9B0[];
extern s32 D_001C6B80_0012B9B0[];
extern s32 D_001C6B00_0012B9B0[];
extern s32 D_001C6B40_0012B9B0[];
extern s32 func_00129E18();

s32 func_0012B9B0(s32 a0, s32 a1, s32 a2) {
    s32 r;
    if (D_0019DDAC_0012B9B0[0] < 0) {
        return 0;
    }
    D_001C6B80_0012B9B0[0] = a1;
    D_001C6B80_0012B9B0[1] = a0;
    D_001C6B80_0012B9B0[2] = a2;
    r = func_00129E18(D_001C6B00_0012B9B0, 4, 0, D_001C6B80_0012B9B0, 0xC, D_001C6B40_0012B9B0, 4, 0, 0);
    if (r >= 0) {
        return D_001C6B40_0012B9B0[0];
    }
    return 0;
}
/* localdecomp:end func_0012B9B0 */
