#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_slider_create_elements.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
s32 level_sound_play_now(s32, s32, s32);

/* localdecomp:start func_L39_00683060 */
extern s32 mp_menu_slot_next_id(void);
extern void gui_container_add(s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 mp_widget_parent_element_id;
__asm__(".extern D_0024736C, 16");
extern s32 mp_menu_widget_container_id;

/*
 * Makes the GUI elements of the widget that are not there yet. They are attached to the slot
 * container `mp_widget_parent_element_id` (the highlight to `mp_menu_widget_container_id`).
 */
void mp_slider_create_elements(struct MpSlider *self)
{
    if (self->track_id == -1) {
        self->track_id = mp_menu_slot_next_id();
        /* The second argument of `gui_sprite_create` and `gui_outline_create` is probably the element's
           color, not a sprite. */
        gui_sprite_create(self->track_id, 0x60000000, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        gui_container_add(mp_widget_parent_element_id, self->track_id);
    }
    if (self->thumb_id == -1) {
        self->thumb_id = mp_menu_slot_next_id();
        gui_sprite_create(self->thumb_id, 0x331465B7, 0.0f, 0.0f, 0.0f, 0.0f, 0);
        gui_container_add(mp_widget_parent_element_id, self->thumb_id);
    }
    if (self->thumb_highlight_id == -1) {
        self->thumb_highlight_id = mp_menu_slot_next_id();
        gui_outline_create(self->thumb_highlight_id, 0x706EC8FF, 0.0f, 0.0f, 0.0f, 0.0f, 0.004f, 0.005f);
        gui_container_add(mp_menu_widget_container_id, self->thumb_highlight_id);
    }
}
/* localdecomp:end func_L39_00683060 */
