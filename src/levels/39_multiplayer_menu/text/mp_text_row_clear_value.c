#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/text/mp_text_row_clear_value.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text_scale(s32);
extern struct MpWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_size(s32, f32, f32);

/* localdecomp:start func_L39_00684488 */
void mp_memset(s32, s32, s32);

/* Clears the value of a text row. */
void mp_text_row_clear_value(s32 self) {
    mp_memset(self + 0x64, 0, 0x50);
}
/* localdecomp:end func_L39_00684488 */

/* localdecomp:start func_L39_006844B0 */
/* Sets the offset of the value text from the name and turns the offset on (+0xC0 = 1). */
void mp_text_row_set_value_offset(struct MpTextRow *self, f32 offset) {
    self->width = offset;
    self->value_offset_set = 1;
}
/* localdecomp:end func_L39_006844B0 */

/* localdecomp:start func_L39_006844C0 */
/* Sets the width beyond which the value is clipped and turns clipping on (+0x48 = 1). */
void mp_text_row_set_clip_width(struct MpTextRow *self, f32 width) {
    self->clip_width = width;
    self->clipping = 1;
}
/* localdecomp:end func_L39_006844C0 */

/* localdecomp:start func_L39_006844D0 */
/* Returns a pointer to the value string. */
s32 mp_text_row_get_value(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_006844D0 */

LINKER_REMNANT("asm/levels", func_L39_006844D8);

/* localdecomp:start func_L39_006844E0 */
extern u8 mp_text_line_vtable[];

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpTextLine *mp_text_line_init(struct MpTextLine *self, void *item) {
    mp_menu_widget_init(self, item);
    self->element_id = -1;
    self->vtable = mp_text_line_vtable;
    self->other_text = 0;
    self->font_mode = 0;
    return self;
}
/* localdecomp:end func_L39_006844E0 */

/* localdecomp:start func_L39_00684528 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_text_line_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_text_line_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00684528 */

/* localdecomp:start func_L39_00684550 */
/*
 * Sets the external text pointer. When it is set the line shows that string instead of its own
 * buffer.
 */
void mp_text_line_set_text_pointer(struct MpTextLine *self, s32 text) {
    self->other_text = text;
}
/* localdecomp:end func_L39_00684550 */

/* localdecomp:start func_L39_00684558 */
/* Stores the size when the element exists. Returns 1, or 0 when there is no element. */
s32 mp_text_line_set_size(struct MpTextLine *self, f32 width, f32 height) {
    if (self->element_id != -1) {
        self->width = width;
        self->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00684558 */

/* localdecomp:start func_L39_00684580 */
/* Stores the origin when the element exists. */
void mp_text_line_set_origin(struct MpTextLine *self, f32 x, f32 y) {
    if (self->element_id != -1) {
        self->x = x;
        self->y = y;
    }
}
/* localdecomp:end func_L39_00684580 */

/* localdecomp:start func_L39_006845A0 */

/* Sets the scale of the text. Returns 0 when there is none. */
s32 mp_text_line_call_element(struct MpTextLine *self) {
    s32 element_id = self->element_id;

    if (element_id != -1) {
        return gui_element_set_text_scale(element_id);
    }
    return 0;
}
/* localdecomp:end func_L39_006845A0 */

/* localdecomp:start func_L39_006845D0 */

/*
 * Sets the flags of the text. Returns 0 if there is none. Sets flags (mask arg1, value arg2) on
 * the text element with gui_element_set_flags.
 */
s32 mp_text_line_set_flags(struct MpTextLine *self, s32 mask, s32 value) {
    s32 element_id = self->element_id;

    if (element_id != -1) {
        return gui_element_set_flags(element_id, mask, value);
    }
    return 0;
}
/* localdecomp:end func_L39_006845D0 */

/* localdecomp:start func_L39_00684600 */
extern s32 gui_container_set_flags_l01(s32);

/* Sets the container flags of the text. Returns 0 when there is none. */
s32 mp_text_line_call_element_b(struct MpTextLine *self) {
    s32 element_id = self->element_id;

    if (element_id != -1) {
        return gui_container_set_flags_l01(element_id);
    }
    return 0;
}
/* localdecomp:end func_L39_00684600 */

/* localdecomp:start func_L39_00684630 */
s32 mp_gui_element_call_f32x2(s32);

/* Calls the element of the text with two numbers. Returns 0 when there is none. */
s32 mp_text_line_call_element_c(struct MpTextLine *self) {
    s32 element_id;
    s32 result;

    element_id = self->element_id;
    result = 0;
    if (element_id != -1) {
        result = mp_gui_element_call_f32x2(element_id);
    }
    return result;
}
/* localdecomp:end func_L39_00684630 */

/* localdecomp:start func_L39_00684668 */

/*
 * Sets the font of the text line. Stores the font mode and applies it (1 when it is 1, else 2) to
 * the text element. Returns 1.
 */
s32 mp_text_line_set_font_mode(struct MpTextLine *self, s32 font_mode) {
    s32 mode;

    self->font_mode = font_mode;
    mode = 2;
    if (font_mode == 1) {
        mode = 1;
    }
    if (self->element_id != -1) {
        gui_element_set_font(self->element_id, mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00684668 */

/* localdecomp:start func_L39_006846B0 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_text_box_add(s32);
extern void gui_container_add(s32, s32);
extern s32 mp_menu_widget_container_id;

/*
 * Makes the GUI elements of the widget that are not there yet. Creates the text element if it does
 * not exist yet, gives it the font mode and attaches it to `mp_menu_widget_container_id`.
 */
void mp_text_line_create_element(struct MpTextLine *self) {
    s32 mode = (self->font_mode == 1) ? 1 : 2;

    if (self->element_id == -1) {
        self->element_id = mp_menu_slot_next_id();
        gui_text_box_add(self->element_id);
        gui_element_set_font(self->element_id, mode);
        gui_container_add(mp_menu_widget_container_id, self->element_id);
    }
}
/* localdecomp:end func_L39_006846B0 */

/* localdecomp:start func_L39_00684728 */
/* Forgets the text element (id -1). */
void mp_text_line_forget_element(struct MpTextLine *self) {
    self->element_id = -1;
}
/* localdecomp:end func_L39_00684728 */

/* localdecomp:start func_L39_00684738 */
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);

/*
 * Per-frame update of a text line: shows or hides it and sets its place, text and color. Hides the
 * element for state 0.
 */
void mp_text_line_update(struct MpTextLine *self) {
    f32 pos[2];
    f32 y;

    if (self->element_id == -1) {
        return;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->element_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->element_id, 1, 1);
    (*(s32 (**)(void *, void *, void *))((u8 *)(self->vtable) + 0x30))(self, pos, &pos[1]);
    if (self->other_text != 0) {
        gui_element_set_text(self->element_id, self->other_text);
    } else {
        gui_element_set_text(self->element_id, (s32)&self->text[0]);
    }
    gui_element_set_size(self->element_id, self->width, self->height);
    y = pos[1];
    gui_element_set_position(self->element_id, pos[0], y);
    gui_element_set_colour(self->element_id, 0x8066CCFF);
}
/* localdecomp:end func_L39_00684738 */

/* localdecomp:start func_L39_006847F8 */
void mp_memset(s32, s32, s32);

/* Clears the text of a text line. */
void mp_text_line_clear_text(s32 self) {
    mp_memset(self + 0x64, 0, 0x400);
}
/* localdecomp:end func_L39_006847F8 */

/* localdecomp:start func_L39_00684820 */
void mp_strncpy(s32, s32, s32);
/*
 * Sets the text of a text line, at most 0x3FF characters. Copies text into its 0x400-byte buffer
 * and clears the byte.
 */
void mp_text_line_set_text(struct MpTextLine *self, s32 text) {
    mp_strncpy(self->text, text, 0x400);
    self->text[1023] = 0;
}
/* localdecomp:end func_L39_00684820 */

/* localdecomp:start func_L39_00684850 */
/* Returns a pointer to the text buffer. */
s32 mp_text_line_get_text(s32 self) {
    return self + 0x64;
}
/* localdecomp:end func_L39_00684850 */

LINKER_REMNANT("asm/levels", func_L39_00684858);

/* localdecomp:start func_L39_00684860 */
/*
 * Copies the initial name (up to 0xC8 bytes) and takes the maximum length (+0x12C, at most 199)
 * and two flag bytes from the item description.
 */
typedef struct {
    u8 pad0[0x60];
    void *vtable;
    u8 pad64[0x130 - 0x64];
    s32 label_id, label_shadow_id, before_id, cursor_id, after_id;
    u8 pad144[4];
    u8 unk_148;
    u8 pad149[0x164 - 0x149];
    u8 editing;
    u8 pad165[0x230 - 0x165];
    s32 len, cursor, blink, offset_set, font_mode, unk_244;
    u8 shrink_to_fit;
} S_00684860;
extern u8 mp_text_field_vtable[];
extern void mp_strncpy(s32, s32, s32);
extern u8 *D_001DC0A4_sda;
extern u8 *D_001DC0C4_sda;
extern u8 *D_001DC0D4_sda;
extern u8 *D_001DC0EC_sda;

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpTextField *mp_text_field_init(void *self, void *item_raw) {
    S_00684860 *fields = self;
    struct MpTextField *widget = self;
    struct MpTextFieldItem *item = item_raw;
    u8 *chars;
    u8 *next_char;
    s32 max_len;

    mp_menu_widget_init(self, item_raw);
    fields->vtable = mp_text_field_vtable;
    fields->editing = 0;
    fields->len = 0;
    fields->cursor = 0;
    fields->blink = 0;
    fields->label_id = -1;
    fields->label_shadow_id = -1;
    fields->before_id = -1;
    fields->cursor_id = -1;
    fields->after_id = -1;
    fields->offset_set = 0;
    fields->font_mode = 0;
    if (item->text == 0) {
        widget->text[0] = 0;
    } else {
        mp_strncpy((s32)&widget->text[0], (s32)item->text, 0xC8);
        widget->text[199] = 0;
    }
    max_len = item->max_length;
    widget->max_length = max_len;
    widget->masked = item->masked;
    widget->unk_4A4 = item->unk_115;
    if (max_len >= 200) {
        widget->max_length = 199;
    }
    chars = D_001DC0A4_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)&widget->vtable + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    chars = D_001DC0C4_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)&widget->vtable + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    chars = D_001DC0D4_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)&widget->vtable + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    chars = D_001DC0EC_sda;
    if (chars != 0 && *chars != 0) {
        next_char = chars;
        do {
            (*(void (**)(u8 *, s32))(*(u8 **)&widget->vtable + 0xC8))(widget, *next_char);
            next_char++;
        } while (chars != 0 && *next_char != 0);
    }
    fields->unk_148 |= 1;
    fields->unk_244 = 0;
    fields->shrink_to_fit = 0;
    widget->unk_4A5 = item->unk_116;
    return widget;
}
/* localdecomp:end func_L39_00684860 */

/* localdecomp:start func_L39_00684A68 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_text_field_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_text_field_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00684A68 */

/* localdecomp:start func_L39_00684A90 */

/*
 * Sets the size of all texts of the widget. Returns 0 if it has none. Passes a size pair to each
 * of its five text elements through gui_element_set_size.
 */
s32 mp_text_field_set_size(struct MpTextField *self, f32 width, f32 height) {
    struct MpTextField *widget = self;
    s32 result = 0;

    if (widget->label_id != -1) {
        result = gui_element_set_size(widget->label_id, width, height);
    }
    if (widget->label_shadow_id != -1) {
        result |= gui_element_set_size(widget->label_shadow_id, width, height);
    }
    if (widget->before_id != -1) {
        result |= gui_element_set_size(widget->before_id, width, height);
    }
    if (widget->cursor_id != -1) {
        result |= gui_element_set_size(widget->cursor_id, width, height);
    }
    if (widget->after_id != -1) {
        result |= gui_element_set_size(widget->after_id, width, height);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684A90 */

/* localdecomp:start func_L39_00684B58 */
/* Stores a flag byte. Always returns 1. */
s32 mp_text_field_set_flag(struct MpTextField *self, s8 shrink_to_fit) {
    self->shrink_to_fit = shrink_to_fit;
    return 1;
}
/* localdecomp:end func_L39_00684B58 */

/* localdecomp:start func_L39_00684B68 */

/*
 * Sets the flags of all texts of the widget. Returns 0 if it has none. Sets flags (mask fa, value
 * fb) on its five text elements with gui_element_set_flags.
 */
s32 mp_text_field_set_flags(struct MpTextField *self, s32 mask, s32 value) {
    struct MpTextField *widget = self;
    s32 result = 0;

    if (widget->label_id != -1) {
        result = gui_element_set_flags(widget->label_id, mask, value);
    }
    if (widget->label_shadow_id != -1) {
        result |= gui_element_set_flags(widget->label_shadow_id, mask, value);
    }
    if (widget->before_id != -1) {
        result |= gui_element_set_flags(widget->before_id, mask, value);
    }
    if (widget->cursor_id != -1) {
        result |= gui_element_set_flags(widget->cursor_id, mask, value);
    }
    if (widget->after_id != -1) {
        result |= gui_element_set_flags(widget->after_id, mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684B68 */

/* localdecomp:start func_L39_00684C30 */

/*
 * Sets the size of the main text only. Passes a size pair to the third text element, the one that
 * shows the name.
 */
s32 mp_text_field_set_main_text_size(struct MpTextField *self, f32 width, f32 height) {
    s32 element_id = self->before_id;

    if (element_id != -1) {
        return gui_element_set_size(element_id, width, height);
    }
    return 0;
}
/* localdecomp:end func_L39_00684C30 */

/* localdecomp:start func_L39_00684C60 */

/*
 * Sets the alignment of all texts of the widget. Returns 0 if it has none. Passes a style pair to
 * each of its five text elements (`gui_l01_element_set_alignment`).
 */
s32 mp_text_field_set_style(struct MpTextField *self, s32 style, s32 vertical) {
    
    s32 result = 0;

    if (self->label_id != -1) {
        result = gui_l01_element_set_alignment(self->label_id, style, vertical);
    }
    if (self->label_shadow_id != -1) {
        result |= gui_l01_element_set_alignment(self->label_shadow_id, style, vertical);
    }
    if (self->before_id != -1) {
        result |= gui_l01_element_set_alignment(self->before_id, style, vertical);
    }
    if (self->cursor_id != -1) {
        result |= gui_l01_element_set_alignment(self->cursor_id, style, vertical);
    }
    if (self->after_id != -1) {
        result |= gui_l01_element_set_alignment(self->after_id, style, vertical);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00684C60 */

/* localdecomp:start func_L39_00684D28 */
extern s32 level_sound_play_now(s32, s32, s32);
extern void *mp_strcpy(void *, void *);
extern void *mp_memcpy(void *, const void *, unsigned int);
extern void mp_menu_text_input(s32, void *, void *, s32, s32, u8, u8);
__asm__(".extern D_L39_00247914, 16");
extern s32 mp_menu_manager;
extern u8 mp_text_field_keyboard_title[];

/*
 * Input of a text field: opens the keyboard and takes over the text. Returns 1 if the event was
 * used. Triangle (5) leaves the editing mode.
 */
s32 mp_text_field_input(struct MpTextField *self, s32 event) {
    u8 saved_name[32];
    s32 cursor;
    s32 insert_at;
    s32 delete_at;
    s32 j;
    u8 ch;
    u8 first_up;
    u8 first_down;
    s32 used;

    used = 0;

    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        mp_strcpy(saved_name, self->text);
        mp_menu_text_input(mp_menu_manager, mp_text_field_keyboard_title, self->text, 0, self->max_length, self->unk_4A4, self->unk_4A5);
        used = 1;
    } else if (event == 5) {
        if (self->editing == 1) {
            self->editing = 0;
            used = 1;
        }
    } else if (self->editing != 0) {
        if (event == 11) {
            if (self->cursor > 0) {
                self->cursor = self->cursor - 1;
            }
        } else if (event == 14) {
            if (self->cursor < self->length - 1) {
                self->cursor = self->cursor + 1;
            } else if (self->cursor < self->max_length - 1) {
                self->length = self->length + 1;
                self->cursor = self->cursor + 1;
                self->edited_text[self->cursor] = ' ';
            }
        }
        if (event == 4) {
            if (self->cursor < self->max_length - 1) {
                if (self->cursor < self->max_length - 2) {
                    for (j = self->max_length - 1; self->cursor < j; j--) {
                        self->edited_text[j] = self->edited_text[j - 1];
                    }
                    if (self->length < self->max_length) {
                        self->length = self->length + 1;
                    }
                }
                insert_at = self->cursor;
                self->cursor = insert_at + 1;
                if (self->cursor == 0) {
                    self->edited_text[0] = 'A';
                } else {
                    self->edited_text[self->cursor] = self->edited_text[insert_at];
                }
                if (self->length - 1 < self->cursor) {
                    self->length = self->cursor + 1;
                }
            }
        } else if (event == 3) {
            delete_at = self->cursor;
            if (delete_at < 0) {
                goto done;
            }
            if (delete_at < self->length - 1) {
                if (delete_at > 0) {
                    mp_memcpy((u8 *)(delete_at + (s32)self + 0x164), (u8 *)(delete_at + (s32)self + 0x165), self->max_length - delete_at);
                    self->cursor = self->cursor - 1;
                    self->length = self->length - 1;
                } else {
                    mp_memcpy(&self->edited_text[0], &self->edited_text[1], self->max_length - 1);
                    self->length = self->length - 1;
                }
            } else {
                self->length = self->length - 1;
                self->cursor = delete_at - 1;
            }
        }
        cursor = self->cursor;
        if (self->cursor >= 0) {
            if (event == 1) {
                ch = self->edited_text[cursor];
                first_up = ch;
                do {
                    if (ch < 0xFF) {
                        ch++;
                    } else {
                        ch = 0;
                    }
                    if ((self->allowed_chars[ch >> 3] >> (ch & 7)) & 1) {
                        break;
                    }
                } while (ch != first_up);
                self->edited_text[self->cursor] = ch;
            } else if (event == 2) {
                ch = self->edited_text[cursor];
                first_down = ch;
                do {
                    if (ch != 0) {
                        ch--;
                    } else {
                        ch = 0xFF;
                    }
                    if ((self->allowed_chars[ch >> 3] >> (ch & 7)) & 1) {
                        break;
                    }
                } while (ch != first_down);
                self->edited_text[self->cursor] = ch;
            } else if (event == 12) {
                if (self->edited_text[cursor] >= 'A' && self->edited_text[cursor] <= 'Z') {
                    self->edited_text[self->cursor] = self->edited_text[cursor] + 0x20;
                } else if (self->edited_text[cursor] >= 'a' && self->edited_text[cursor] <= 'z') {
                    self->edited_text[self->cursor] = self->edited_text[cursor] - 0x20;
                } else {
                    self->edited_text[cursor] = 'A';
                }
            } else if (event == 15) {
                if (self->edited_text[cursor] < '0' || self->edited_text[cursor] > '9') {
                    self->edited_text[cursor] = '0';
                }
            }
        }
done:
        used = 1;
    }
    return used;
}
/* localdecomp:end func_L39_00684D28 */

/* localdecomp:start func_L39_006850F8 */
extern s32 gui_create_text(s32);
extern s32 mp_widget_parent_element_id;
__asm__(".extern D_0024736C, 16");
extern s32 mp_colon_text;
__asm__(".extern D_00247388, 16");

/*
 * Makes the GUI elements of the widget that are not there yet. Creates its five text elements if
 * they do not exist yet. The second one shows `mp_colon_text`.
 */
void mp_text_field_create_elements(struct MpTextField *self) {
    s32 font_mode = (self->font_mode == 1) ? 1 : 2;

    if (self->label_id == -1) {
        self->label_id = mp_menu_slot_next_id();
        gui_create_text(self->label_id);
        gui_container_add(mp_widget_parent_element_id, self->label_id);
        gui_l01_element_set_alignment(self->label_id, 1, 3);
        gui_element_set_font(self->label_id, font_mode);
    }
    if (self->label_shadow_id == -1) {
        self->label_shadow_id = mp_menu_slot_next_id();
        gui_create_text(self->label_shadow_id);
        gui_element_set_text(self->label_shadow_id, (s32)&mp_colon_text);
        gui_container_add(mp_widget_parent_element_id, self->label_shadow_id);
        gui_l01_element_set_alignment(self->label_shadow_id, 1, 3);
        gui_element_set_font(self->label_shadow_id, font_mode);
    }
    if (self->before_id == -1) {
        self->before_id = mp_menu_slot_next_id();
        gui_create_text(self->before_id);
        gui_container_add(mp_widget_parent_element_id, self->before_id);
        gui_l01_element_set_alignment(self->before_id, 1, 3);
        gui_element_set_font(self->before_id, font_mode);
    }
    if (self->cursor_id == -1) {
        self->cursor_id = mp_menu_slot_next_id();
        gui_create_text(self->cursor_id);
        gui_container_add(mp_widget_parent_element_id, self->cursor_id);
        gui_l01_element_set_alignment(self->cursor_id, 1, 3);
        gui_element_set_font(self->cursor_id, font_mode);
    }
    if (self->after_id == -1) {
        self->after_id = mp_menu_slot_next_id();
        gui_create_text(self->after_id);
        gui_container_add(mp_widget_parent_element_id, self->after_id);
        gui_l01_element_set_alignment(self->after_id, 1, 3);
        gui_element_set_font(self->after_id, font_mode);
    }
}
/* localdecomp:end func_L39_006850F8 */

/* localdecomp:start func_L39_006852C8 */

/*
 * Sets the font of all texts of the field. Stores the font mode and applies it (1 when it is 1,
 * else 2) to the five text elements. Returns 1.
 */
s32 mp_text_field_set_font_mode(struct MpTextField *self, s32 font_mode) {
    s32 mode;

    self->font_mode = font_mode;
    mode = 2;
    if (font_mode == 1) {
        mode = 1;
    }
    if (self->label_id != -1) {
        gui_element_set_font(self->label_id, mode);
    }
    if (self->label_shadow_id != -1) {
        gui_element_set_font(self->label_shadow_id, mode);
    }
    if (self->before_id != -1) {
        gui_element_set_font(self->before_id, mode);
    }
    if (self->cursor_id != -1) {
        gui_element_set_font(self->cursor_id, mode);
    }
    if (self->after_id != -1) {
        gui_element_set_font(self->after_id, mode);
    }
    return 1;
}
/* localdecomp:end func_L39_006852C8 */

/* localdecomp:start func_L39_00685378 */
/* Forgets the five text elements (ids -1). */
void mp_text_field_forget_elements(struct MpTextField *self) {
    self->label_id = -1;
    self->label_shadow_id = -1;
    self->before_id = -1;
    self->cursor_id = -1;
    self->after_id = -1;
}
/* localdecomp:end func_L39_00685378 */
