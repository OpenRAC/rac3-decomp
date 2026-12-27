#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L39_00683268 */
extern s32 gui_element_set_position(s32, f32, f32);
extern f32 lerp(f32, f32, f32);

/*
 * Per-frame update of a slider: keeps the value within its limits and places the track and the
 * thumb. Clamps the value, shows or hides the three elements with the widget state, places the
 * track at the widget position (scaled to 0.4 of its height) and the thumb and its highlight along
 * the track in proportion to the value (`lerp` interpolates between the track's ends, less a
 * quarter of its height).
 */
void mp_slider_update(void *self_ptr) {
    struct MpSlider *self = self_ptr;
    f32 x, y, width, height;
    f32 thumb_x;

    if (self->thumb_id == -1) {
        return;
    }
    if (self->value > self->maximum) {
        self->value = self->maximum;
    } else if (self->value < self->minimum) {
        self->value = self->minimum;
    }
    gui_element_set_flags(self->thumb_id, 1, self->state != 0);
    gui_element_set_flags(self->thumb_highlight_id, 1, self->state != 0);
    gui_element_set_flags(self->track_id, 1, self->state != 0);
    if (self->state != 0) {
        (self->vtable)->get_position(self, &x, &y);
        (self->vtable)->get_size(self, &width, &height);
        gui_element_set_position(self->track_id, x, y);
        gui_element_set_size(self->track_id, self->width, self->height * 0.4f);
        thumb_x = lerp(x - width * 0.5f + height * 0.25f, x + width * 0.5f - height * 0.25f,
                            (f32)(self->value - self->minimum) /
                            (f32)(self->maximum - self->minimum));
        gui_element_set_position(self->thumb_id, thumb_x, y);
        gui_element_set_position(self->thumb_highlight_id, thumb_x, y);
        gui_element_set_size(self->thumb_id, self->height * 0.5f, self->height);
        gui_element_set_size(self->thumb_highlight_id, self->height * 0.5f, self->height);
    }
}
/* localdecomp:end func_L39_00683268 */
