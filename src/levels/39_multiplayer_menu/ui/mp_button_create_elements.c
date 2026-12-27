#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_button_create_elements.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_006835D8 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_create_text(s32);
extern void gui_container_add(s32, s32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 mp_widget_parent_element_id __attribute__((section(".data")));
extern s32 mp_menu_widget_container_id;

/*
 * Makes the GUI elements of the widget that are not there yet. Creates its four elements when the
 * text element does not exist yet. They are attached to the slot containers
 * `mp_widget_parent_element_id` and `mp_menu_widget_container_id`.
 */
void mp_button_create_elements(struct MpButton *self)
{
    if (self->text_id == -1) {
        self->shadow_id = mp_menu_slot_next_id();
        gui_sprite_create(self->shadow_id, 0x40000000, 0,
                      self->x + 0.008f, self->y + 0.01f,
                      self->width, self->height);
        gui_container_add(mp_widget_parent_element_id, self->shadow_id);
        self->frame_id = mp_menu_slot_next_id();
        gui_sprite_create(self->frame_id, 0x331465B7, 0,
                      self->x, self->y,
                      self->width, self->height);
        gui_container_add(mp_menu_widget_container_id, self->frame_id);
        self->text_id = mp_menu_slot_next_id();
        gui_create_text(self->text_id);
        gui_container_add(mp_widget_parent_element_id, self->text_id);
        self->highlight_id = mp_menu_slot_next_id();
        gui_outline_create(self->highlight_id, 0x332299DE,
                      self->x, self->y,
                      self->width, self->height, 0.004f, 0.005f);
        gui_container_add(mp_menu_widget_container_id, self->highlight_id);
    }
}
/* localdecomp:end func_L39_006835D8 */
