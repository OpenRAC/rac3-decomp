#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_get_rect_mp(s32);

/* localdecomp:start func_L39_00684230 */
/*
 * mp_text_row_update: Per-frame update of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC). Hides the
 * label elements first. With state 0 it hides the value too. Otherwise the colour comes from
 * the state (2 grey, 3 and the default the value colour +0xC8, 4 a pulse between gold and light
 * blue through `color_pulse_blend`, 5 light blue). The name text goes at the widget position with its
 * shadow just right of it. The value text goes at the widget position, or, when a value offset
 * is set (+0xC0), at the position plus that offset (+0x58), sliding over from the name's place
 * when the slide flag is set.
 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 color_pulse_blend(u32, u32, s32, s32, s32, s32);

void mp_text_row_update(void *self) {
    f32 rect[4];
    f32 x;
    f32 y;
    f32 value_x;
    f32 value_y;
    s32 colour;

    if (*(s32 *)((u8 *)self + 0xB4) == -1) {
        return;
    }
    gui_element_set_flags(*(s32 *)((u8 *)self + 0xB4), 1, 0);
    gui_element_set_flags(*(s32 *)((u8 *)self + 0xB8), 1, 0);
    if (*(s32 *)((u8 *)self + 0x4) == 0) {
        gui_element_set_flags(*(s32 *)((u8 *)self + 0xBC), 1, 0);
        return;
    }
    gui_element_set_flags(*(s32 *)((u8 *)self + 0xBC), 1, 1);
    if (*(s32 *)((u8 *)self + 0x4) == 2) {
        colour = 0x80808080;
    } else if (*(s32 *)((u8 *)self + 0x4) == 3) {
        colour = *(s32 *)((u8 *)self + 0xC8);
    } else if (*(s32 *)((u8 *)self + 0x4) == 4) {
        colour = color_pulse_blend(0x8066CCFF, 0x66D6EEFA, 0x25, 1, 0, 1);
    } else if (*(s32 *)((u8 *)self + 0x4) == 5) {
        colour = 0x66D6EEFA;
    } else {
        colour = *(s32 *)((u8 *)self + 0xC8);
    }
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)((u8 *)self + 0x60) + 0x30))(self, &x, &y);
    if (*((u8 *)self + 0x14) != 0) {
        gui_element_set_text(*(s32 *)((u8 *)self + 0xB4), (s32)((u8 *)self + 0x14));
        gui_element_set_position(*(s32 *)((u8 *)self + 0xB4), x, y);
        gui_element_set_colour(*(s32 *)((u8 *)self + 0xB4), colour);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(*(s32 *)((u8 *)self + 0xB4), rect);
        x = rect[2] + 0.005f;
        gui_element_set_position(*(s32 *)((u8 *)self + 0xB8), x, y);
        gui_element_set_colour(*(s32 *)((u8 *)self + 0xB8), colour);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(*(s32 *)((u8 *)self + 0xB8), rect);
        x = rect[2] + 0.005f;
        gui_element_set_flags(*(s32 *)((u8 *)self + 0xB4), 1, 1);
        gui_element_set_flags(*(s32 *)((u8 *)self + 0xB8), 1, 1);
    }
    if (*(s32 *)((u8 *)self + 0xC0) != 0) {
        (*(void (**)(void *, f32 *, f32 *))(*(u8 **)((u8 *)self + 0x60) + 0x30))(self, &value_x, &value_y);
        /* The byte at +0xCC turns on shrink-to-fit rather than a slide: `gui_text_set_fit` is given
           the width left for the value and the smallest scale. */
        if (*((u8 *)self + 0xCC) != 0) {
            if (gui_text_set_shrink_to_fit(*(s32 *)((u8 *)self + 0xBC), 1) != 0) {
                gui_text_set_fit(*(s32 *)((u8 *)self + 0xBC), value_x + *(f32 *)((u8 *)self + 0x58) - x, 0.0f);
            }
        }
        gui_element_set_position(*(s32 *)((u8 *)self + 0xBC), value_x + *(f32 *)((u8 *)self + 0x58), value_y);
    } else {
        gui_element_set_position(*(s32 *)((u8 *)self + 0xBC), x, y);
    }
    gui_element_set_text(*(s32 *)((u8 *)self + 0xBC), (s32)((u8 *)self + 0x64));
    gui_element_set_colour(*(s32 *)((u8 *)self + 0xBC), colour);
}
/* localdecomp:end func_L39_00684230 */
