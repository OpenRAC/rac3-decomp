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
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text_scale(s32);
extern MpButtonWidget *mp_menu_widget_init(void *, void *);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_size(s32, f32, f32);

/* declared by functions of L39_00684488.c, which this file was cut from */
void mp_memset(s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
void mp_strncpy(s32, s32, s32);
extern void mp_strncpy(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern void *mp_strcpy(void *, void *);

/* localdecomp:start func_L39_00685398 */
/*
 * mp_text_field_update: Per-frame update of the text field widget class (vtable
 * `mp_text_field_vtable`). Hides the five text elements with state 0; otherwise the colour comes from
 * the state (2 grey, 3 gold, 4 pulsing, 5 light blue). The label (+0x14) goes at the widget
 * position with its shadow just right of it. While the field is being edited (+0x164) the name
 * is drawn as three texts around the cursor: the characters before it (+0x138), the cursor
 * character (+0x13C, white, a space blinks every 10 frames as two forms of a blank) and the
 * characters after it (+0x140). Otherwise the whole name is shown in +0x138 at the value offset
 * (+0x58), sliding over when the slide flag (+0x248) is set. A password field (+0x3DB) shows a
 * masked copy of the name (`mp_text_field_mask_char` once per character) instead of the name.
 */
extern void mp_memset(s32, s32, s32);
extern s32 mp_strlen(s32);
extern void mp_strcat(s32, void *);
extern void mp_strncpy(s32, s32, s32);
extern void *mp_strcpy(void *, void *);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 color_pulse_blend(u32, u32, s32, s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern void gui_element_get_rect_mp(s32, s32 *);
extern u8 mp_text_field_mask_char[];
extern u8 mp_text_field_char_format[];
extern u8 mp_text_field_blink_dash[];
extern u8 mp_text_field_blink_space[];


typedef struct MpTextFieldVtable {
    u8 pad_00[0x30];
    void (*get_position)(void *, void *, void *);
    void (*get_size)(void *, void *, void *);
} MpTextFieldVtable;

typedef struct {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x14 - 0x8];
    u8 label[0x50 - 0x14];
    f32 x;
    u8 pad54[0x58 - 0x54];
    f32 value_offset;
    u8 pad5C[0x60 - 0x5C];
    MpTextFieldVtable *vt;
    u8 name[0xC8];
    u8 pad12C[0x130 - 0x12C];
    s32 label_id;
    s32 label_shadow_id;
    s32 before_id;
    s32 cursor_id;
    s32 after_id;
    u8 pad144[0x164 - 0x144];
    u8 editing;
    u8 text[0xC8];
    u8 pad22D[0x230 - 0x22D];
    s32 len;
    s32 cursor;
    s32 blink;
    s32 offset_set;
    u8 pad240[0x248 - 0x240];
    u8 shrink_to_fit;
    char before[0xC8];
    char cursor_text[2];
    char after[0xC8];
    u8 masked;
    u8 masked_name[0xC8];
} MpTextField;

void mp_text_field_update(MpTextField *self) {
    f32 rect[4];
    f32 pos[4];
    s32 colour;
    s32 name_len;
    s32 i;

    if (self->masked != 0) {
        mp_memset((s32)self->masked_name, 0, 0xC8);
        name_len = mp_strlen((s32)self->name);
        for (i = 0; i < name_len; i++) {
            mp_strcat((s32)self->masked_name, mp_text_field_mask_char);
        }
    }
    if (self->label_id == -1) {
        return;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->label_id, 1, 0);
        gui_element_set_flags(self->label_shadow_id, 1, 0);
        gui_element_set_flags(self->before_id, 1, 0);
        gui_element_set_flags(self->cursor_id, 1, 0);
        gui_element_set_flags(self->after_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->label_id, 1, 1);
    gui_element_set_flags(self->label_shadow_id, 1, 1);
    if (self->state == 2) {
        colour = 0x80808080;
    } else if (self->state == 3) {
        colour = 0x8066CCFF;
    } else if (self->state == 4) {
        colour = color_pulse_blend(0x8066CCFF, 0x66D6EEFA, 0x25, 1, 0, 1);
    } else if (self->state == 5) {
        colour = 0x66D6EEFA;
    } else {
        colour = 0x8066CCFF;
    }
    self->vt->get_position(self, &pos[0], &pos[1]);
    self->vt->get_size(self, &pos[2], &pos[3]);
    if (self->editing != 0) {
        gui_element_set_text(self->label_id, (s32)self->label);
        gui_element_set_position(self->label_id, pos[0], pos[1]);
        gui_element_set_colour(self->label_id, colour);
        gui_element_get_rect_mp(self->label_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, pos[0], pos[1]);
        gui_element_get_rect_mp(self->label_shadow_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        if (self->cursor > 0) {
            ((char *(*)(s32, s32, s32))mp_strncpy)((s32)self->before, (s32)self->text, self->cursor);
            self->before[self->cursor] = 0;
            self->vt->get_position(self, &pos[0], &pos[1]);
            gui_element_set_text(self->before_id, (s32)self->before);
            gui_element_set_position(self->before_id, pos[0] + self->value_offset, pos[1]);
            gui_element_set_colour(self->before_id, colour);
            gui_element_set_flags(self->before_id, 1, 1);
            gui_element_get_rect_mp(self->before_id, (s32 *)rect);
            pos[0] = rect[2];
        } else {
            gui_element_set_flags(self->before_id, 1, 0);
        }
        if (self->cursor >= 0) {
            if (self->text[self->cursor] != ' ') {
                mp_sprintf((u8 *)self->cursor_text, mp_text_field_char_format, self->text[self->cursor]);
            } else {
                self->blink = (self->blink + 1) % 20;
                if (self->blink >= 10) {
                    mp_sprintf((u8 *)self->cursor_text, mp_text_field_blink_dash);
                } else {
                    mp_sprintf((u8 *)self->cursor_text, mp_text_field_blink_space);
                }
            }
            gui_element_set_text(self->cursor_id, (s32)self->cursor_text);
            gui_element_set_position(self->cursor_id, pos[0], pos[1]);
            gui_element_set_colour(self->cursor_id, 0x80FFFFFF);
            gui_element_set_flags(self->cursor_id, 1, 1);
            gui_element_get_rect_mp(self->cursor_id, (s32 *)rect);
            pos[0] = rect[2];
        } else {
            gui_element_set_flags(self->cursor_id, 1, 0);
        }
        if (self->cursor < self->len - 1) {
            if (self->cursor >= 0) {
                ((char *(*)(s32, s32, s32))mp_strncpy)((s32)self->after, (s32)&self->text[self->cursor + 1], self->len - self->cursor - 1);
                self->after[self->len - self->cursor - 1] = 0;
            } else {
                mp_strcpy(self->after, self->text);
            }
            gui_element_set_text(self->after_id, (s32)self->after);
            gui_element_set_position(self->after_id, pos[0], pos[1]);
            gui_element_set_colour(self->after_id, colour);
            gui_element_set_flags(self->after_id, 1, 1);
        } else {
            gui_element_set_flags(self->after_id, 1, 0);
        }
    } else {
        gui_element_set_flags(self->before_id, 1, 1);
        gui_element_set_flags(self->cursor_id, 1, 0);
        gui_element_set_flags(self->after_id, 1, 0);
        gui_element_set_text(self->label_id, (s32)self->label);
        gui_element_set_position(self->label_id, pos[0], pos[1]);
        gui_element_set_colour(self->label_id, colour);
        gui_element_get_rect_mp(self->label_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, pos[0], pos[1]);
        gui_element_set_colour(self->label_shadow_id, colour);
        if (self->offset_set != 0) {
            self->vt->get_position(self, &pos[0], &pos[1]);
            gui_element_set_position(self->before_id, pos[0] + self->value_offset, pos[1]);
        } else {
            /* Shrink-to-fit: `gui_text_set_fit` gets the width left between the label and the value
               offset, and the smallest scale. */
            if (self->shrink_to_fit != 0) {
                if (gui_text_set_shrink_to_fit(self->before_id, 1) != 0) {
                    gui_text_set_fit(self->before_id, self->value_offset - (pos[0] - self->x), 0.0f);
                }
            } else {
                gui_text_set_shrink_to_fit(self->before_id, 0);
            }
            gui_l01_element_set_alignment(self->before_id, 2, 3);
            gui_element_set_position(self->before_id, self->x + self->value_offset, pos[1]);
        }
        if (self->masked != 0) {
            gui_element_set_text(self->before_id, (s32)self->masked_name);
        } else {
            gui_element_set_text(self->before_id, (s32)self->name);
        }
        gui_element_set_colour(self->before_id, colour);
    }
}
/* localdecomp:end func_L39_00685398 */
