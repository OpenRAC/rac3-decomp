#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139328 */
extern s32 func_00126280(s32);
extern int func_00126280();
extern u8 D_001A1780[];
extern int func_001385F0(int n);
extern s32 func_001385F0(s32);

typedef struct {
    u8 b[8];
} Clock_12BE28;

extern u8 D_001A0E00[];
extern s32 D_0019FC2C_00139328;
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_00139328(Clock_12BE28 *clock) {
    s32 r;

    if (func_001385F0(0xF) == 0) {
        return 0;
    }
    if (func_00129E18(&D_001A1780, 1, 0, 0, 0, D_001A0E00, 0x10, 0, 0) < 0) {
        func_00126280(D_0019FC2C_00139328);
        return 0;
    }
    *clock = *(Clock_12BE28 *)((u32)(D_001A0E00 + 4) | 0x20000000);
    r = *(s32 *)((u32)D_001A0E00 | 0x20000000);
    func_00126280(D_0019FC2C_00139328);
    return r;
}
/* localdecomp:end func_00139328 */
TEXT_FILL(1);
