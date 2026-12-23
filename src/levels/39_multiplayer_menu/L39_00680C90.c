#include "common.h"

typedef struct S_00680198 {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} S_00680198;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 func_L01_00516C78(s32, s32, s32);
s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

/* localdecomp:start func_L39_00680C90 */
/*
 * mp_choice_row_update: Per-frame update of the choice row class (vtable D_L39_0047B8A0; label,
 * separator and option text elements at +0x1470, +0x1474 and +0x1478). Hides the three elements
 * for state 0 (+4), otherwise shows them with a colour by state (2 grey 0x80808080, 3 and
 * others 0x8066CCFF, 4 and 5 highlighted 0x66D6EEFA). If the row has a label (+0x14 is not
 * empty) it is shown in the first element at the widget's absolute position and the separator
 * follows it (0.005 to the right). The option text, the name of the selected option (+0x68 plus
 * index times 0x50), goes at the widget position plus the value column offset (+0x58), or when
 * +0x147C is 0 right-anchored at the widget's own offset (+0x50) plus +0x58.
 */
s32 func_L01_00516FD8(s32, void *);
s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
s32 func_L01_00516470(s32, f32, f32);
s32 func_L01_00516C78(s32, s32, s32);
void func_L39_00611628(s32, void *);

void func_L39_00680C90(void *widget) {
    u8 *self = widget;
    u32 colour;
    s32 state;
    f32 x, y;
    f32 value_x, value_y;
    f32 label_box[4];

    if (*(s32 *)(self + 0x1470) == -1) {
        return;
    }
    if (*(s32 *)(self + 0x4) == 0) {
        func_L01_00516AA0(*(s32 *)(self + 0x1470), 1, 0);
        func_L01_00516AA0(*(s32 *)(self + 0x1474), 1, 0);
        func_L01_00516AA0(*(s32 *)(self + 0x1478), 1, 0);
        return;
    }
    func_L01_00516AA0(*(s32 *)(self + 0x1470), 1, 1);
    func_L01_00516AA0(*(s32 *)(self + 0x1474), 1, 1);
    func_L01_00516AA0(*(s32 *)(self + 0x1478), 1, 1);
    state = *(s32 *)(self + 0x4);
    if (state == 2) {
        colour = 0x80808080;
    } else if (state == 3) {
        colour = 0x8066CCFF;
    } else if (state == 4) {
        colour = 0x66D6EEFA;
    } else if (state == 5) {
        colour = 0x66D6EEFA;
    } else {
        colour = 0x8066CCFF;
    }
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)(self + 0x60) + 0x30))(self, &x, &y);
    label_box[2] = x;
    if (self[0x14] != 0) {
        func_L01_005170B8(*(s32 *)(self + 0x1470), colour);
        func_L01_00516FD8(*(s32 *)(self + 0x1470), self + 0x14);
        func_L01_00516470(*(s32 *)(self + 0x1470), x, y);
        func_L39_00611628(*(s32 *)(self + 0x1470), label_box);
        func_L01_00516470(*(s32 *)(self + 0x1474), label_box[2] + 0.005f, y);
        func_L01_005170B8(*(s32 *)(self + 0x1474), colour);
        label_box[2] = label_box[2] + 0.015f;
    }
    if (*(s32 *)(self + 0x147C) != 0) {
        (*(void (**)(void *, f32 *, f32 *))(*(u8 **)(self + 0x60) + 0x30))(self, &value_x, &value_y);
        func_L01_00516470(*(s32 *)(self + 0x1478), value_x + *(f32 *)(self + 0x58), value_y);
    } else {
        func_L01_00516C78(*(s32 *)(self + 0x1478), 2, 3);
        func_L01_00516470(*(s32 *)(self + 0x1478), *(f32 *)(self + 0x50) + *(f32 *)(self + 0x58), y);
    }
    func_L01_005170B8(*(s32 *)(self + 0x1478), colour);
    func_L01_00516FD8(*(s32 *)(self + 0x1478), self + 0x68 + *(s32 *)(self + 0x1468) * 0x50);
}
/* localdecomp:end func_L39_00680C90 */
