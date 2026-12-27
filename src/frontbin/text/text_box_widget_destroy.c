#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_widget_destroy.h"
#include "structs/frontbin_records.h"
#include "structs/shared_ui_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void text_box_widget_set_text();
extern s32 text_box_widget_get_line_spacing();
extern s32 text_box_widget_get_end_position();
extern void text_box_widget_set_start_delay(struct GuiTextBoxElement *, s32);
/* --- end of declarations from other files --- */

extern void text_box_widget_set_scroll_offset(struct GuiTextBoxElement *, s32, f32, f32);
extern s32 text_box_widget_set_alignment(struct GuiTextBoxElement *arg0, s32, s32);
extern void text_box_widget_set_second_text(struct GuiTextBoxElement *, s32, s16, s16, s32);
extern void text_box_widget_set_color(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_scale(struct GuiTextBoxElement *, f32);
extern void text_box_widget_set_line_spacing(struct GuiTextBoxElement *, f32);
extern void text_box_widget_set_font(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_scroll_speed(struct GuiTextBoxElement *, f32);
extern void text_box_widget_set_end_delay(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_flag(struct GuiTextBoxElement *, s32, s32);

/* declarations of 3ED988.c's earlier functions */
extern void gui_element_set_position_front(void *, f32, f32);
extern s32 *gui_manager_init();
void **gui_manager_pool(s32 *, s32);
extern void gui_element_set_position_front(void *p, f32 x, f32 y);


/* localdecomp:start func_003F08E0 */
s32 *gui_manager_init(s32 *);                  /* extern */
void **gui_manager_pool(s32 *, s32);           /* extern */
void operator_delete(void *);
extern u8 gui_object_vtable;
extern u8 text_box_widget_vtable;
/* Retail reaches `text_box_widget_vtable` through lui/addiu, so it must not be small data:
   an unsized array is never small data (docs/wiki/Matching-Patterns.md). */
extern CardScreenRecheckGuiManager gui_manager[];

/* Destroys a text box widget: returns its text settings to the allocator, restores the root
   vtable and frees the widget if bit 0 of flags is set. */
void text_box_widget_destroy(struct GuiTextBoxElement *widget, s32 flags) {
    s32 *gui;
    void **allocator;

    (widget->methods) = &text_box_widget_vtable;
    if (gui_manager->unk_04 != 0) {
        gui = (s32 *)gui_manager;
    } else {
        gui = gui_manager_init((s32 *)gui_manager);
    }
    allocator = gui_manager_pool(gui, 1);
    if (allocator != 0) {
        (*(s32 (**)(void **, s32))((u8 *)(*allocator) + 0xC))(allocator, ((s32)(widget)->content));
        (widget->content) = 0;
    }
    (widget->methods) = &gui_object_vtable;
    if (flags & 1) {
        operator_delete(widget);
    }
}
/* localdecomp:end func_003F08E0 */

/* localdecomp:start func_003F0980 */
/* Sets the text box's text color. */
void text_box_widget_set_color(struct GuiTextBoxElement *widget, s32 color) {
    widget->content->colour = color;
}
/* localdecomp:end func_003F0980 */

/* localdecomp:start func_003F0990 */
/* Restarts the text box's scrolling: state and vertical offset are cleared and the start delay
   is reloaded if flag 8 is set (else 0). */
void text_box_widget_reset_scroll(struct GuiTextBoxElement *widget) {
    struct GuiTextBoxContent *settings;
    s32 delay;
    (*(u8 **)&widget->content)[0x59] = 0;
    settings = widget->content;
    delay = 0;
    if (settings->flags & 8) delay = settings->start_delay;
    settings->scroll_timer = delay;
    (*(u8 **)&widget->content)[0x5A] = 0;
    *(s32 *)&((struct GuiTextBoxContent *)widget->content)->scroll_y = 0;
}
/* localdecomp:end func_003F0990 */

/* localdecomp:start func_003F09C8 */
extern void text_box_widget_reset_scroll();

typedef struct {
    /* 0x00 */ float cursor_x;
} TextBoxWidgetDestroyData;

typedef struct {
    /* 0x00 */ float cursor_y;
} TextBoxWidgetDestroyDataView;


/* Sets the text box's string. With flag 0x20, a different string also restarts the scrolling and
   invalidates the cached layout. */
void text_box_widget_set_text(struct GuiTextBoxElement *widget, s32 text) {
    struct GuiTextBoxContent *settings = widget->content;
    if (settings->text != text && (settings->flags & 0x20)) {
        text_box_widget_reset_scroll(widget);
        widget->height_valid = 0;
        widget->text_height = 0;
    }
    widget->content->text = text;
}
/* localdecomp:end func_003F09C8 */

/* localdecomp:start func_003F0A30 */
/* Sets the text box's text scale and invalidates the cached layout. */
void text_box_widget_set_scale(struct GuiTextBoxElement *widget, f32 scale) {
    struct GuiTextBoxContent *settings = widget->content;
    settings->scale = scale;
    widget->height_valid = 0;
    widget->text_height = 0;
}
/* localdecomp:end func_003F0A30 */

/* localdecomp:start func_003F0A48 */
/* Sets the text box's second string, the two values that go with it and its secondary color. */
void text_box_widget_set_second_text(struct GuiTextBoxElement *widget, s32 text, s16 value_18, s16 value_1a, s32 color) {
    widget->content->cursor_length = value_18;
    widget->content->cursor_text = text;
    widget->content->cursor_index = value_1a;
    widget->content->cursor_colour = color;
}
/* localdecomp:end func_003F0A48 */

/* localdecomp:start func_003F0A70 */
/* Sets the text box's line spacing and invalidates the cached layout. */
void text_box_widget_set_line_spacing(struct GuiTextBoxElement *widget, f32 spacing) {
    struct GuiTextBoxContent *settings = widget->content;
    settings->line_height = spacing;
    widget->height_valid = 0;
    widget->text_height = 0;
}
/* localdecomp:end func_003F0A70 */

/* localdecomp:start func_003F0A88 */
/* Stores the text box's line spacing in *a1 and returns 1. */
s32 text_box_widget_get_line_spacing(struct GuiTextBoxElement *widget, f32 *spacing) {
    struct GuiTextBoxContent *settings = widget->content;
    *spacing = settings->line_height;
    return 1;
}
/* localdecomp:end func_003F0A88 */

/* localdecomp:start func_003F0AA0 */
/* Stores the two floats the draw saves for the end of the text (probably where a cursor would
   go) in *a1 and *a2 and returns 1. */
s32 text_box_widget_get_end_position(u32 widget, u32 x, u32 y) {
    u32 settings;

    settings = (u32)((struct GuiTextBoxElement *)widget)->content;
    ((TextBoxWidgetDestroyData *)x)->cursor_x = ((struct GuiTextBoxContent *)settings)->cursor_x;

    settings = (u32)((struct GuiTextBoxElement *)widget)->content;
    ((TextBoxWidgetDestroyDataView *)y)->cursor_y = ((struct GuiTextBoxContent *)settings)->cursor_y;

    return 1;
}
/* localdecomp:end func_003F0AA0 */

/* localdecomp:start func_003F0AC0 */
/* Sets the text box's scroll offset, clears the scroll delay countdown, stops the automatic
   scroll if a is zero (state 1, else 0) and invalidates the cached layout. */
void text_box_widget_set_scroll_offset(struct GuiTextBoxElement *widget, s32 scroll_from_start, f32 x, f32 y) {
    widget->content->scroll_x = x;
    widget->content->scroll_y = y;
    widget->content->scroll_timer = 0;
    {
        u8 *settings = widget->content;
        if (scroll_from_start != 0) settings[0x59] = 0;
        else settings[0x59] = 1;
    }
    widget->height_valid = 0;
    widget->text_height = 0;
}
/* localdecomp:end func_003F0AC0 */

/* localdecomp:start func_003F0B00 */
/* Sets the text box's scroll speed per frame; the value is multiplied by 5/6, the 60 Hz to 50 Hz
   factor. */
void text_box_widget_set_scroll_speed(struct GuiTextBoxElement *widget, f32 speed) {
    widget->content->scroll_speed = speed * 0.8333333f;
}
/* localdecomp:end func_003F0B00 */

/* localdecomp:start func_003F0B20 */
/* Sets the delay before scrolling starts, converting 60 Hz frames to 50 Hz frames with rounding. */
void text_box_widget_set_start_delay(struct GuiTextBoxElement *widget, s32 frames) {
    widget->content->start_delay = (frames * 5 + 2) / 6;
}
/* localdecomp:end func_003F0B20 */

/* localdecomp:start func_003F0B48 */
/*
 * Sets the delay at the end of a scroll, converting 60 Hz frames to 50 Hz frames with rounding.
 * `text_box_widget_set_end_delay`.
 */
void text_box_widget_set_end_delay(struct GuiTextBoxElement *widget, s32 frames) {
    widget->content->end_delay = (frames * 5 + 2) / 6;
}
/* localdecomp:end func_003F0B48 */

/* localdecomp:start func_003F0B70 */
/* Sets or clears flag bits of the text box and invalidates the cached layout. Flags: 1 center
   horizontally, 2 align to the top (clear centers vertically), 4 scroll overflowing text, 8 wait
   before scrolling, 0x10 scroll mode, 0x20 restart on a new string, 0x40 scroll in from below. */
void text_box_widget_set_flag(struct GuiTextBoxElement *widget, s32 mask, s32 on) {
    if (on) widget->content->flags |= mask;
    else widget->content->flags &= ~mask;
    widget->height_valid = 0;
    widget->text_height = 0;
}
/* localdecomp:end func_003F0B70 */

LINKER_REMNANT("asm/remnants", func_003F0BB0);

/* localdecomp:start func_003F0BB8 */
/* Reads the text box's alignment: a is 1 for horizontally centered, b is 1 for vertically
   centered. */
void text_box_widget_get_alignment(struct GuiTextBoxElement *widget, s32 *center_x, s32 *center_y) {
    *center_x = widget->content->flags & 1;
    *center_y = ((widget->content->flags >> 1) ^ 1) & 1;
}
/* localdecomp:end func_003F0BB8 */

/* localdecomp:start func_003F0BE8 */
void text_box_widget_set_flag_003F0BE8(void *, s32, s32);

/* Sets the text box's alignment (0 or 1 per axis; 1 means centered) and invalidates the cached
   layout. Returns 0 if either value is out of range; a bad horizontal value then means left, a
   bad vertical one centered. */
s32 text_box_widget_set_alignment(struct GuiTextBoxElement *widget, s32 align_x, s32 align_y) {
    s32 center_x = 0;
    s32 valid = 1;
    s32 top_flag = 0;

    if (align_x != 0) {
        if (align_x == 1) {
            center_x = 1;
        } else {
            valid = 0;
        }
    }
    if (align_y == 0) {
        top_flag = 1;
    } else if (align_y != 1) {
        valid = 0;
    }
    text_box_widget_set_flag_003F0BE8(widget, 1, center_x);
    text_box_widget_set_flag_003F0BE8(widget, 2, top_flag);
    widget->height_valid = 0;
    widget->text_height = 0;
    return valid;
}
/* localdecomp:end func_003F0BE8 */

/* localdecomp:start func_003F0C78 */
/* Moves the text box's position to the center of bounds (left, top, right, bottom) and
   invalidates the cached layout. */
void text_box_widget_center_on(struct GuiTextBoxElement *widget, f32 *rect) {
    register f32 x __asm__("$f12") = rect[0];
    register f32 half __asm__("$f2") = 0.5f;
    register f32 temp __asm__("$f1") = rect[2];
    register f32 y __asm__("$f13") = rect[1];
    register f32 other __asm__("$f0") = rect[3];
    temp -= x;
    other -= y;
    temp *= half;
    x += temp;
    temp = other * half;
    y += temp;
    gui_element_set_position_front(widget, x, y);
    *(volatile s32 *)&widget->text_height = 0;
    *(volatile u8 *)&widget->height_valid = 0;
}
/* localdecomp:end func_003F0C78 */

/* localdecomp:start func_003F0CD8 */
/* Sets the text box's font and invalidates the cached layout. */
void text_box_widget_set_font(struct GuiTextBoxElement *widget, s32 font) {
    struct GuiTextBoxContent *settings = widget->content;
    settings->font = font;
    widget->height_valid = 0;
    widget->text_height = 0;
}
/* localdecomp:end func_003F0CD8 */

