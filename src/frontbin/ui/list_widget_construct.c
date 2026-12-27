#include "common.h"
#include "names/frontbin.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
/* localdecomp:start func_003B9A90 */
extern void *list_widget_construct(struct ListWidgetRecord3 *);
/* Constructs a scrolling list: clears its counters and column arrays and sets the default
   rectangle, highlight and row panel layout. Returns it. */
void *list_widget_construct(struct ListWidgetRecord3 *list) {
    s32 *a = (s32 *)list;
    ListWidgetColumns *o = (ListWidgetColumns *)list;
    s32 i;
    a[1] = 0;
    a[3] = 0;
    a[4] = 0;
    a[5] = 0;
    a[6] = 0;
    a[7] = 0;
    for (i = 0; i < 4; i++) {
        o->x[i] = 0;
        o->y[i] = 0;
        o->z[i] = 0;
    }
    list->inset = 0.01f;
    a[0x14] = 0;
    a[0x15] = 0;
    *(s8 *)list = 0;
    a[0x16] = 0;
    list->height_A4 = 0.006667f;
    list_widget_set_rect(list, 0.5f, 0.6f, 1.0f, 0.41f);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))list_widget_set_highlight)(list, 1, 0.5f, 0.99f, 0.045f, 0.48f, 0.35f);
    list_widget_set_panel_style(list, 1, 0.0265f, 0.00666f, 0.01f);
    list->unk_A9 = 0;
    a[0x1E] = 0;
    return list;
}
/* localdecomp:end func_003B9A90 */
