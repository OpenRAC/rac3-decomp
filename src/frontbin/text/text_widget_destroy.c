#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_widget_destroy.h"
#include "structs/frontbin_records.h"
#include "structs/vector.h"
#include "structs/boot_elf_records.h"
#include "structs/text_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3AA9D8.c's earlier functions */
extern void widget_destroy();
extern s32 text_widget_vtable[];
extern void widget_destroy(u8 *p, s32 f);

/* localdecomp:start func_003ABA58 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 alignment;
} TextWidgetDestroyWidgetView;


/* Destructor of the text widget: restores its vtable and runs the base widget destructor. */
void text_widget_destroy(struct BarWidgetDestroyRecord2 *widget) {
    widget->unk_24 = &text_widget_vtable[0];
    ((void (*)(void *))widget_destroy)(widget);
}
/* localdecomp:end func_003ABA58 */

/* localdecomp:start func_003ABA80 */
/* Sets the text widget's alignment: 0 left, 1 centered, 2 right. */
void text_widget_set_alignment(TextWidgetDestroyWidgetView *widget, s32 alignment) {
    widget->alignment = alignment;
}
/* localdecomp:end func_003ABA80 */

/* localdecomp:start func_003ABA88 */
/* Sets the string a text widget shows. */
void text_widget_set_text(struct Widget2 *widget, s32 text) {
    widget->color = text;
}
/* localdecomp:end func_003ABA88 */

/* localdecomp:start func_003ABA90 */
extern void text_width_forward_3(s32, s32, s32, f32);
/* Measures the text widget's string with its font and horizontal scale (`text_width_forward_3`); the
   result is the text width. */
void text_widget_get_width(struct TextWidgetGetWidthWidget *widget) {
    text_width_forward_3(widget->unk_38, -1, widget->unk_28, *widget->unk_04);
}
/* localdecomp:end func_003ABA90 */

LINKER_REMNANT("asm/remnants", func_003ABAC0);

/* localdecomp:start func_003ABAC8 */
extern s32 text_widget_get_width_A6520();
extern long fx_tex0(s32);

extern void font_draw_scaled(f32, f32, f32, s32, s32, s32, s32, s32);
/* Draws a visible text widget that has a string, shifting it left by half or all of its width
   for centered or right alignment. */
void text_widget_draw(TextWidget *widget) {
    s32 width;
    f32 x;
    Vec2f *position;
    Vec2f *size;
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
        font_draw_scaled(x, position->y, size->x, color, widget->text, width, ((s32 (*)(s32))fx_tex0)(widget->unk_30), widget->font);
    }
}
/* localdecomp:end func_003ABAC8 */

/* localdecomp:start func_003ABBE0 */
/* Sets the value a bar widget treats as full. */
void bar_widget_set_max(struct Widget2 *widget, s32 max_value) {
    widget->max_value = max_value;
}
/* localdecomp:end func_003ABBE0 */
