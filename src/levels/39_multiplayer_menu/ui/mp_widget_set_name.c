#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x47];
    /* 0x47 */ s8 unk_47;
} MpWidgetSetNameWidget;


LINKER_REMNANT("asm/levels", func_L39_0067F8A8);

/* localdecomp:start func_L39_0067F8B0 */
void mp_strncpy(s32, s32, s32);
/* Sets the name of a widget, at most 0x33 characters. A null text changes nothing. */
void mp_widget_set_name(void *widget, s32 text) {
    if (text != 0) {
        mp_strncpy(widget + 0x14, text, 0x33);
        ((MpWidgetSetNameWidget *)widget)->unk_47 = 0;
    }
}
/* localdecomp:end func_L39_0067F8B0 */

/* localdecomp:start func_L39_0067F8E8 */
/*
 * Returns the place of a widget on the screen: its own offset and the places of all its parents.
 * Gives the widget's absolute position: asks its parent for its own position through the parent's
 * class method and adds the widget's own offset. Both outputs are 0 for a widget without a parent.
 */
void mp_widget_get_position(struct MpWidget *widget, f32 *x_out, f32 *y_out) {
    *x_out = 0.0f;
    *y_out = 0.0f;
    if (widget->parent != 0) {
        widget->parent->vtable->get_position(widget->parent, x_out, y_out);
    }
    *x_out += widget->x;
    *y_out += widget->y;
}
/* localdecomp:end func_L39_0067F8E8 */

/* localdecomp:start func_L39_0067F968 */
/* Returns the widget's scale through the two pointers. */
void mp_widget_get_scale(struct MpWidgetGetScaleWidget *widget, f32 *scale_x, f32 *scale_y) {
    *scale_x = widget->unk_58;
    *scale_y = widget->unk_5C;
}
/* localdecomp:end func_L39_0067F968 */

LINKER_REMNANT("asm/levels", func_L39_0067F980);

/* localdecomp:start func_L39_0067F988 */
/*
 * Returns 0. A do-nothing class method.
 */
s32 mp_widget_set_size(void) {
    return 0;
}
/* localdecomp:end func_L39_0067F988 */
