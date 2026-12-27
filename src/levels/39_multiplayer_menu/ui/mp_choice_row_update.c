#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00680C90 */
s32 gui_element_set_text(s32, void *);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
void gui_element_get_rect_mp(s32, void *);

/* Per-frame update of a choice: shows or hides it and sets its name, option and color. */
void mp_choice_row_update(void *widget) {
    struct MpChoiceRow *self = widget;
    u32 colour;
    s32 state;
    f32 x, y;
    f32 value_x, value_y;
    f32 label_box[4];

    if (self->label_id == -1) {
        return;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->label_id, 1, 0);
        gui_element_set_flags(self->separator_id, 1, 0);
        gui_element_set_flags(self->value_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->label_id, 1, 1);
    gui_element_set_flags(self->separator_id, 1, 1);
    gui_element_set_flags(self->value_id, 1, 1);
    state = self->state;
    if (state == 2) {
        colour = 0x80808080;
    } else if (state == 3) {
        colour = 0x8066CCFF;
    } else if (state == 4) {
        colour = 0x66D6EEFA;
    } else if (state == 5) {
        colour = 0x66D6EEFA;
    } else {
        colour = 0x8066CCFF;
    }
    (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&self->vtable + 0x30))(self, &x, &y);
    label_box[2] = x;
    if (self->name[0] != 0) {
        gui_element_set_colour(self->label_id, colour);
        gui_element_set_text(self->label_id, &self->name[0]);
        gui_element_set_position(self->label_id, x, y);
        gui_element_get_rect_mp(self->label_id, label_box);
        gui_element_set_position(self->separator_id, label_box[2] + 0.005f, y);
        gui_element_set_colour(self->separator_id, colour);
        label_box[2] = label_box[2] + 0.015f;
    }
    if (self->value_offset_set != 0) {
        (*(void (**)(void *, f32 *, f32 *))(*(u8 **)&self->vtable + 0x30))(self, &value_x, &value_y);
        gui_element_set_position(self->value_id, value_x + self->width, value_y);
    } else {
        gui_l01_element_set_alignment(self->value_id, 2, 3);
        gui_element_set_position(self->value_id, self->x + self->width, y);
    }
    gui_element_set_colour(self->value_id, colour);
    gui_element_set_text(self->value_id, (u8 *)&self->options[0].name[0] + self->selected * 0x50);
}
/* localdecomp:end func_L39_00680C90 */
