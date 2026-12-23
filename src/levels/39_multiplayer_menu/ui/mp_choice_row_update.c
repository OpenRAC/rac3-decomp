#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct MpToggleRowWidget {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} MpToggleRowWidget;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00680C90 */
/*
 * mp_choice_row_update: Per-frame update of the choice row class (vtable `mp_choice_row_vtable`; label,
 * separator and option text elements at +0x1470, +0x1474 and +0x1478). Hides the three elements
 * for state 0 (+4), otherwise shows them with a colour by state (2 grey 0x80808080, 3 and
 * others 0x8066CCFF, 4 and 5 highlighted 0x66D6EEFA). If the row has a label (+0x14 is not
 * empty) it is shown in the first element at the widget's absolute position and the separator
 * follows it (0.005 to the right). The option text, the name of the selected option (+0x68 plus
 * index times 0x50), goes at the widget position plus the value column offset (+0x58), or when
 * +0x147C is 0 right-anchored at the widget's own offset (+0x50) plus +0x58.
 */
s32 gui_element_set_text(s32, void *);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
void gui_element_get_rect_mp(s32, void *);

void mp_choice_row_update(void *widget) {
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
        gui_element_set_flags(*(s32 *)(self + 0x1470), 1, 0);
        gui_element_set_flags(*(s32 *)(self + 0x1474), 1, 0);
        gui_element_set_flags(*(s32 *)(self + 0x1478), 1, 0);
        return;
    }
    gui_element_set_flags(*(s32 *)(self + 0x1470), 1, 1);
    gui_element_set_flags(*(s32 *)(self + 0x1474), 1, 1);
    gui_element_set_flags(*(s32 *)(self + 0x1478), 1, 1);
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
        gui_element_set_colour(*(s32 *)(self + 0x1470), colour);
        gui_element_set_text(*(s32 *)(self + 0x1470), self + 0x14);
        gui_element_set_position(*(s32 *)(self + 0x1470), x, y);
        gui_element_get_rect_mp(*(s32 *)(self + 0x1470), label_box);
        gui_element_set_position(*(s32 *)(self + 0x1474), label_box[2] + 0.005f, y);
        gui_element_set_colour(*(s32 *)(self + 0x1474), colour);
        label_box[2] = label_box[2] + 0.015f;
    }
    if (*(s32 *)(self + 0x147C) != 0) {
        (*(void (**)(void *, f32 *, f32 *))(*(u8 **)(self + 0x60) + 0x30))(self, &value_x, &value_y);
        gui_element_set_position(*(s32 *)(self + 0x1478), value_x + *(f32 *)(self + 0x58), value_y);
    } else {
        gui_l01_element_set_alignment(*(s32 *)(self + 0x1478), 2, 3);
        gui_element_set_position(*(s32 *)(self + 0x1478), *(f32 *)(self + 0x50) + *(f32 *)(self + 0x58), y);
    }
    gui_element_set_colour(*(s32 *)(self + 0x1478), colour);
    gui_element_set_text(*(s32 *)(self + 0x1478), self + 0x68 + *(s32 *)(self + 0x1468) * 0x50);
}
/* localdecomp:end func_L39_00680C90 */
