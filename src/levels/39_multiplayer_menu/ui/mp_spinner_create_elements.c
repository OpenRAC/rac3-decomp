#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_widgets.h"
#include "structs/ui_types.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_00682B80 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 mp_widget_parent_element_id __attribute__((section(".data")));
extern u8 mp_colon_text[];


/*
 * Makes the GUI elements of the widget that are not there yet. Each gets an id from
 * `mp_menu_slot_next_id`, is attached to the slot container `mp_widget_parent_element_id` (the
 * value text to the same) and gets its alignment code. Then sets the last-shown value to -999 so
 * the next update redraws it.
 */
void mp_spinner_create_elements(struct MpSpinner *self)
{
    if (self->label_id == -1) {
        self->label_id = mp_menu_slot_next_id();
        gui_create_text(self->label_id);
        gui_container_add(mp_widget_parent_element_id, self->label_id);
        gui_l01_element_set_alignment(self->label_id, 1, 3);
    }
    if (self->label_shadow_id == -1) {
        self->label_shadow_id = mp_menu_slot_next_id();
        gui_create_text(self->label_shadow_id);
        gui_container_add(mp_widget_parent_element_id, self->label_shadow_id);
        gui_element_set_text(self->label_shadow_id, (s32)mp_colon_text);
        gui_l01_element_set_alignment(self->label_shadow_id, 1, 3);
    }
    if (self->value_id == -1) {
        self->value_id = mp_menu_slot_next_id();
        gui_create_text(self->value_id);
        gui_container_add(mp_widget_parent_element_id, self->value_id);
        gui_l01_element_set_alignment(self->value_id, 2, 3);
    }
    self->shown_value = -999;
}
/* localdecomp:end func_L39_00682B80 */
