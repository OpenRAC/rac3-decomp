#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
s32 level_sound_play_now(s32, s32, s32);
extern struct MpWidget *mp_menu_widget_init(void *, void *);

/* localdecomp:start func_L39_00682F90 */
/* Sets the offset of the value text from the label. */
void mp_spinner_set_value_offset(struct MpSpinner *self, f32 offset) {
    self->width = offset;
}
/* localdecomp:end func_L39_00682F90 */

/* localdecomp:start func_L39_00682F98 */
/* Returns the current value. */
s32 mp_spinner_get_value(struct MpSpinner *self) {
    return (self->value);
}
/* localdecomp:end func_L39_00682F98 */

/* localdecomp:start func_L39_00682FA0 */
/* Returns 1 when the value differs from the last one shown. */
s32 mp_spinner_value_changed(struct Moby *self) {
    return (self->update) != self->pvar;
}
/* localdecomp:end func_L39_00682FA0 */

LINKER_REMNANT("asm/levels", func_L39_00682FB8);

/* localdecomp:start func_L39_00682FC0 */
extern u8 mp_slider_vtable[];

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpSlider *mp_slider_init(struct MpSlider *widget, struct MpSliderRecord2 *item) {
    struct MpSlider *self = widget;

    mp_menu_widget_init(widget, item);
    self->vtable = mp_slider_vtable;
    self->track_id = -1;
    self->thumb_id = -1;
    self->thumb_highlight_id = -1;
    self->label_id = -1;
    self->value_id = -1;
    widget->minimum = item->minimum;
    widget->maximum = item->maximum;
    widget->value = item->unk_50;
    widget->step = item->step;
    return widget;
}
/* localdecomp:end func_L39_00682FC0 */

/* localdecomp:start func_L39_00683038 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_slider_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_slider_vtable;
    mp_widget_destroy(widget, flags);
}
/* localdecomp:end func_L39_00683038 */
