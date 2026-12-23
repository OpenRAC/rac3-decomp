#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_widget_start.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void hud_widget_start();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393830 */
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
/* Starts a widget with its pending settings: sets its animation, copies the pending values and
   callbacks into the live ones and runs the init callback. */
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
/* localdecomp:end func_00393830 */
