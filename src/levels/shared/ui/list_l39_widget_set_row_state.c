#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L39_005E8058 */
extern s32 gui_text_table_cell(u8 *a0, s32 a1, s32 a2);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 state;
} ListL39WidgetSetRowStateRow;

/* Sets the state of every column's cell in one row of a list widget. */
void list_l39_widget_set_row_state(struct ListL39WidgetSetRowStateList *list, s32 row, s32 state) {
    s32 column;
    for (column = 0; column < list->unk_14; column++) {
        ((ListL39WidgetSetRowStateRow *)gui_text_table_cell(list, column, row))->state = state;
    }
}
/* localdecomp:end func_L39_005E8058 */
