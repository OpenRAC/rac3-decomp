#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L01_004986A8 */
/* Selects a row of a list widget, scrolling so it sits near the middle of the visible rows. Does
   nothing if the row is past the end. */
void list_widget_select_row(struct ListWidgetSelectRecord *list, s32 row) {
    s32 row_count;
    s32 visible_rows;
    s32 cursor;
    s32 top_row;

    if (row < (list->row_count)) {
        cursor = ((s32) (list->visible_rows) / 2) - 1;
        list->cursor = cursor;
        if (cursor < 0) {
            list->cursor = 0;
        }
        visible_rows = list->visible_rows;
        top_row = row - (list->cursor);
        row_count = list->row_count;
        list->top_row = top_row;
        if ((top_row + visible_rows) >= row_count) {
            list->top_row = (s32) (row_count - visible_rows);
        } else if (top_row < 0) {
            list->top_row = 0;
        }
        list->cursor = (s32) (row - (list->top_row));
    }
}
/* localdecomp:end func_L01_004986A8 */
