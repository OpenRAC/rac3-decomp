#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160FB0(void);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern s32 D_001A2A5C;
extern s32 D_001A2A60;
extern s32 D_001A2A64;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void func_00192460(s32);
extern void func_00148C20(void *, s32, s32, s32);
extern s32 func_00148D70(void *, s32 *);
extern void func_00149DD8(void *, void *);
extern s32 func_00161BC8(void);
extern s32 func_00161D18(s32 *);
extern s32 func_00161D90(s32 *);

/* localdecomp:start func_00160FB0 */
s32 func_00160FB0(void) {
    s32 result;

    if (D_001A2A58 != 0) {
        return 4;
    }

    func_00192460(0);
    func_00148C20(D_001D3CC0, 0x800, 0x2000, 0x20);
    if (func_00148D70(D_001D3CC0, (s32 *)D_001D3D00) < 0) {
        return 1;
    }

    func_00149DD8(D_001D3CC0, D_001D3D00);
    result = func_00161BC8();
    if (result != 0) {
        return result;
    }
    if (D_001A2A64 < 0) {
        return 1;
    }

    result = func_00161D18(&D_001A2A5C);
    if (result != 0) {
        return result;
    }
    result = func_00161D90(&D_001A2A60);
    if (result != 0) {
        return result;
    }

    D_001A2A58 = 1;
    return 0;
}
/* localdecomp:end func_00160FB0 */
