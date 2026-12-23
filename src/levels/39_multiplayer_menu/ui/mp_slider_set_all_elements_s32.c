#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *vtable;
    s32 text_id;
    s32 frame_id;
    s32 highlight_id;
    s32 shadow_id;
    s32 style;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 style;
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
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);

/* localdecomp:start func_L39_00683420 */
/*
 * mp_slider_set_all_elements_s32: Class method of the slider widget class (vtable
 * `mp_slider_vtable`: minimum +0x78, maximum +0x7C, value +0x80, step +0x84): calls `gui_element_set_font`
 * on its first two elements with 1 when arg1 is 1, otherwise 2. Returns 1.
 */
extern s32 gui_element_set_font(s32, s32);

s32 mp_slider_set_all_elements_s32(u8 *self, s32 font_mode) {
    s32 mode = 2;

    if (font_mode == 1) {
        mode = 1;
    }
    if (*(s32 *)(self + 0x64) != -1) {
        gui_element_set_font(*(s32 *)(self + 0x64), mode);
    }
    if (*(s32 *)(self + 0x68) != -1) {
        gui_element_set_font(*(s32 *)(self + 0x68), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00683420 */

/* localdecomp:start func_L39_00683490 */
/*
 * mp_slider_set_flags: Class method of the slider widget class (vtable `mp_slider_vtable`: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): sets flags (mask arg1, value arg2) on its
 * first two elements with gui_element_set_flags. Returns 1 if any returned non-zero.
 */
s32 gui_element_set_flags(s32, s32, s32);

s32 mp_slider_set_flags(void *self, s32 mask, s32 value) {
    s32 result = 0;

    if (*(s32 *)((u8 *)self + 0x64) != -1) {
        result = gui_element_set_flags(*(s32 *)((u8 *)self + 0x64), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0x68) != -1) {
        result |= gui_element_set_flags(*(s32 *)((u8 *)self + 0x68), mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683490 */

/* localdecomp:start func_L39_00683510 */
/*
 * mp_slider_set_value: Class method of the slider widget class (vtable `mp_slider_vtable`: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): sets the value, clamped to the minimum and
 * maximum.
 */
void mp_slider_set_value(void *self, s32 value) {
    s32 limit;

    limit = *(s32 *)((u8 *)self + 0x7C);
    *(s32 *)((u8 *)self + 0x80) = value;
    if ((limit < value) || (limit = (*(s32 *)((u8 *)self + 0x78)), ((value < limit) != 0))) {
        *(s32 *)((u8 *)self + 0x80) = limit;
    }
}
/* localdecomp:end func_L39_00683510 */

/* localdecomp:start func_L39_00683540 */
/*
 * mp_slider_get_value: Class method of the slider widget class (vtable `mp_slider_vtable`: minimum
 * +0x78, maximum +0x7C, value +0x80, step +0x84): returns the current value (+0x80).
 */
s32 mp_slider_get_value(void *self) {
    return (*(s32 *)((u8 *)self + 0x80));
}
/* localdecomp:end func_L39_00683540 */

LINKER_REMNANT("asm/levels", func_L39_00683548);

/* localdecomp:start func_L39_00683550 */
/*
 * mp_button_init: Constructor of the text button widget class (vtable `mp_button_vtable`: elements
 * text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74). Runs the base
 * constructor, sets the vtable, clears the four element ids and takes the style from the item
 * description (+0x48).
 */
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
extern u8 mp_button_vtable[];

MpButtonWidget *mp_button_init(MpButtonWidget *self, MpButtonItem *item) {
    mp_menu_widget_init(self, item);
    self->vtable = mp_button_vtable;
    self->text_id = -1;
    self->frame_id = -1;
    self->highlight_id = -1;
    self->shadow_id = -1;
    self->style = item->style;
    return self;
}
/* localdecomp:end func_L39_00683550 */

/* localdecomp:start func_L39_006835B0 */
/*
 * mp_button_destroy: Destructor of the text button widget class (vtable `mp_button_vtable`:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74): sets the
 * vtable and runs the base destructor.
 */
extern u8 mp_button_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_button_destroy(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = mp_button_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_006835B0 */
