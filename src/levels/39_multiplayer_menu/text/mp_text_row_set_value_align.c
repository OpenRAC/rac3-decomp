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
extern s32 gui_element_set_font(s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00684130 */
/*
 * mp_text_row_set_value_align: Class method of the text row widget class (vtable
 * `mp_text_row_vtable`: a name at +0x14 and a value string at +0x64, drawn by three text elements:
 * name +0xB4, name shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag
 * +0xCC): maps arg1 (-1, 0, 1, otherwise unchanged) to the alignment code 1, 3, 2 and passes it
 * to the value text element.
 */
void mp_text_row_set_value_align(u8 *self, s32 align) {
    s32 code;

    switch (align) {
    case -1:
        code = 1;
        break;
    case 0:
        code = 3;
        break;
    case 1:
        code = 2;
        break;
    default:
        code = align;
        break;
    }
    if (*(s32 *)(self + 0xBC) != -1) {
        gui_l01_element_set_alignment(*(s32 *)(self + 0xBC), code, 3);
    }
}
/* localdecomp:end func_L39_00684130 */

/* localdecomp:start func_L39_00684190 */
/*
 * mp_text_row_set_font_mode: Class method of the text row widget class (vtable `mp_text_row_vtable`:
 * a name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): stores the
 * font mode (+0xC4) and applies it (1 when it is 1, else 2) to the three text elements. Returns
 * 1.
 */
extern s32 gui_element_set_font(s32, s32);
s32 mp_text_row_set_font_mode(s8 *self, s32 font_mode) {
    s32 mode;
    *(s32 *)(self + 0xC4) = font_mode;
    mode = (font_mode == 1) ? 1 : 2;
    if (*(s32 *)(self + 0xB4) != -1) {
        gui_element_set_font(*(s32 *)(self + 0xB4), mode);
    }
    if (*(s32 *)(self + 0xB8) != -1) {
        gui_element_set_font(*(s32 *)(self + 0xB8), mode);
    }
    if (*(s32 *)(self + 0xBC) != -1) {
        gui_element_set_font(*(s32 *)(self + 0xBC), mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00684190 */

/* localdecomp:start func_L39_00684218 */
/*
 * mp_text_row_forget_elements: Class method of the text row widget class (vtable
 * `mp_text_row_vtable`: a name at +0x14 and a value string at +0x64, drawn by three text elements:
 * name +0xB4, name shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag
 * +0xCC): forgets the three text elements (ids -1).
 */
typedef struct {
    char _p0[0xB4];
    s32 name_id;
    s32 name_shadow_id;
    s32 value_id;
} MpTextRowElementIds;

/* from rac4-decomp's func_L00_0053BEF0 */
void mp_text_row_forget_elements(MpTextRowElementIds *self) {
    self->name_id = -1;
    self->name_shadow_id = -1;
    self->value_id = -1;
}
/* localdecomp:end func_L39_00684218 */
