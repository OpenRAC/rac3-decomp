#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern struct MpWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);

/* declared by functions of L39_00683718.c, which this file was cut from */

/* localdecomp:start func_L39_00683A30 */
extern u8 mp_text_row_vtable[];

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpTextRow *mp_text_row_init(struct MpTextRow *self, void *item) {
    mp_menu_widget_init(self, item);
    self->vtable = mp_text_row_vtable;
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->value_id = -1;
    self->value[0] = 0;
    self->font_mode = 0;
    self->colour = 0x8066CCFF;
    self->shrink_to_fit = 0;
    return self;
}
/* localdecomp:end func_L39_00683A30 */

/* localdecomp:start func_L39_00683A90 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_text_row_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_text_row_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00683A90 */

/* localdecomp:start func_L39_00683AB8 */
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

/*
 * Sets the alignment of all texts of the row. Returns 0 if it has none. Passes a style pair to
 * each of its three text elements (`gui_l01_element_set_alignment`).
 */
s32 mp_text_row_set_style(struct MpTextRow *self, s32 style, s32 vertical) {
    s32 result = 0;

    if (self->label_id != -1) {
        result = gui_l01_element_set_alignment(self->label_id, style, vertical);
    }
    if (self->label_shadow_id != -1) {
        result |= gui_l01_element_set_alignment(self->label_shadow_id, style, vertical);
    }
    if (self->value_id != -1) {
        result |= gui_l01_element_set_alignment(self->value_id, style, vertical);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683AB8 */

/* localdecomp:start func_L39_00683B50 */
/*
 * Sets the slide flag. When set, the value text slides into place when the row moves. Always
 * returns 1.
 */
s32 mp_text_row_set_slide(struct MpTextRow *self, s8 shrink_to_fit) {
    self->shrink_to_fit = shrink_to_fit;
    return 1;
}
/* localdecomp:end func_L39_00683B50 */

/* localdecomp:start func_L39_00683B60 */
extern s32 gui_element_get_rect_mp(s32);

/*
 * Reads the rectangle of the value. It is empty if there is none. Clears the four-word rectangle
 * out and, if the value text element exists, asks for its rectangle (`gui_element_get_rect_mp`).
 */
s32 mp_text_row_get_value_rect(struct MpTextRow *self, struct MpTextRowRecord8 *rect) {
    s32 result = 0;
    s32 value_id;

    rect->unk_08 = 0;
    rect->unk_0C = 0;
    rect->unk_00 = 0;
    rect->unk_04 = 0;
    value_id = self->value_id;
    if (value_id != -1) {
        result = gui_element_get_rect_mp(value_id);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683B60 */

/* localdecomp:start func_L39_00683BA8 */
s32 gui_element_set_size(s32, f32, f32);

/*
 * Sets the size of all texts of the widget. Returns 0 if it has none. Passes a size pair to each
 * of its three text elements through gui_element_set_size.
 */
s32 mp_text_row_set_size(struct MpTextRow *self, f32 width, f32 height) {
    s32 result;

    result = 0;
    if (self->label_id != -1) {
        result = gui_element_set_size(self->label_id, width, height);
    }
    if (self->label_shadow_id != -1) {
        result |= gui_element_set_size(self->label_shadow_id, width, height);
    }
    if (self->value_id != -1) {
        result |= gui_element_set_size(self->value_id, width, height);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683BA8 */

/* localdecomp:start func_L39_00683C40 */
s32 gui_element_set_flags(s32, s32, s32);

/*
 * Sets the flags of all texts of the row. Returns 0 if it has none. Sets flags (mask arg1, value
 * arg2) on its three text elements with gui_element_set_flags.
 */
s32 mp_text_row_set_flags(struct MpTextRow *self, s32 mask, s32 value) {
    s32 result;

    result = 0;
    if (self->label_id != -1) {
        result = gui_element_set_flags(self->label_id, mask, value);
    }
    if (self->label_shadow_id != -1) {
        result |= gui_element_set_flags(self->label_shadow_id, mask, value);
    }
    if (self->value_id != -1) {
        result |= gui_element_set_flags(self->value_id, mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683C40 */

/* localdecomp:start func_L39_00683CD8 */
/* Sets the value colour. Always returns 1. */
s32 mp_text_row_set_colour(struct MpTextRow *self, s32 colour) {
    self->colour = colour;
    return 1;
}
/* localdecomp:end func_L39_00683CD8 */

/* localdecomp:start func_L39_00683CE8 */
extern void mp_strncpy(u8 *, s32, s32);
extern s32 mp_strlen(u8 *);
extern void font_select(s32);
extern s32 font_string_width(u8 *, s32, f32);
extern f32 mp_text_screen_width;
__asm__(".extern D_L39_00245C38, 16");

/*
 * Sets the value of a text row. Copies text into the value string (at most 0x4F characters), cuts
 * trailing spaces, and, when clipping is on, appends '...' until the text fits the clip width in
 * the current font.
 */
void mp_text_row_set_value(struct MpTextRow *self, s32 text) {
    s32 i;
    s32 len;

    mp_strncpy(self->value, text, 0x50);
    self->value[79] = 0;
    i = mp_strlen(self->value);
    if (i != 0) {
        i--;
        while (self->value[i] == ' ' && !(self->value[(i > 0) * (i - 1)] & 0x80)) {
            i--;
        }
        self->value[i + 1] = 0;
    }
    if (self->clipping != 0) {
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
__asm__(".extern D_L39_00245C38, 16");

/*
 * Sets the value of a text row. Like mp_text_row_set_value (`mp_text_row_set_value`) but keeps
 * trailing spaces: copies text into the value string and only clips with '...' when it is too
 * wide.
 */
void mp_text_row_set_value_raw(struct MpTextRow *self, s32 text) {
    s32 len;

    ((u8 *(*)(u8 *, s32, s32))mp_strncpy)(self->value, text, 0x50);
    self->value[79] = 0;
    if (self->clipping != 0) {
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
