#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_spinner_update.h"
#include "structs/mp_widgets.h"
#include "structs/ui_types.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00682D00 */
extern char mp_spinner_value_format[];
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_get_rect_mp(s32);
extern char *text_get(s32);
extern void mp_sprintf(char *, char *, s32);

/*
 * Per-frame update of a spinner: shows or hides it and sets its text, value and color. With state
 * 0 the three elements are hidden. Otherwise the colour comes from the state (2 grey, 3 gold, 4
 * and 5 pulsing, else gold).
 */
void mp_spinner_update(struct MpSpinner *self) {
    f32 label_rect[4];
    f32 x;
    f32 y;
    s32 color;

    if (self->label_id == -1) {
        return;
    }
    if (self->state == 0) {
        gui_element_set_flags(self->label_id, 1, 0);
        gui_element_set_flags(self->label_shadow_id, 1, 0);
        gui_element_set_flags(self->value_id, 1, 0);
        return;
    }
    gui_element_set_flags(self->label_id, 1, 1);
    gui_element_set_flags(self->label_shadow_id, 1, 1);
    gui_element_set_flags(self->value_id, 1, 1);
    if (self->state == 2) {
        color = 0x80808080;
    } else if (self->state == 3) {
        color = 0x8066CCFF;
    } else if (self->state == 4) {
        color = 0x66D6EEFA;
    } else if (self->state == 5) {
        color = 0x66D6EEFA;
    } else {
        color = 0x8066CCFF;
    }
    self->vtable->get_position(self, &x, &y);
    if (self->name[0] != 0) {
        gui_element_set_text(self->label_id, (s32)self->name);
        gui_element_set_position(self->label_id, x, y);
        gui_element_set_colour(self->label_id, color);
        ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(self->label_id, label_rect);
        x = label_rect[2] + 0.005f;
        gui_element_set_position(self->label_shadow_id, x, y);
        gui_element_set_colour(self->label_shadow_id, color);
    }
    self->vtable->get_position(self, &x, &y);
    if (self->value != self->shown_value) {
        if (self->value == 0 && self->text_for_zero >= 0) {
            mp_sprintf(self->value_text, text_get(self->text_for_zero), self->value);
        } else if (self->value == 1 && self->text_for_one >= 0) {
            mp_sprintf(self->value_text, text_get(self->text_for_one), self->value);
        } else if (self->value >= 2 && self->text_for_many >= 0) {
            mp_sprintf(self->value_text, text_get(self->text_for_many), self->value);
        } else {
            mp_sprintf(self->value_text, mp_spinner_value_format, self->value);
        }
        gui_element_set_text(self->value_id, (s32)self->value_text);
        self->shown_value = self->value;
    }
    gui_element_set_position(self->value_id, x + self->width, y);
    gui_element_set_colour(self->value_id, color);
}
/* localdecomp:end func_L39_00682D00 */
