#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004986A8 */
/* Selects a row of a list widget, scrolling so it sits near the middle of the visible rows. Does
   nothing if the row is past the end. */
void list_widget_select_row(void *list, s32 row) {
    s32 row_count;
    s32 visible_rows;
    s32 cursor;
    s32 top_row;

    if (row < (*(s32 *)((u8 *)list + 0xC))) {
        cursor = ((s32) (*(s32 *)((u8 *)list + 0x10)) / 2) - 1;
        *(s32 *)((u8 *)list + 8) = cursor;
        if (cursor < 0) {
            *(s32 *)((u8 *)list + 8) = 0;
        }
        visible_rows = *(s32 *)((u8 *)list + 0x10);
        top_row = row - (*(s32 *)((u8 *)list + 8));
        row_count = *(s32 *)((u8 *)list + 0xC);
        *(s32 *)((u8 *)list + 4) = top_row;
        if ((top_row + visible_rows) >= row_count) {
            *(s32 *)((u8 *)list + 4) = (s32) (row_count - visible_rows);
        } else if (top_row < 0) {
            *(s32 *)((u8 *)list + 4) = 0;
        }
        *(s32 *)((u8 *)list + 8) = (s32) (row - (*(s32 *)((u8 *)list + 4)));
    }
}
/* localdecomp:end func_L01_004986A8 */
