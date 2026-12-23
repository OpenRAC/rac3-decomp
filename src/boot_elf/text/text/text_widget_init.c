#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_widget_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AAD90.c's earlier functions */
extern void widget_init();
void widget_init();

extern s32 default_text_font[];
typedef struct { u8 pad[4]; f32 *size; u8 p2[0x28-8]; void *font; u8 p3[4]; long l30; s32 text; s32 alignment; } TextWidgetInitView;
/* localdecomp:start func_003ABDB0 */
/* Initializes a text widget: base setup, default font `default_text_font`, no string, centered alignment
   and scale 1. */
void text_widget_init(TextWidgetInitView *widget) {
    widget_init(widget);
    widget->font = default_text_font;
    widget->l30 = 1;
    widget->text = 0;
    widget->size[0] = 1.0f;
    widget->size[1] = 1.0f;
    widget->alignment = 1;
}
/* localdecomp:end func_003ABDB0 */
