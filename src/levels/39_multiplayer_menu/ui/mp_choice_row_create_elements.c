#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct MpToggleRowWidget {
    u8 pad[0x68];
    s32 f68;
    s32 f6C;
    s32 f70;
} MpToggleRowWidget;

/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_create_text(s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);

/* localdecomp:start func_L39_00680B18 */
/*
 * Class method of the choice row class (vtable `mp_choice_row_vtable`; label, separator and option text
 * elements at +0x1470, +0x1474 and +0x1478): creates the three elements that are missing. Each
 * takes the next id of the current slot (`mp_menu_slot_next_id`), is created (`gui_create_text`),
 * attached to the slot's container `mp_menu_widget_container_id` and anchored (1, 3); the separator gets the
 * text `mp_choice_row_separator_text`.
 */
s32 gui_create_text(s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_text(s32, void *);
extern s32 mp_menu_widget_container_id __attribute__((section(".data")));
extern u8 mp_choice_row_separator_text[];

void mp_choice_row_create_elements(void *self) {
    s32 element;

    if (*(s32 *)((u8 *)self + 0x1470) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)((u8 *)self + 0x1470) = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x1470));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x1470), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x1474) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)((u8 *)self + 0x1474) = element;
        gui_create_text(element);
        gui_element_set_text(*(s32 *)((u8 *)self + 0x1474), mp_choice_row_separator_text);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x1474));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x1474), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x1478) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)((u8 *)self + 0x1478) = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x1478));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x1478), 1, 3);
    }
}
/* localdecomp:end func_L39_00680B18 */
