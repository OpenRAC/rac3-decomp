#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139048 */
extern s32 func_00126280(s32);
extern s32 func_00129E18();
extern int func_00126280();
extern s32 D_001A0E00_00139048[];
extern u8 D_001A1780_00139048[];
extern s32 D_0019FC2C_00139048[];

s32 func_00139048(void) {
    s32 r;
    s32 *rb;
    s32 v;

    if (func_001385F0(3) == 0) {
        return -1;
    }
    rb = (s32 *)D_001A0E00_00139048;
    r = func_00129E18(D_001A1780_00139048, 4, 0, 0, 0, rb, 4, 0, 0);
    if (r < 0) {
        func_00126280(D_0019FC2C_00139048[0]);
        return -1;
    }
    v = *(s32 *)((u32)rb | 0x20000000);
    func_00126280(D_0019FC2C_00139048[0]);
    return v;
}
/* localdecomp:end func_00139048 */
