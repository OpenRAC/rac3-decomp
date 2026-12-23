#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

LINKER_REMNANT("asm/levels", func_L39_0067F8A8);

/* localdecomp:start func_L39_0067F8B0 */
/*
 * If arg1 is not 0 copies up to 0x33 characters of it to the name text at +0x14 of the widget
 * arg0 and ends it at +0x47.
 */
void mp_strncpy(s32, s32, s32);
void mp_widget_set_name(void *widget, s32 text) {
    if (text != 0) {
        mp_strncpy(widget + 0x14, text, 0x33);
        *(s8 *)((u8 *)widget + 0x47) = 0;
    }
}
/* localdecomp:end func_L39_0067F8B0 */

/* localdecomp:start func_L39_0067F8E8 */
/*
 * mp_widget_get_position: Gives the widget's absolute position: asks its parent (+0x10) for its
 * own position through the parent's class method at +0x30 and adds the widget's own offset
 * (+0x50, +0x54). Both outputs are 0 for a widget without a parent.
 */
typedef struct S_0067F8E8_V { u8 pad0[0x30]; void (*get_position)(void *, f32 *, f32 *); } S_0067F8E8_V;
typedef struct S_0067F8E8_O { u8 pad0[0x60]; S_0067F8E8_V *vtable; } S_0067F8E8_O;
typedef struct MpWidgetPlacement { u8 pad0[0x10]; S_0067F8E8_O *parent; u8 pad14[0x3C]; f32 offset_x; f32 offset_y; } MpWidgetPlacement;

void mp_widget_get_position(MpWidgetPlacement *widget, f32 *x_out, f32 *y_out) {
    *x_out = 0.0f;
    *y_out = 0.0f;
    if (widget->parent != 0) {
        widget->parent->vtable->get_position(widget->parent, x_out, y_out);
    }
    *x_out += widget->offset_x;
    *y_out += widget->offset_y;
}
/* localdecomp:end func_L39_0067F8E8 */

/* localdecomp:start func_L39_0067F968 */
/*
 * Returns the widget's scale (+0x58, +0x5C) through the two pointers.
 */
void mp_widget_get_scale(void *widget, f32 *scale_x, f32 *scale_y) {
    *scale_x = *(f32 *)((u8 *)widget + 0x58);
    *scale_y = *(f32 *)((u8 *)widget + 0x5C);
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
