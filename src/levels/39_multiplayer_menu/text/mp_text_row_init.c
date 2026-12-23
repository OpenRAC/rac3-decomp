#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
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
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);

/* declared by functions of L39_00683718.c, which this file was cut from */
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00683A30 */
/*
 * mp_text_row_init: Constructor of the text row widget class (vtable `mp_text_row_vtable`: a name at
 * +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name shadow
 * +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC). Runs the base
 * constructor, sets the vtable, clears the three element ids, the value string, the font mode
 * and the slide flag, and sets the value colour to gold (0x8066CCFF).
 */
extern u8 mp_text_row_vtable[];

void *mp_text_row_init(void *self, void *item) {
    mp_menu_widget_init(self, item);
    *(void **)((u8 *)self + 0x60) = mp_text_row_vtable;
    *(s32 *)((u8 *)self + 0xB4) = -1;
    *(s32 *)((u8 *)self + 0xB8) = -1;
    *(s32 *)((u8 *)self + 0xBC) = -1;
    *(u8 *)((u8 *)self + 0x64) = 0;
    *(s32 *)((u8 *)self + 0xC4) = 0;
    *(s32 *)((u8 *)self + 0xC8) = 0x8066CCFF;
    *(u8 *)((u8 *)self + 0xCC) = 0;
    return self;
}
/* localdecomp:end func_L39_00683A30 */

/* localdecomp:start func_L39_00683A90 */
/*
 * mp_text_row_destroy: Destructor of the text row widget class (vtable `mp_text_row_vtable`: a name
 * at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name shadow
 * +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): sets the vtable
 * and runs the base destructor.
 */
extern u8 mp_text_row_vtable[];
extern void mp_widget_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_text_row_destroy(void *widget, s32 flags)
{
    *(void **)((u8 *)widget + 96) = mp_text_row_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00683A90 */

/* localdecomp:start func_L39_00683AB8 */
/*
 * mp_text_row_set_style: Class method of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): passes a
 * style pair to each of its three text elements (`gui_l01_element_set_alignment`). Returns 1 if any returned
 * non-zero.
 */
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

s32 mp_text_row_set_style(void *self, s32 style, s32 arg2) {
    s32 result = 0;

    if (*(s32 *)((u8 *)self + 0xB4) != -1) {
        result = gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0xB4), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0xB8) != -1) {
        result |= gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0xB8), style, arg2);
    }
    if (*(s32 *)((u8 *)self + 0xBC) != -1) {
        result |= gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0xBC), style, arg2);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683AB8 */

/* localdecomp:start func_L39_00683B50 */
/*
 * mp_text_row_set_slide: Class method of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): sets the
 * slide flag (+0xCC). When set, the value text slides into place when the row moves. Always
 * returns 1.
 */
s32 mp_text_row_set_slide(void *self, s8 shrink_to_fit) {
    *(s8 *)((u8 *)self + 0xCC) = shrink_to_fit;
    return 1;
}
/* localdecomp:end func_L39_00683B50 */

/* localdecomp:start func_L39_00683B60 */
/*
 * mp_text_row_get_value_rect: Class method of the text row widget class (vtable `mp_text_row_vtable`:
 * a name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): clears the
 * four-word rectangle out and, if the value text element exists, asks for its rectangle
 * (`gui_element_get_rect_mp`). Returns 1 on success.
 */
extern s32 gui_element_get_rect_mp(s32);

s32 mp_text_row_get_value_rect(void *self, s32 *rect) {
    s32 result = 0;
    s32 value_id;

    rect[2] = 0;
    rect[3] = 0;
    rect[0] = 0;
    rect[1] = 0;
    value_id = *(s32 *)((u8 *)self + 0xBC);
    if (value_id != -1) {
        result = gui_element_get_rect_mp(value_id);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683B60 */

/* localdecomp:start func_L39_00683BA8 */
/*
 * mp_text_row_set_size: Class method of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): passes a
 * size pair to each of its three text elements through gui_element_set_size. Returns 1 if any
 * returned non-zero.
 */
s32 gui_element_set_size(s32, f32, f32);

s32 mp_text_row_set_size(void *self, f32 width, f32 height) {
    s32 result;

    result = 0;
    if (*(s32 *)((u8 *)self + 0xB4) != -1) {
        result = gui_element_set_size(*(s32 *)((u8 *)self + 0xB4), width, height);
    }
    if (*(s32 *)((u8 *)self + 0xB8) != -1) {
        result |= gui_element_set_size(*(s32 *)((u8 *)self + 0xB8), width, height);
    }
    if (*(s32 *)((u8 *)self + 0xBC) != -1) {
        result |= gui_element_set_size(*(s32 *)((u8 *)self + 0xBC), width, height);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683BA8 */

/* localdecomp:start func_L39_00683C40 */
/*
 * mp_text_row_set_flags: Class method of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): sets flags
 * (mask arg1, value arg2) on its three text elements with gui_element_set_flags. Returns 1 if
 * any returned non-zero.
 */
s32 gui_element_set_flags(s32, s32, s32);

s32 mp_text_row_set_flags(void *self, s32 mask, s32 value) {
    s32 result;

    result = 0;
    if (*(s32 *)((u8 *)self + 0xB4) != -1) {
        result = gui_element_set_flags(*(s32 *)((u8 *)self + 0xB4), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0xB8) != -1) {
        result |= gui_element_set_flags(*(s32 *)((u8 *)self + 0xB8), mask, value);
    }
    if (*(s32 *)((u8 *)self + 0xBC) != -1) {
        result |= gui_element_set_flags(*(s32 *)((u8 *)self + 0xBC), mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683C40 */

/* localdecomp:start func_L39_00683CD8 */
/*
 * mp_text_row_set_colour: Class method of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): sets the
 * value colour (+0xC8). Always returns 1.
 */
s32 mp_text_row_set_colour(void *self, s32 colour) {
    *(s32 *)((u8 *)self + 0xC8) = colour;
    return 1;
}
/* localdecomp:end func_L39_00683CD8 */

/* localdecomp:start func_L39_00683CE8 */
/*
 * mp_text_row_set_value: Class method of the text row widget class (vtable `mp_text_row_vtable`: a
 * name at +0x14 and a value string at +0x64, drawn by three text elements: name +0xB4, name
 * shadow +0xB8, value +0xBC; font mode +0xC4, value colour +0xC8, slide flag +0xCC): copies
 * text into the value string (at most 0x4F characters), cuts trailing spaces, and, when
 * clipping is on (+0x48), appends '...' until the text fits the clip width (+0x4C) in the
 * current font.
 */
typedef struct {
    u8 pad0[0x48];
    s32 clip_enabled;
    f32 clip_width;
    u8 pad50[0x14];
    u8 value[0x50];
    u8 padB4[0x10];
    s32 font_mode;
} MpTextRow;

extern void mp_strncpy(u8 *, s32, s32);
extern s32 mp_strlen(u8 *);
extern void font_select(s32);
extern s32 font_string_width(u8 *, s32, f32);
extern f32 mp_text_screen_width;
__asm__(".extern D_L39_00245C38, 16");

void mp_text_row_set_value(MpTextRow *self, s32 text) {
    s32 i;
    s32 len;

    mp_strncpy(self->value, text, 0x50);
    self->value[0x4F] = 0;
    i = mp_strlen(self->value);
    if (i != 0) {
        i--;
        while (self->value[i] == ' ' && !(self->value[(i > 0) * (i - 1)] & 0x80)) {
            i--;
        }
        self->value[i + 1] = 0;
    }
    if (self->clip_enabled != 0) {
        font_select(self->font_mode == 1);
        len = mp_strlen(self->value);
        if (self->clip_width < (f32)font_string_width(self->value, mp_strlen(self->value), 1.0f) * (1.0f / mp_text_screen_width)) {
            do {
                self->value[len - 1] = '.';
                self->value[len] = '.';
                self->value[len + 1] = '.';
                self->value[len + 2] = 0;
                len--;
            } while (self->clip_width < (f32)font_string_width(self->value, mp_strlen(self->value), 1.0f) * (1.0f / mp_text_screen_width));
        }
    }
}
/* localdecomp:end func_L39_00683CE8 */

/* localdecomp:start func_L39_00683EB8 */
/*
 * mp_text_row_set_value_raw: Like mp_text_row_set_value (`mp_text_row_set_value`) but keeps trailing
 * spaces: copies text into the value string and only clips with '...' when it is too wide.
 */
__asm__(".extern D_L39_00245C38, 16");

void mp_text_row_set_value_raw(MpTextRow *self, s32 text) {
    s32 len;

    ((u8 *(*)(u8 *, s32, s32))mp_strncpy)(self->value, text, 0x50);
    self->value[0x4F] = 0;
    if (self->clip_enabled != 0) {
        font_select(self->font_mode == 1);
        len = mp_strlen(self->value);
        if (self->clip_width < (f32)font_string_width(self->value, mp_strlen(self->value), 1.0f) * (1.0f / mp_text_screen_width)) {
            do {
                self->value[len - 1] = '.';
                self->value[len] = '.';
                self->value[len + 1] = '.';
                self->value[len + 2] = 0;
                len--;
            } while (self->clip_width < (f32)font_string_width(self->value, mp_strlen(self->value), 1.0f) * (1.0f / mp_text_screen_width));
        }
    }
}
/* localdecomp:end func_L39_00683EB8 */
