#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E7E30 */
extern s32 gui_text_table_cell();
typedef struct { s32 buffer_size; s32 cells; s32 gui_slot; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_height; f32 a24[4]; f32 a34[4]; f32 a44[4]; } ListWidgetParams;
typedef struct { u8 active; u8 p1[3]; s32 first_row; s32 cursor; s32 row_count; s32 visible_rows; s32 column_count; s32 gui_slot; s32 scroll_state; f32 a20[4]; f32 a30[4]; f32 a40[4]; f32 top_y; f32 row_height; s32 scroll_offset; u8 p5C[0x4C]; u8 fA8; u8 fA9; u8 pAA[2]; f32 text_scale; s32 cells; } ListWidget;
extern void list_widget_create_elements();
extern void fill_words();
extern void list_widget_set_colors();
/* Initializes a list widget from a parameter block: row and column counts, positions and cell
   buffer, creates its elements, clears the cell states and sets the four state colors. Returns 0
   if the cells do not fit in the buffer size given. */
s32 list_widget_init(ListWidget *list, ListWidgetParams *params) {
    s32 cells_size;
    s32 result = 1;
    s32 column, row, channel;
    list->fA8 = 0;
    list->fA9 = 0;
    { s32 t = params->row_count * 0x24; cells_size = params->column_count * t; }
    if (cells_size >= params->buffer_size) {
        result = 0;
    } else {
        list->first_row = 0;
        list->cursor = 0;
        list->row_count = params->row_count;
        list->visible_rows = params->visible_rows;
        list->column_count = params->column_count;
        list->gui_slot = params->gui_slot;
        list->scroll_state = 0;
        for (channel = 0; channel < 4; channel++) {
            list->a20[channel] = params->a24[channel];
            list->a30[channel] = params->a44[channel];
            list->a40[channel] = params->a34[channel];
        }
        list->top_y = params->top_y;
        list->row_height = params->row_height;
        list->text_scale = params->text_scale;
        list->cells = params->cells;
        list_widget_create_elements(list);
        list->active = 1;
    }
    fill_words(list->cells, 0, cells_size);
    for (column = 0; column < list->column_count; column++) {
        for (row = 0; row < list->row_count; row++) {
            *(s32 *)((u8 *)gui_text_table_cell(list, column, row) + 0x20) = 0;
        }
    }
    list_widget_set_colors(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->scroll_offset = 0;
    return result;
}
/* localdecomp:end func_L39_005E7E30 */

/* localdecomp:start func_L39_005E7FF8 */
/* Returns the address of the 0x24 byte cell at the given column and row of a list widget; the
   text starts the cell and its state is at +0x20. */
s32 gui_text_table_cell(void *list, s32 column, s32 row) {
    return *(s32 *)((u8 *)list + 0xB0) + (*(s32 *)((u8 *)list + 0x14) * row + column) * 0x24;
}
/* localdecomp:end func_L39_005E7FF8 */
