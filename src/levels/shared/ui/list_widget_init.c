#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L39_005E7E30 */
extern s32 gui_text_table_cell();
typedef struct {
    /* 0x00 */ s32 buffer_size;
    /* 0x04 */ s32 cells;
    /* 0x08 */ s32 gui_slot;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ f32 text_scale;
    /* 0x1C */ f32 top_y;
    /* 0x20 */ f32 row_height;
    /* 0x24 */ f32 unk_24[4];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
} ListWidgetParams;
typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 first_row;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ s32 gui_slot;
    /* 0x1C */ s32 scroll_state;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 top_y;
    /* 0x54 */ f32 row_height;
    /* 0x58 */ s32 scroll_offset;
    /* 0x5C */ u8 unk_5C[0x4C];
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9;
    /* 0xAA */ u8 unk_AA[2];
    /* 0xAC */ f32 text_scale;
    /* 0xB0 */ s32 cells;
} ListWidget;
extern void list_widget_create_elements();
extern void fill_words();
extern void list_widget_set_colors();

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
} ListWidgetInitRow;

/* Initializes a list widget from a parameter block: row and column counts, positions and cell
   buffer, creates its elements, clears the cell states and sets the four state colors. Returns 0
   if the cells do not fit in the buffer size given. */
s32 list_widget_init(ListWidget *list, ListWidgetParams *params) {
    s32 cells_size;
    s32 result = 1;
    s32 column, row, channel;
    list->unk_A8 = 0;
    list->unk_A9 = 0;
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
            list->unk_20[channel] = params->unk_24[channel];
            list->unk_30[channel] = params->unk_44[channel];
            list->unk_40[channel] = params->unk_34[channel];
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
            ((ListWidgetInitRow *)gui_text_table_cell(list, column, row))->unk_20 = 0;
        }
    }
    list_widget_set_colors(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->scroll_offset = 0;
    return result;
}
/* localdecomp:end func_L39_005E7E30 */

/* localdecomp:start func_L39_005E7FF8 */
/*
 * Returns the address of the 0x24 byte cell at the given column and row of a list widget; the text
 * starts the cell and its state is.
 */
s32 gui_text_table_cell(struct ListL39WidgetSetRowStateList *list, s32 column, s32 row) {
    return list->unk_B0 + (list->unk_14 * row + column) * 0x24;
}
/* localdecomp:end func_L39_005E7FF8 */
