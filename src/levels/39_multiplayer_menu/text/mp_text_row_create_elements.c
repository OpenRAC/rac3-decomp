#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_font(s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00683FF8 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 mp_widget_parent_element_id __attribute__((section(".data")));
extern u8 mp_colon_text[];

/*
 * Makes the GUI elements of the widget that are not there yet. Creates the three text elements if
 * they do not exist yet. The second one shows the text `mp_colon_text`.
 */
void mp_text_row_create_elements(struct MpTextRow *self)
{
    s32 font_mode;

    if (self->font_mode == 1) {
        font_mode = 1;
    } else {
        font_mode = 2;
    }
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
        gui_container_add(mp_widget_parent_element_id, self->label_shadow_id);
        gui_element_set_text(self->label_shadow_id, (s32)mp_colon_text);
        gui_l01_element_set_alignment(self->label_shadow_id, 1, 3);
        gui_element_set_font(self->label_shadow_id, font_mode);
    }
    if (self->value_id == -1) {
        self->value_id = mp_menu_slot_next_id();
        gui_create_text(self->value_id);
        gui_container_add(mp_widget_parent_element_id, self->value_id);
        gui_l01_element_set_alignment(self->value_id, 1, 3);
        gui_element_set_font(self->value_id, font_mode);
    }
}
/* localdecomp:end func_L39_00683FF8 */
