#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct MpToggleRowWidget {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} MpToggleRowWidget;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_006803A8 */
/*
 * mp_toggle_row_update: Per-frame update of the Yes/No toggle row class (vtable `mp_toggle_row_vtable`:
 * a label at +0x68, a separator at +0x6C and the value at +0x70). Hides all three elements when
 * the state at +4 is 0, otherwise shows them and picks the colour by state (2 grey 0x80808080,
 * 3 and others 0x8066CCFF, 4 and 5 highlighted 0x66D6EEFA). Places the label at the widget's
 * absolute position and the value one scale width to the right (+0x58), and the separator just
 * after the label (its width plus 0.005). The label gets the widget's text (+0x14) and the
 * value shows text 0x102B (Yes) when the byte at +0x64 is set and 0x102C (No) when not.
 */
s32 gui_element_set_text(s32, void *);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
void gui_element_get_rect_mp(s32, f32 *);
void *text_get(s32);

void mp_toggle_row_update(void *widget) {
    u8 *self = widget;
    u32 colour;
    s32 state;
    f32 x, y;
    f32 label_box[4];

    if (*(s32 *)(self + 0x68) == -1) {
        return;
    }
    if (*(s32 *)(self + 0x4) == 0) {
        gui_element_set_flags(*(s32 *)(self + 0x68), 1, 0);
        gui_element_set_flags(*(s32 *)(self + 0x6C), 1, 0);
        gui_element_set_flags(*(s32 *)(self + 0x70), 1, 0);
        return;
    }
    gui_element_set_flags(*(s32 *)(self + 0x68), 1, 1);
    gui_element_set_flags(*(s32 *)(self + 0x6C), 1, 1);
    gui_element_set_flags(*(s32 *)(self + 0x70), 1, 1);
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
    gui_element_set_position(*(s32 *)(self + 0x68), x, y);
    gui_element_set_position(*(s32 *)(self + 0x70), x + *(f32 *)(self + 0x58), y);
    gui_element_get_rect_mp(*(s32 *)(self + 0x68), label_box);
    x = label_box[2] + 0.005f;
    gui_element_set_position(*(s32 *)(self + 0x6C), x, y);
    gui_element_set_colour(*(s32 *)(self + 0x6C), colour);
    gui_element_set_colour(*(s32 *)(self + 0x68), colour);
    gui_element_set_colour(*(s32 *)(self + 0x70), colour);
    gui_element_set_text(*(s32 *)(self + 0x68), self + 0x14);
    if (*(u8 *)(self + 0x64)) {
        gui_element_set_text(*(s32 *)(self + 0x70), text_get(0x102B));
    } else {
        gui_element_set_text(*(s32 *)(self + 0x70), text_get(0x102C));
    }
}
/* localdecomp:end func_L39_006803A8 */
