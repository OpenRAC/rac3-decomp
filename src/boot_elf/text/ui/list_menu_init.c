#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/save_types.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern f32 menu_panel_x, menu_panel_y, menu_panel_width, menu_panel_height, menu_panel_border_x, menu_panel_border_y;

/* localdecomp:start func_003B9E48 */
extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
/* Initializes a scrolling list menu: clears its rows and columns and sets the default panel,
   highlight and row bar placement. Returns the list. */
struct ListWidgetRecord3 *list_widget_construct(struct ListWidgetRecord3 *list) {
    struct ListWidgetConstructWords *words = list;
    ListWidgetColumns *columns = (ListWidgetColumns *)list;
    s32 i;
    words->unk_04 = 0;
    words->unk_0C = 0;
    words->unk_10 = 0;
    words->unk_14 = 0;
    words->unk_18 = 0;
    words->unk_1C = 0;
    for (i = 0; i < 4; i++) {
        columns->x[i] = 0;
        columns->y[i] = 0;
        columns->z[i] = 0;
    }
    list->inset = 0.01f;
    words->unk_50 = 0;
    words->unk_54 = 0;
    list->list = 0;
    words->unk_58 = 0;
    list->height_A4 = 0.006667f;
    list_widget_set_rect(list, 0.5f, 0.6f, 1.0f, 0.41f);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))list_widget_set_highlight)(list, 1, 0.5f, 0.99f, 0.045f, 0.48f, 0.35f);
    list_widget_set_panel_style(list, 1, 0.0265f, 0.00666f, 0.01f);
    list->unk_A9 = 0;
    words->unk_78 = 0;
    return list;
}
/* localdecomp:end func_003B9E48 */
