#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"


/* declared by functions of L39_0067FAE8.c, which this file was cut from */
extern void *mp_menu_widget_init(void *, void *);
extern void mp_widget_destroy(u8 *, s32);
s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00680EB8 */
/* Sets the value column offset to offset and marks it as set (+0x147C = 1). */
void mp_choice_row_set_value_offset(struct MpChoiceRow *self, f32 offset) {
    self->width = offset;
    self->value_offset_set = 1;
}
/* localdecomp:end func_L39_00680EB8 */

/* localdecomp:start func_L39_00680EC8 */
/* Returns the selected option index. */
s32 mp_choice_row_get_selected(struct MpChoiceRow *self) {
    return (self->selected);
}
/* localdecomp:end func_L39_00680EC8 */

/* localdecomp:start func_L39_00680ED0 */
/* Returns the name text of the selected option (+0x68 plus index times 0x50). */
void *mp_choice_row_get_selected_text(struct MpChoiceRow *self) {
    return (u8 *)self + (((self->selected) * 0x50) + 0x68);
}
/* localdecomp:end func_L39_00680ED0 */

/* localdecomp:start func_L39_00680EE8 */
/*
 * Returns 1 when the selected index differs from the previous one, that is, the player changed it.
 */
s32 mp_choice_row_selection_changed(struct MpChoiceRow *self) {
    return (self->selected) != self->previous_selected;
}
/* localdecomp:end func_L39_00680EE8 */

/* localdecomp:start func_L39_00680F00 */
/* Returns the number of options. */
s32 mp_choice_row_get_count(struct MpChoiceRow *self) {
    return (self->count);
}
/* localdecomp:end func_L39_00680F00 */

/* localdecomp:start func_L39_00680F08 */
typedef struct {
    u8 pad[0x48];
    u8 fading;
    s32 image_index;
} S_00680F08_b;
extern u8 mp_image_widget_vtable[];
void *mp_menu_widget_init(void *, void *);

/* Initializes an image widget from its item. */
void *mp_image_widget_init(struct MpImageWidget *widget, u8 *item_data) {
    struct MpImageWidget *self = widget;
    S_00680F08_b *item = (S_00680F08_b *)item_data;
    mp_menu_widget_init(widget, item_data);
    self->sprite_ids[0] = -1;
    self->vtable = mp_image_widget_vtable;
    self->sprite_ids[1] = -1;
    self->image = item->image_index;
    self->buffer = -1;
    self->fading = item->fading;
    self->colour = 0x80808080;
    self->active_sprite = 0;
    self->swap_pending = 0;
    return widget;
}
/* localdecomp:end func_L39_00680F08 */

/* localdecomp:start func_L39_00680F80 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_image_widget_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_image_widget_vtable;
    mp_widget_destroy((u8 *)widget, flags);
}
/* localdecomp:end func_L39_00680F80 */

/* localdecomp:start func_L39_00680FA8 */
s32 gui_element_set_flags(s32, s32, s32);

/* Sets the flags of both sprites of the widget. Always returns 1. */
s32 mp_image_widget_set_flags(struct MpImageWidget *self, s32 mask, s32 value) {
    if (self->sprite_ids[0] != -1) {
        gui_element_set_flags(self->sprite_ids[0], mask, value);
    }
    if (self->sprite_ids[1] != -1) {
        gui_element_set_flags(self->sprite_ids[1], mask, value);
    }
    return 1;
}
/* localdecomp:end func_L39_00680FA8 */
