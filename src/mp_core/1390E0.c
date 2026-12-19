#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_0019FC2C;
extern volatile s32 D_0019FC2C_001390E0;
extern volatile s32 D_0019FC60;
extern s32 D_001A0E00[];
extern u8 D_001A1780[];
extern s32 func_001385F0(s32);
extern s32 func_00126280(s32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_001390E0 */
s32 func_001390E0(void) {
    s32 *rb;
    s32 v;

    if (func_001385F0(0x1E) == 0)
        return 0;
    rb = D_001A0E00;
    D_0019FC60 = 8;
    if (func_00129E18(D_001A1780, 0x16, 0, 0, 0, rb, 4, 0, 0) < 0) {
        func_00126280(D_0019FC2C_001390E0);
        D_0019FC60 = 0;
        return 0;
    }
    D_0019FC60 = 0;
    v = *(s32 *)((u32)rb | 0x20000000);
    func_00126280(D_0019FC2C_001390E0);
    return v;
}
/* localdecomp:end func_001390E0 */
/* localdecomp:start func_00139198 */
s32 func_00139198(s32 *out) {
    s32 *rb;
    s32 v;

    if (func_001385F0(0x21) == 0)
        return 0;
    rb = D_001A0E00;
    if (func_00129E18(D_001A1780, 0x21, 0, 0, 0, rb, 8, 0, 0) < 0) {
        func_00126280(D_0019FC2C);
        return 0;
    }
    *out = *(s32 *)((u32)&rb[1] | 0x20000000);
    v = *(s32 *)((u32)rb | 0x20000000);
    func_00126280(D_0019FC2C);
    return v;
}
/* localdecomp:end func_00139198 */
TEXT_FILL(1);
