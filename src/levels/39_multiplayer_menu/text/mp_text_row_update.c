#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_get_rect_mp(s32);

/* localdecomp:start func_L39_00684230 */
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 color_pulse_blend(u32, u32, s32, s32, s32, s32);

/*
 * Per-frame update of a text row: shows or hides it and sets its texts, places and colors. Hides
 * the label elements first. With state 0 it hides the value too.
 */
void mp_text_row_update(struct MpTextRow *self) {
    f32 rect[4];
    f32 x;
    f32 y;
    f32 value_x;
    f32 value_y;
    s32 colour;

    if (self->label_id == -1) {
        return;
    }
    gui_element_set_flags(self->label_id, 1, 0);
    gui_element_set_flags(self->label_shadow_id, 1, 0);
    if (self->state == 0) {
        gui_element_set_flags(self->value_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->value_id, 1, 1);
    if (self->state == 2) {
        colour = 0x80808080;
    } else if (self->state == 3) {
        colour = self->colour;
    } else if (self->state == 4) {
        colour = color_pulse_blend(0x8066CCFF, 0x66D6EEFA, 0x25, 1, 0, 1);
    } else if (self->state == 5) {
        colour = 0x66D6EEFA;
    } else {
        colour = self->colour;
    }
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&self->vtable + 0x30))(self, &x, &y);
    if (self->name[0] != 0) {
        gui_element_set_text(self->label_id, (s32)(&self->name[0]));
        gui_element_set_position(self->label_id, x, y);
        gui_element_set_colour(self->label_id, colour);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(self->label_id, rect);
        x = rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, x, y);
        gui_element_set_colour(self->label_shadow_id, colour);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(self->label_shadow_id, rect);
        x = rect[2] + 0.005f;
        gui_element_set_flags(self->label_id, 1, 1);
        gui_element_set_flags(self->label_shadow_id, 1, 1);
    }
    if (self->value_offset_set != 0) {
        (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&self->vtable + 0x30))(self, &value_x, &value_y);
        /* The byte at +0xCC turns on shrink-to-fit rather than a slide: `gui_text_set_fit` is given
           the width left for the value and the smallest scale. */
        if (self->shrink_to_fit != 0) {
            if (gui_text_set_shrink_to_fit(self->value_id, 1) != 0) {
                gui_text_set_fit(self->value_id, value_x + self->width - x, 0.0f);
            }
        }
        gui_element_set_position(self->value_id, value_x + self->width, value_y);
    } else {
        gui_element_set_position(self->value_id, x, y);
    }
    gui_element_set_text(self->value_id, (s32)(&self->value[0]));
    gui_element_set_colour(self->value_id, colour);
}
/* localdecomp:end func_L39_00684230 */
