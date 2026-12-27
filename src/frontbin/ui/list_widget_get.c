#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 list_widget_setup();
/* --- end of declarations from other files --- */

extern s32 list_widget_cell(struct ListWidgetSetRowStateList *, s32, s32);

/* localdecomp:start func_003B9BD0 */
extern ListWidgetStorage list_widgets[];
extern s32 list_widgets_constructed;
extern void *list_widget_construct(ListWidgetStorage *);
/* Returns one of the four list widgets, constructing all four on first use. */
s32 *list_widget_get(s32 index) {
    s32 i;
    ListWidgetStorage *p;
    if (list_widgets_constructed == 0) {
        p = list_widgets;
        i = 3;
        do { list_widget_construct(p); i--; p++; } while (i != -1);
        list_widgets_constructed = 1;
    }
    return (s32 *)&list_widgets[index];
}
/* localdecomp:end func_003B9BD0 */

/* localdecomp:start func_003B9C58 */
/* Returns the sum of the words at +4 and +8, on a list widget the selected row (first visible
   row plus cursor). */
s32 list_widget_selected_row(s32 *list) {
    return list[1] + list[2];
}
/* localdecomp:end func_003B9C58 */

/* localdecomp:start func_003B9C68 */
extern void list_widget_build();
extern void fill_words();
extern void list_widget_set_colors();

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 unk_40;
} ListWidgetGetData;

/* Sets up a list from a descriptor (rows, visible rows, columns, positions, cell buffer), builds
   its GUI elements and default colors, and clears every cell's state. Returns 0 if the cells do
   not fit in the buffer, in which case the elements are not built. */
s32 list_widget_setup(ListWidget *list, ListWidgetDesc *desc) {
    s32 cells_size;
    s32 ok = 1;
    s32 i, j, k;
    list->unk_A8 = 0;
    list->unk_A9 = 0;
    { s32 t = desc->row_count * 0x44; cells_size = desc->column_count * t; }
    if (cells_size >= desc->buffer_size) {
        ok = 0;
    } else {
        list->top_row = 0;
        list->cursor = 0;
        list->row_count = desc->row_count;
        list->visible_rows = desc->visible_rows;
        list->column_count = desc->column_count;
        list->parent_id = desc->parent_id;
        list->scroll_state = 0;
        for (k = 0; k < 4; k++) {
            list->unk_20[k] = desc->column_x[k];
            list->unk_30[k] = desc->unk_44[k];
            list->unk_40[k] = desc->unk_34[k];
        }
        list->top_y = desc->list_width;
        list->row_spacing = desc->row_spacing;
        list->text_scale = desc->text_scale;
        list->cell_buffer = desc->cell_buffer;
        list_widget_build(list);
        list->unk_00 = 1;
    }
    fill_words(list->cell_buffer, 0, cells_size);
    for (i = 0; i < list->column_count; i++) {
        for (j = 0; j < list->row_count; j++) {
            ((ListWidgetGetData *)list_widget_cell(list, i, j))->unk_40 = 0;
        }
    }
    list_widget_set_colors(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->unk_58 = 0;
    return ok;
}
/* localdecomp:end func_003B9C68 */

/* localdecomp:start func_003B9E30 */
/* Returns the address of the cell at (column x, row y). Cells are 0x44 bytes each, stored row by
   row from the list's cell buffer. */
s32 list_widget_cell(struct ListWidgetSetRowStateList *list, s32 column, s32 row) {
    return list->unk_B0 + (list->unk_14 * row + column) * 0x44;
}
/* localdecomp:end func_003B9E30 */

/* localdecomp:start func_003B9E50 */
/* Returns the GUI element id of the text in column x, visible row y. */
s32 list_widget_text_id(struct ListWidgetSetColumnFontList *list, s32 column, s32 row) {
    row += 0x4F0000;
    return column * (list->unk_14 * list->unk_10) + row;
}
/* localdecomp:end func_003B9E50 */

/* localdecomp:start func_003B9E70 */
/* Returns the GUI element id of the panel behind a visible row. */
s32 list_widget_row_panel_id(s32 list, s32 row) {
    return row + 0x4F0048;
}
/* localdecomp:end func_003B9E70 */

/* localdecomp:start func_003B9E80 */
/* Returns the GUI element id of the group that holds a column. */
s32 list_widget_column_id(s32 list, s32 column) {
    return column + 0x4F00A9;
}
/* localdecomp:end func_003B9E80 */

/* localdecomp:start func_003B9E90 */
extern s32 gui_slot_release_current_page();
 
/* If the list is active, marks it inactive and releases its GUI slot. Returns 1 if it did. */
s32 list_widget_release(struct ListWidgetReleaseList *list) {
    s32 released = 0;
    if (list->unk_00 != 0) {
        list->unk_00 = 0;
        gui_slot_release_current_page(list->slot);
        released = 1;
    }
    return released;
}
/* localdecomp:end func_003B9E90 */
