#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 text_id;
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

/* localdecomp:start func_L39_00683718 */
/*
 * mp_button_forget_elements: Class method of the text button widget class (vtable
 * `mp_button_vtable`: elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style
 * +0x74): forgets the four elements (ids -1).
 */
typedef struct {
    char _p0[0x64];
    s32 text_id;
    s32 frame_id;
    s32 highlight_id;
    s32 shadow_id;
} MpButtonElementIds;

/* from rac4-decomp's func_L00_004F7328 */
void mp_button_forget_elements(MpButtonElementIds *self) {
    self->text_id = -1;
    self->frame_id = -1;
    self->highlight_id = -1;
    self->shadow_id = -1;
}
/* localdecomp:end func_L39_00683718 */

/* localdecomp:start func_L39_00683730 */
/*
 * mp_button_set_text_s32: Class method of the text button widget class (vtable `mp_button_vtable`:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74): calls
 * `gui_element_set_font` on the text element with arg1. Returns 0 when there is none.
 */
extern s32 gui_element_set_font(s32, s32);

s32 mp_button_set_text_s32(void *self, s32 value) {
    s32 text_id = *(s32 *)((u8 *)self + 0x64);

    if (text_id != -1) {
        return gui_element_set_font(text_id, value);
    }
    return 0;
}
/* localdecomp:end func_L39_00683730 */

/* localdecomp:start func_L39_00683760 */
/*
 * mp_button_hit_test: Class method of the text button widget class (vtable `mp_button_vtable`:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74): tests whether
 * the text element accepts the query arg1 (`gui_text_set_shrink_to_fit`) and, when arg1 is set, passes the
 * point (a, b) on to `gui_text_set_fit`. Returns 0 when there is no text element or it refused.
 */
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);

s32 mp_button_hit_test(MpButtonWidget *self, s32 enable, f32 max_width, f32 min_scale) {
    if (self->text_id != -1) {
        /* This turns shrink-to-fit on or off; `gui_text_set_fit` then sets the width the text must
           fit and the smallest scale it may shrink to. */
        if (gui_text_set_shrink_to_fit(self->text_id, enable) != 0) {
            if (enable != 0) {
                return gui_text_set_fit(self->text_id, max_width, min_scale);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00683760 */

/* localdecomp:start func_L39_006837E8 */
/*
 * mp_button_set_style: Class method of the text button widget class (vtable `mp_button_vtable`:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74): stores the
 * style (+0x74) and sets it on the text element (`gui_l01_element_set_alignment`). Returns 0 when there is
 * none.
 */
s32 mp_button_set_style(void *self, s32 style, s32 arg2) {
    s32 text_id;
    *(s32 *)((u8 *)self + 0x74) = style;
    text_id = *(s32 *)((u8 *)self + 0x64);
    if (text_id != -1) {
        return gui_l01_element_set_alignment(text_id, style, arg2);
    }
    return 0;
}
/* localdecomp:end func_L39_006837E8 */

/* localdecomp:start func_L39_00683818 */
/*
 * mp_button_set_flags: Class method of the text button widget class (vtable `mp_button_vtable`:
 * elements text +0x64, frame +0x68, highlight +0x6C, shadow +0x70, style +0x74): sets flags
 * (mask arg1, value arg2) on the text element with gui_element_set_flags. Returns 0 when there
 * is none.
 */
extern s32 gui_element_set_flags(s32, s32, s32);

s32 mp_button_set_flags(void *self, s32 mask, s32 value) {
    s32 text_id = *(s32 *)((u8 *)self + 0x64);

    if (text_id != -1) {
        return gui_element_set_flags(text_id, mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_00683818 */
