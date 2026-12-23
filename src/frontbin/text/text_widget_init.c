#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_widget_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AA9D8.c's earlier functions */
extern void widget_init();
void widget_init();

extern s32 gui_default_font[];
typedef struct { u8 pad[4]; f32 *size; u8 p2[0x28-8]; void *font; u8 p3[4]; long l30; s32 text; s32 alignment; } TextWidgetInitView;
/* localdecomp:start func_003AB9F8 */
/* Initializes a text widget: base setup, default font `gui_default_font`, no string, centered alignment
   and scale 1. */
void text_widget_init(TextWidgetInitView *widget) {
    widget_init(widget);
    widget->font = gui_default_font;
    widget->l30 = 1;
    widget->text = 0;
    widget->size[0] = 1.0f;
    widget->size[1] = 1.0f;
    widget->alignment = 1;
}
/* localdecomp:end func_003AB9F8 */
