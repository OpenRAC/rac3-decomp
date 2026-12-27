#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/moby.h"
#include "structs/mp_widgets.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x48];
    s32 style;
} MpButtonItem;


typedef void (*Fn_00686768)(void *);

/* declared by functions of L39_00681758.c, which this file was cut from */
extern void mp_widget_destroy(u8 *, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern struct MpWidget *mp_menu_widget_init(void *, void *);

/* localdecomp:start func_L39_00683420 */

/*
 * Sets the font of both texts of the slider. Calls `gui_element_set_font` on its first two
 * elements with 1 when arg1 is 1, otherwise 2. Returns 1.
 */
s32 mp_slider_set_all_elements_s32(struct MpSlider *self, s32 font_mode) {
    s32 mode = 2;

    if (font_mode == 1) {
        mode = 1;
    }
    if (self->label_id != -1) {
        gui_element_set_font(self->label_id, mode);
    }
    if (self->value_id != -1) {
        gui_element_set_font(self->value_id, mode);
    }
    return 1;
}
/* localdecomp:end func_L39_00683420 */

/* localdecomp:start func_L39_00683490 */
s32 gui_element_set_flags(s32, s32, s32);

/*
 * Sets the flags of both texts of the slider. Sets flags (mask arg1, value arg2) on its first two
 * elements with gui_element_set_flags. Returns 1 if any returned non-zero.
 */
s32 mp_slider_set_flags(struct MpSlider *self, s32 mask, s32 value) {
    s32 result = 0;

    if (self->label_id != -1) {
        result = gui_element_set_flags(self->label_id, mask, value);
    }
    if (self->value_id != -1) {
        result |= gui_element_set_flags(self->value_id, mask, value);
    }
    return result != 0;
}
/* localdecomp:end func_L39_00683490 */

/* localdecomp:start func_L39_00683510 */
/* Sets the value, clamped to the minimum and maximum. */
void mp_slider_set_value(struct MpSlider *self, s32 value) {
    s32 limit;

    limit = self->maximum;
    self->value = value;
    if ((limit < value) || (limit = (self->minimum), ((value < limit) != 0))) {
        self->value = limit;
    }
}
/* localdecomp:end func_L39_00683510 */

/* localdecomp:start func_L39_00683540 */
/* Returns the current value. */
s32 mp_slider_get_value(struct MpSlider *self) {
    return (self->value);
}
/* localdecomp:end func_L39_00683540 */

LINKER_REMNANT("asm/levels", func_L39_00683548);

/* localdecomp:start func_L39_00683550 */
extern u8 mp_button_vtable[];

/* Initializes the widget from its item. Its GUI elements are made later. */
struct MpButton *mp_button_init(struct MpButton *self, MpButtonItem *item) {
    mp_menu_widget_init(self, item);
    self->vtable = mp_button_vtable;
    self->text_id = -1;
    self->frame_id = -1;
    self->highlight_id = -1;
    self->shadow_id = -1;
    self->style = item->style;
    return self;
}
/* localdecomp:end func_L39_00683550 */

/* localdecomp:start func_L39_006835B0 */

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_button_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags)
{
    widget->unk_60 = mp_button_vtable;
    mp_widget_destroy((u8 *)widget, flags);
}
/* localdecomp:end func_L39_006835B0 */
