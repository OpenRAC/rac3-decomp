#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_create_text(s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);

/* localdecomp:start func_L39_00680B18 */
s32 gui_create_text(s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_text(s32, void *);
extern s32 mp_menu_widget_container_id __attribute__((section(".data")));
extern u8 mp_choice_row_separator_text[];

/*
 * Makes the GUI elements of the widget that are not there yet. Creates the three elements that are
 * missing. Each takes the next id of the current slot (`mp_menu_slot_next_id`), is created
 * (`gui_create_text`), attached to the slot's container `mp_menu_widget_container_id` and anchored
 * (1, 3); the separator gets the text `mp_choice_row_separator_text`.
 */
void mp_choice_row_create_elements(struct MpChoiceRow *self) {
    s32 element;

    if (self->label_id == -1) {
        element = mp_menu_slot_next_id();
        self->label_id = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, self->label_id);
        gui_l01_element_set_alignment(self->label_id, 1, 3);
    }
    if (self->separator_id == -1) {
        element = mp_menu_slot_next_id();
        self->separator_id = element;
        gui_create_text(element);
        gui_element_set_text(self->separator_id, mp_choice_row_separator_text);
        gui_container_add(mp_menu_widget_container_id, self->separator_id);
        gui_l01_element_set_alignment(self->separator_id, 1, 3);
    }
    if (self->value_id == -1) {
        element = mp_menu_slot_next_id();
        self->value_id = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, self->value_id);
        gui_l01_element_set_alignment(self->value_id, 1, 3);
    }
}
/* localdecomp:end func_L39_00680B18 */
