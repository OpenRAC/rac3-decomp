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
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00681018 */
/*
 * Class method of the image widget class (vtable `mp_image_widget_vtable`: two sprite elements at +0x64
 * and +0x68 that take turns, a colour at +0x80, the image index at +0x7C): creates the two
 * sprite elements if they do not exist. Each takes the next id of the current slot, is made at
 * the widget's position and scale (`gui_sprite_create`; the first coloured 0x80808080), gets sprite 0
 * and is attached to the slot's container `mp_menu_widget_container_id`. With flag +0x6C clear, flag 0x8000 is
 * set on both. If the image index is below 0x4A it loads the image (`mp_image_widget_load`).
 */
s32 mp_menu_slot_next_id(void);
s32 gui_container_add(s32, s32);
s32 gui_sprite_create(s32, u32, s32, f32, f32, f32, f32);
s32 gui_element_set_sprite(s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
void mp_image_widget_load(void *);
extern s32 mp_menu_widget_container_id __attribute__((section(".data")));

void mp_image_widget_create_elements(void *widget) {
    u8 *self = widget;
    s32 element;

    if (*(s32 *)(self + 0x64) == -1) {
        element = mp_menu_slot_next_id();
        *(s32 *)(self + 0x64) = element;
        gui_sprite_create(element, 0x80808080, 0, *(f32 *)(self + 0x50), *(f32 *)(self + 0x54), *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        gui_element_set_sprite(*(s32 *)(self + 0x64), 0);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)(self + 0x64));
        element = mp_menu_slot_next_id();
        *(s32 *)(self + 0x68) = element;
        gui_sprite_create(element, 0, 0, *(f32 *)(self + 0x50), *(f32 *)(self + 0x54), *(f32 *)(self + 0x58), *(f32 *)(self + 0x5C));
        gui_element_set_sprite(*(s32 *)(self + 0x68), 0);
        gui_container_add(mp_menu_widget_container_id, *(s32 *)(self + 0x68));
        *(s32 *)(self + 0x74) = 0;
        *(u8 *)(self + 0x78) = 0;
        if (*(s32 *)(self + 0x64) >= 0) {
            gui_element_set_flags(*(s32 *)(self + 0x64), 0x8000, *(u8 *)(self + 0x6C) ^ 1);
        }
        if (*(s32 *)(self + 0x68) >= 0) {
            gui_element_set_flags(*(s32 *)(self + 0x68), 0x8000, *(u8 *)(self + 0x6C) ^ 1);
        }
        if (*(u32 *)(self + 0x7C) < 0x4A) {
            mp_image_widget_load(self);
        }
    }
}
/* localdecomp:end func_L39_00681018 */
