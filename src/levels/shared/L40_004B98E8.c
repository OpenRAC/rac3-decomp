#include "common.h"

/* localdecomp:start func_L39_005E7248 */
extern s32 D_L40_00243B78;
extern s32 D_L40_00243B7C;
extern u8 D_L40_00243BE0[];
extern u8 D_L40_00243BF0[];
extern u8 D_001A5815[];
extern u8 D_001A5816[];
extern s32 func_L01_00517688(void);
extern s32 func_003B9BD0(s32);
extern s32 func_L39_005E7FF8(void *, s32, s32);
extern s32 func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);

/* Rewrites the labels of the two on/off option rows of the current screen's menu, when they are
   shown (row index not negative): the first follows the help message setting D_001A5815, the
   second D_001A5816. */
void func_L39_005E7248(void) {
    s32 context = 0;

    switch (func_L01_00517688()) {
    case 0:
        break;
    case 1:
        context = 1;
        break;
    case 2:
        context = 2;
        break;
    case 3:
        context = 3;
        break;
    }
    if (D_L40_00243B78 >= 0) {
        u8 *cell_text = (u8 *)func_L39_005E7FF8((void *)func_003B9BD0(context), 0, D_L40_00243B78);
        u8 *format = D_L40_00243BE0;
        s32 label_text = func_00381FF0(0x142);
        s32 option_text = func_00381FF0(0x18E);
        s32 state_text;
        if (D_001A5815[0] != 0) {
            state_text = func_00381FF0(0x175);
        } else {
            state_text = func_00381FF0(0x176);
        }
        func_00120048(cell_text, format, label_text, option_text, state_text);
    }
    if (D_L40_00243B7C >= 0) {
        u8 *cell_text = (u8 *)func_L39_005E7FF8((void *)func_003B9BD0(context), 0, D_L40_00243B7C);
        u8 *format = D_L40_00243BF0;
        s32 label_text = func_00381FF0(0x148);
        s32 state_text;
        if (D_001A5816[0] != 0) {
            state_text = func_00381FF0(0x175);
        } else {
            state_text = func_00381FF0(0x176);
        }
        func_00120048(cell_text, format, label_text, state_text);
    }
}
/* localdecomp:end func_L39_005E7248 */
