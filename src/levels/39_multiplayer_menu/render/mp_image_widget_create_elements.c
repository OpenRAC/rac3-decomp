#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_container_add(s32, s32);
s32 mp_menu_slot_next_id(void);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00681018 */
s32 mp_menu_slot_next_id(void);
s32 gui_container_add(s32, s32);
s32 gui_sprite_create(s32, u32, s32, f32, f32, f32, f32);
s32 gui_element_set_sprite(s32, s32);
s32 gui_element_set_flags(s32, s32, s32);
void mp_image_widget_load(void *);
extern s32 mp_menu_widget_container_id __attribute__((section(".data")));

/*
 * Makes the two sprites of an image widget, one to show and one to fade in. Creates the two sprite
 * elements if they do not exist. If the image index is below 0x4A it loads the image
 * (`mp_image_widget_load`).
 */
void mp_image_widget_create_elements(void *widget) {
    struct MpImageWidget *self = widget;
    s32 element;

    if (self->sprite_ids[0] == -1) {
        element = mp_menu_slot_next_id();
        self->sprite_ids[0] = element;
        gui_sprite_create(element, 0x80808080, 0, self->x, self->y, self->width, self->height);
        gui_element_set_sprite(self->sprite_ids[0], 0);
        gui_container_add(mp_menu_widget_container_id, self->sprite_ids[0]);
        element = mp_menu_slot_next_id();
        self->sprite_ids[1] = element;
        gui_sprite_create(element, 0, 0, self->x, self->y, self->width, self->height);
        gui_element_set_sprite(self->sprite_ids[1], 0);
        gui_container_add(mp_menu_widget_container_id, self->sprite_ids[1]);
        self->active_sprite = 0;
        self->swap_pending = 0;
        if (self->sprite_ids[0] >= 0) {
            gui_element_set_flags(self->sprite_ids[0], 0x8000, self->fading ^ 1);
        }
        if (self->sprite_ids[1] >= 0) {
            gui_element_set_flags(self->sprite_ids[1], 0x8000, self->fading ^ 1);
        }
        if (self->image < 0x4A) {
            mp_image_widget_load(self);
        }
    }
}
/* localdecomp:end func_L39_00681018 */
