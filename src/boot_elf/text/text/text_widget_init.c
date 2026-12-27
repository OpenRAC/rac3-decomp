#include "common.h"
#include "names/boot_elf.h"
#include "structs/text_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3AAD90.c's earlier functions */
extern void widget_init();
void widget_init();

extern s32 default_text_font[];
/* localdecomp:start func_003ABDB0 */
/* Initializes a text widget: base setup, default font `default_text_font`, no string, centered alignment
   and scale 1. */
void text_widget_init(TextWidgetInitView *widget) {
    widget_init(widget);
    widget->font = default_text_font;
    widget->unk_30 = 1;
    widget->text = 0;
    widget->size[0] = 1.0f;
    widget->size[1] = 1.0f;
    widget->alignment = 1;
}
/* localdecomp:end func_003ABDB0 */
