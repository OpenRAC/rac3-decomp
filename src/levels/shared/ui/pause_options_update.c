#include "common.h"

/* localdecomp:start func_L01_00491938 */
extern s32 D_L01_001D8E20;
extern u8 *D_001D52FC[];
extern u8 D_L01_001D672C[];
extern s32 func_003B9BD0(s32);
extern void func_003BA4F8(s32, s32);
extern s32 func_003B97B0(void);
extern void func_00392DF0(s32, s32);
extern void func_0013D3C0(s32);
extern void func_L01_00492028(void);
extern void func_L01_00491E68(s32, s32);
extern void func_L01_00492458(void);
extern s32 func_L01_00498110_00491938(void);
extern s32 func_L01_0047DAB0(void);
extern void func_L01_0047DAC8(void);
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_00491938(s32);

/* Update callback of the pause options menu. State 0 runs the list; state 1 waits for the quit
   popup and, if confirmed, requests the level change out of the game. */
void func_L01_00491938(s32 screen) {
    s32 state = D_L01_001D8E20;
    switch (state) {
    case 0: {
        s32 list;
        /* The same variable now holds the pressed buttons. */
        state = *(s32 *)(D_001D52FC[0] + 0x1C4);
        list = func_003B9BD0(0);
        func_003BA4F8(list, state);
        func_L01_00492028();
        func_L01_00491E68(screen, state);
        func_L01_00492458();
        break;
    }
    case 1:
        if (func_003B97B0() == 0) {
            D_L01_001D8E20 = 0;
            if (func_L01_00498110_00491938() == state) {
                func_00392DF0(-1, 1);
                func_0013D3C0(8);
            }
        }
        break;
    }
    if (func_L01_0047DAB0() != 0) {
        func_L01_0047DAC8();
        func_L01_00516090_00491938(screen);
        if (D_L01_001D672C[0] == 0) {
            func_L01_00517748(func_L01_0047EBE0());
        }
    }
}
/* localdecomp:end func_L01_00491938 */
