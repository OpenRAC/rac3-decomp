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
s32 gui_element_set_text(s32, void *);

/* localdecomp:start func_L39_00680230 */
/*
 * Class method of the Yes/No toggle row class (vtable `mp_toggle_row_vtable`: a label at +0x68, a
 * separator at +0x6C and the value at +0x70): creates the three elements that do not exist yet.
 * Each takes the next id of the current slot (`mp_menu_slot_next_id`), is created (`gui_create_text`),
 * attached to the slot's container `mp_menu_widget_container_id` and anchored (`gui_l01_element_set_alignment`): the label
 * with anchor 1, the separator with the text `mp_choice_row_separator_text`, and the value with anchor 2.
 */
s32 gui_create_text(s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_text(s32, void *);
extern s32 mp_menu_widget_container_id;
__asm__(".extern D_L39_0024736C, 16");
extern u8 mp_choice_row_separator_text[];

void mp_toggle_row_create_elements(void *self) {
    s32 element;

    if (*(s32 *)((u8 *)self + 0x68) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)((u8 *)self + 0x68) = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x68));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x68), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x6C) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)((u8 *)self + 0x6C) = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x6C));
        gui_element_set_text(*(s32 *)((u8 *)self + 0x6C), mp_choice_row_separator_text);
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x6C), 1, 3);
    }
    if (*(s32 *)((u8 *)self + 0x70) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)((u8 *)self + 0x70) = element;
        gui_create_text(element);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)((u8 *)self + 0x70));
        gui_l01_element_set_alignment(*(s32 *)((u8 *)self + 0x70), 2, 3);
    }
}
/* localdecomp:end func_L39_00680230 */
