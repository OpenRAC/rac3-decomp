#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_widget_start.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_widget_start();
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

/* localdecomp:start func_00393450 */
typedef struct HudWidgetStart {
    s32 pad0;
    s32 v4, v8, vC;
    void (*f10)(struct HudWidgetStart *);
    s32 v14, v18, pad1C;
    s32 a20, a24, a28, a2C;
    void (*a30)(struct HudWidgetStart *);
    s32 a34, a38;
    s32 pad3C[11];
    s32 x68;
} HudWidgetStart;
extern void hud_widget_set_anim();
/* Applies a widget's pending settings: sets its animation, copies the pending flags, maximum,
   value pointer and callbacks into the live fields, runs the init callback and clears the
   pending mark. */
void hud_widget_start(HudWidgetStart *widget) {
    hud_widget_set_anim(widget, widget->a20);
    widget->v4 = widget->a24;
    widget->v14 = widget->a34;
    widget->v18 = widget->a38;
    widget->vC = widget->a2C;
    widget->v8 = widget->a28;
    widget->f10 = widget->a30;
    if (widget->f10) widget->f10(widget);
    widget->x68 = 0;
}
/* localdecomp:end func_00393450 */
