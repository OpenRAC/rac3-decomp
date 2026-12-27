#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_flags(s32, s32, s32);

/* declared by functions of L39_00683718.c, which this file was cut from */

/* localdecomp:start func_L39_00683848 */
#include "vu0.h"
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_get_rect_mp(s32);

/*
 * Per-frame update of a button: shows or hides it and sets its text, frame, size and color. Shows
 * or hides its four elements with the widget state.
 */
void mp_button_update(struct MpButton *self) {
    f32 text_rect[4];
    f32 pos[2];
    f32 x, y, width, height;

    if (self->frame_id == -1) {
        return;
    }
    gui_element_set_flags(self->text_id, 1, self->state != 0);
    gui_element_set_flags(self->frame_id, 1, self->state != 0);
    gui_element_set_flags(self->highlight_id, 1, self->state != 0);
    gui_element_set_flags(self->shadow_id, 1, self->state != 0);
    if (self->state == 0) {
        return;
    }
    (*(s32 (**)(void *, void *, void *))((u8 *)(self->vtable) + 0x30))(self, pos, &pos[1]);
    gui_element_set_position(self->text_id, pos[0], pos[1]);
    gui_element_set_text(self->text_id, (s32)(&self->name[0]));
    gui_element_set_colour(self->text_id, 0x8066CCFF);
    gui_element_set_font(self->text_id, 1);
    gui_l01_element_set_alignment(self->text_id, self->style, 3);
    ((s32 (*)(s32, f32 *))gui_element_get_rect_mp)(self->text_id, text_rect);
    x = (text_rect[2] + text_rect[0]) * 0.5f;
    y = (text_rect[3] + text_rect[1]) * 0.5f + -0.003f;
    width = fabs_asm(text_rect[2] - text_rect[0]) + 0.022f;
    height = fabs_asm(text_rect[3] - text_rect[1]) + 0.022f;
    gui_element_set_position(self->frame_id, x, y);
    gui_element_set_position(self->highlight_id, x, y);
    gui_element_set_position(self->shadow_id, x + 0.008f, y + 0.01f);
    gui_element_set_size(self->frame_id, width, height);
    gui_element_set_size(self->highlight_id, width, height);
    gui_element_set_size(self->shadow_id, width, height);
}
/* localdecomp:end func_L39_00683848 */
