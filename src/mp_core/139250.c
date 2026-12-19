#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139250 */
extern s32 D_001A1240;
extern s32 D_001A17A8;
extern s32 D_001A17AC;
extern s32 D_001A17B0;
extern u8 D_001A0E00[];
extern u8 D_001A1780[];
extern s32 D_0019FC2C_00139250;
extern s32 func_001385F0(s32);
extern void func_001293E0(void *, s32);
extern s32 func_00129E18();
extern s32 func_00126280(s32);

s32 func_00139250(s32 arg)
{
    s32 *buf = &D_001A1240;
    s32 r;

    if (func_001385F0(0x22) == 0) {
        return 0;
    }
    *buf = arg;
    func_001293E0(buf, 4);
    if (func_00129E18(D_001A1780, D_001A17A8, 0, buf, D_001A17AC, D_001A0E00, D_001A17B0, 0, 0) < 0) {
        func_00126280(D_0019FC2C_00139250);
        return 0;
    }
    r = *(s32 *)((u32)D_001A0E00 | 0x20000000);
    func_00126280(D_0019FC2C_00139250);
    return r;
}
/* localdecomp:end func_00139250 */
