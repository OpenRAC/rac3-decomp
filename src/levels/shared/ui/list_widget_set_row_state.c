#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L01_00498928 */
/* Returns GUI element id 0x4F0048 plus the index; the first argument is unused. */
s32 list_widget_row_element_id(s32 list, s32 index) {
    return index + 0x4F0048;
}
/* localdecomp:end func_L01_00498928 */

/* localdecomp:start func_L01_00498938 */
/* Returns GUI element id 0x4F00A9 plus the index, probably a list row's container; the first
   argument is unused. */
s32 list_widget_column_container_id(s32 list, s32 index) {
    return index + 0x4F00A9;
}
/* localdecomp:end func_L01_00498938 */

/* localdecomp:start func_L01_00498948 */
extern u8 *list_widget_cell(u8 *a0, s32 a1, s32 a2);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 state;
} ListWidgetSetRowStateRow;

/* Sets the state word of every cell in one row of a list widget; the state picks the cell's
   color. */
void list_widget_set_row_state(struct ListWidgetSetRowStateList *list, s32 row, s32 state) {
    s32 column;
    for (column = 0; column < list->unk_14; column++) {
        ((ListWidgetSetRowStateRow *)list_widget_cell(list, column, row))->state = state;
    }
}
/* localdecomp:end func_L01_00498948 */
