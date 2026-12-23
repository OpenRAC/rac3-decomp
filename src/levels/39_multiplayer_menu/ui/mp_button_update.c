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
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);

/* declared by functions of L39_00683718.c, which this file was cut from */
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00683848 */
/*
 * mp_button_update: Per-frame update of the text button widget class (vtable `mp_button_vtable`:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74). Shows or hides
 * its four elements with the widget state. When visible, puts the widget's name text (+0x14) at
 * its position in gold (0x8066CCFF) with the style, reads the text's rectangle
 * (`gui_element_get_rect_mp`), and sizes and centres the frame and highlight on it, 0.022 larger on
 * each side, with the shadow offset by 0.008 and 0.01.
 */
#include "vu0.h"
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_get_rect_mp(s32);

void mp_button_update(void *self) {
    f32 text_rect[4];
    f32 pos[2];
    f32 x, y, width, height;

    if (*(s32 *)((u8 *)self + 0x68) == -1) {
        return;
    }
    gui_element_set_flags(*(s32 *)((u8 *)self + 0x64), 1, *(s32 *)((u8 *)self + 0x4) != 0);
    gui_element_set_flags(*(s32 *)((u8 *)self + 0x68), 1, *(s32 *)((u8 *)self + 0x4) != 0);
    gui_element_set_flags(*(s32 *)((u8 *)self + 0x6C), 1, *(s32 *)((u8 *)self + 0x4) != 0);
    gui_element_set_flags(*(s32 *)((u8 *)self + 0x70), 1, *(s32 *)((u8 *)self + 0x4) != 0);
    if (*(s32 *)((u8 *)self + 0x4) == 0) {
        return;
    }
    (*(s32 (**)(void *, void *, void *))((u8 *)(*(void **)((u8 *)self + 0x60)) + 0x30))(self, pos, &pos[1]);
    gui_element_set_position(*(s32 *)((u8 *)self + 0x64), pos[0], pos[1]);
    gui_element_set_text(*(s32 *)((u8 *)self + 0x64), (s32)((u8 *)self + 0x14));
    gui_element_set_colour(*(s32 *)((u8 *)self + 0x64), 0x8066CCFF);
    gui_element_set_font(*(s32 *)((u8 *)self + 0x64), 1);
    gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x64), *(s32 *)((u8 *)self + 0x74), 3);
    ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(*(s32 *)((u8 *)self + 0x64), text_rect);
    x = (text_rect[2] + text_rect[0]) * 0.5f;
    y = (text_rect[3] + text_rect[1]) * 0.5f + -0.003f;
    width = fabs_asm(text_rect[2] - text_rect[0]) + 0.022f;
    height = fabs_asm(text_rect[3] - text_rect[1]) + 0.022f;
    gui_element_set_position(*(s32 *)((u8 *)self + 0x68), x, y);
    gui_element_set_position(*(s32 *)((u8 *)self + 0x6C), x, y);
    gui_element_set_position(*(s32 *)((u8 *)self + 0x70), x + 0.008f, y + 0.01f);
    gui_element_set_size(*(s32 *)((u8 *)self + 0x68), width, height);
    gui_element_set_size(*(s32 *)((u8 *)self + 0x6C), width, height);
    gui_element_set_size(*(s32 *)((u8 *)self + 0x70), width, height);
}
/* localdecomp:end func_L39_00683848 */
