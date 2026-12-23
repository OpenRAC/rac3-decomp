#include "common.h"

/* localdecomp:start func_L01_00492B50 */
extern s32 D_L01_001D8E78;
extern u8 *D_001D52FC[];
extern u8 D_L01_001D672C[];
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern void func_003BA4F8(s32, s32);
extern s32 func_003B97B0(void);
extern s32 func_003A5348(s32, s32, s32);
extern void func_00392DF0(s32, s32);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00493150(void);
extern void func_L01_00493078(s32, s32);
extern s32 func_L01_00498110_00492B50(void);
extern s32 func_L01_0047DAB0(void);
extern void func_L01_0047DAC8(void);
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_00492B50(s32);

/* Update callback of the D_L01_002EB498 list menu: runs the list and its buttons, or waits for a
   popup in state 1. Outside challenge mode Down is ignored on row 3. */
void func_L01_00492B50(s32 screen) {
    s32 state = D_L01_001D8E78;
    switch (state) {
    case 0: {
        s32 list;
        state = *(s32 *)(D_001D52FC[0] + 0x1C4);
        list = func_003B9BD0(0);
        if (func_003B9C58(list) == 3) {
            if (func_L01_0041A4F0() == 0 && (state & 0x4000)) {
                func_003A5348(3, 0, 0);
                state &= ~0x4000;
            }
        }
        list = func_003B9BD0(0);
        func_003BA4F8(list, state);
        func_L01_00493150();
        func_L01_00493078(screen, state);
        break;
    }
    case 1:
        if (func_003B97B0() == 0) {
            D_L01_001D8E78 = 0;
            if (func_L01_00498110_00492B50() == state) {
                func_00392DF0(-1, 1);
            }
        }
        break;
    }
    if (func_L01_0047DAB0() != 0) {
        func_L01_0047DAC8();
        func_L01_00516090_00492B50(screen);
        if (D_L01_001D672C[0] == 0) {
            func_L01_00517748(func_L01_0047EBE0());
        }
    }
}
/* localdecomp:end func_L01_00492B50 */
