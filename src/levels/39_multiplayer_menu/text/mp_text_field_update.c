#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_widgets.h"
#include "structs/ui_types.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_size(s32, f32, f32);

/* declared by functions of L39_00684488.c, which this file was cut from */
void mp_memset(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
void mp_strncpy(s32, s32, s32);
extern void mp_strncpy(s32, s32, s32);
extern void *mp_strcpy(void *, void *);

/* localdecomp:start func_L39_00685398 */
extern void mp_memset(s32, s32, s32);
extern s32 mp_strlen(s32);
extern void mp_strcat(s32, void *);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 color_pulse_blend(u32, u32, s32, s32, s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern void gui_element_get_rect_mp(s32, s32 *);
extern u8 mp_text_field_mask_char[];
extern u8 mp_text_field_char_format[];
extern u8 mp_text_field_blink_dash[];
extern u8 mp_text_field_blink_space[];


/*
 * Per-frame update of a text field: builds the text to show, with the cursor or masked, and places
 * it. Hides the five text elements with state 0; otherwise the colour comes from the state (2
 * grey, 3 gold, 4 pulsing, 5 light blue). The label goes at the widget position with its shadow
 * just right of it.
 */
void mp_text_field_update(struct MpTextField *self) {
    f32 rect[4];
    f32 pos[4];
    s32 colour;
    s32 name_len;
    s32 i;

    if (self->masked != 0) {
        mp_memset((s32)self->masked_text, 0, 0xC8);
        name_len = mp_strlen((s32)self->text);
        for (i = 0; i < name_len; i++) {
            mp_strcat((s32)self->masked_text, mp_text_field_mask_char);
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
    self->vtable->get_position(self, &pos[0], &pos[1]);
    self->vtable->get_size(self, &pos[2], &pos[3]);
    if (self->editing != 0) {
        gui_element_set_text(self->label_id, (s32)self->name);
        gui_element_set_position(self->label_id, pos[0], pos[1]);
        gui_element_set_colour(self->label_id, colour);
        gui_element_get_rect_mp(self->label_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, pos[0], pos[1]);
        gui_element_get_rect_mp(self->label_shadow_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        if (self->cursor > 0) {
            ((char *(*)(s32, s32, s32))mp_strncpy)((s32)self->before, (s32)self->edited_text, self->cursor);
            self->before[self->cursor] = 0;
            self->vtable->get_position(self, &pos[0], &pos[1]);
            gui_element_set_text(self->before_id, (s32)self->before);
            gui_element_set_position(self->before_id, pos[0] + self->width, pos[1]);
            gui_element_set_colour(self->before_id, colour);
            gui_element_set_flags(self->before_id, 1, 1);
            gui_element_get_rect_mp(self->before_id, (s32 *)rect);
            pos[0] = rect[2];
        } else {
            gui_element_set_flags(self->before_id, 1, 0);
        }
        if (self->cursor >= 0) {
            if (self->edited_text[self->cursor] != ' ') {
                mp_sprintf(self->cursor_text, mp_text_field_char_format, self->edited_text[self->cursor]);
            } else {
                self->blink = (self->blink + 1) % 20;
                if (self->blink >= 10) {
                    mp_sprintf(self->cursor_text, mp_text_field_blink_dash);
                } else {
                    mp_sprintf(self->cursor_text, mp_text_field_blink_space);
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
        if (self->cursor < self->length - 1) {
            if (self->cursor >= 0) {
                ((char *(*)(s32, s32, s32))mp_strncpy)((s32)self->after, (s32)&self->edited_text[self->cursor + 1], self->length - self->cursor - 1);
                self->after[self->length - self->cursor - 1] = 0;
            } else {
                mp_strcpy(self->after, self->edited_text);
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
        gui_element_set_text(self->label_id, (s32)self->name);
        gui_element_set_position(self->label_id, pos[0], pos[1]);
        gui_element_set_colour(self->label_id, colour);
        gui_element_get_rect_mp(self->label_id, (s32 *)rect);
        pos[0] = rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, pos[0], pos[1]);
        gui_element_set_colour(self->label_shadow_id, colour);
        if (self->value_offset_set != 0) {
            self->vtable->get_position(self, &pos[0], &pos[1]);
            gui_element_set_position(self->before_id, pos[0] + self->width, pos[1]);
        } else {
            /* Shrink-to-fit: `gui_text_set_fit` gets the width left between the label and the value
               offset, and the smallest scale. */
            if (self->shrink_to_fit != 0) {
                if (gui_text_set_shrink_to_fit(self->before_id, 1) != 0) {
                    gui_text_set_fit(self->before_id, self->width - (pos[0] - self->x), 0.0f);
                }
            } else {
                gui_text_set_shrink_to_fit(self->before_id, 0);
            }
            gui_l01_element_set_alignment(self->before_id, 2, 3);
            gui_element_set_position(self->before_id, self->x + self->width, pos[1]);
        }
        if (self->masked != 0) {
            gui_element_set_text(self->before_id, (s32)self->masked_text);
        } else {
            gui_element_set_text(self->before_id, (s32)self->text);
        }
        gui_element_set_colour(self->before_id, colour);
    }
}
/* localdecomp:end func_L39_00685398 */
