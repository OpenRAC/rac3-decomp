#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L01_00498F18 */
extern s32 list_widget_text_id(void *, s32, s32);
extern s32 gui_element_set_font(s32, s32);

/* Sets the font of one column's text elements in every visible row of a list widget. */
void list_widget_set_column_font(struct ListWidgetSetColumnFontList *list, s32 column, s32 font)
{
    s32 row;

    for (row = 0; row < list->unk_10 + 2; row++) {
        gui_element_set_font(list_widget_text_id(list, column, row), font);
    }
}
/* localdecomp:end func_L01_00498F18 */
