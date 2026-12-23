#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_widget_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AA9D8.c's earlier functions */
extern void widget_destroy();
extern s32 text_widget_vtable[];
extern void widget_destroy(u8 *p, s32 f);

extern s32 text_widget_vtable[];
/* localdecomp:start func_003ABA58 */
extern s32 text_widget_vtable[];

/* Destructor of the text widget: restores its vtable and runs the base widget destructor. */
void text_widget_destroy(void *widget) {
    *(s32 **)((u8 *)widget + 0x24) = &text_widget_vtable[0];
    ((void (*)(void *))widget_destroy)(widget);
}
/* localdecomp:end func_003ABA58 */

/* localdecomp:start func_003ABA80 */
/* Sets the text widget's alignment: 0 left, 1 centered, 2 right. */
void text_widget_set_alignment(void *widget, s32 alignment) {
    *(s32 *)((u8 *)widget + 0x3C) = alignment;
}
/* localdecomp:end func_003ABA80 */

/* localdecomp:start func_003ABA88 */
/* Sets the string a text widget shows. */
void text_widget_set_text(void *widget, s32 text) {
    *(s32 *)((u8 *)widget + 0x38) = text;
}
/* localdecomp:end func_003ABA88 */

/* localdecomp:start func_003ABA90 */
extern void text_width_forward_3(s32, s32, s32, f32);
/* Measures the text widget's string with its font and horizontal scale (`text_width_forward_3`); the
   result is the text width. */
void text_widget_get_width(u8 *widget) {
    text_width_forward_3(*(s32 *)(widget + 0x38), -1, *(s32 *)(widget + 0x28), **(f32 **)(widget + 4));
}
/* localdecomp:end func_003ABA90 */

LINKER_REMNANT("asm/remnants", func_003ABAC0);

/* localdecomp:start func_003ABAC8 */
typedef struct { f32 x, y; } TextWidgetVector;
typedef struct { TextWidgetVector *position; TextWidgetVector *size; u8 p8[4]; s32 *color; f32 *visibility; u8 p14[0x14]; s32 font; u8 p2C[4]; s32 f30; u8 p34[4]; s32 text; s32 alignment; } TextWidget;
extern s32 text_widget_get_width_A6520();
extern long fx_tex0(s32);

extern void font_draw_scaled(f32, f32, f32, s32, s32, s32, s32, s32);
/* Draws a visible text widget that has a string, shifting it left by half or all of its width
   for centered or right alignment. */
void text_widget_draw(TextWidget *widget) {
    s32 width;
    f32 x;
    TextWidgetVector *position;
    TextWidgetVector *size;
    s32 color;
    if (*widget->visibility != 0.0f && widget->text != 0) {
        width = text_widget_get_width_A6520(widget);
        x = widget->position->x;
        switch (widget->alignment) {
        case 0:
            break;
        case 1:
            x -= (f32)(width >> 1);
            break;
        case 2:
            x -= (f32)width;
            break;
        }
        color = *widget->color;
        position = widget->position;
        size = widget->size;
        font_draw_scaled(x, position->y, size->x, color, widget->text, width, ((s32 (*)(s32))fx_tex0)(widget->f30), widget->font);
    }
}
/* localdecomp:end func_003ABAC8 */

/* localdecomp:start func_003ABBE0 */
/* Sets the value a bar widget treats as full. */
void bar_widget_set_max(void *widget, s32 max_value) {
    *(s32 *)((u8 *)widget + 0x34) = max_value;
}
/* localdecomp:end func_003ABBE0 */
