#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/list_widget_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 list_widget_setup();
extern s32 list_widget_cell(void *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B9BD0 */
typedef struct { u8 b[0xB4]; } ListWidgetStorage;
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
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } ListWidgetParams;
typedef struct { u8 f0; u8 p1[3]; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; f32 a20[4]; f32 a30[4]; f32 a40[4]; f32 f50; f32 f54; s32 f58; u8 p5C[0x4C]; u8 fA8; u8 fA9; u8 pAA[2]; f32 fAC; s32 fB0; } ListWidget;
extern void list_widget_build();
extern void fill_words();
extern void list_widget_set_colors();
/* Sets up a list from a descriptor (rows, visible rows, columns, positions, cell buffer), builds
   its GUI elements and default colors, and clears every cell's state. Returns 0 if the cells do
   not fit in the buffer, in which case the elements are not built. */
s32 list_widget_setup(ListWidget *list, ListWidgetParams *desc) {
    s32 cells_size;
    s32 ok = 1;
    s32 i, j, k;
    list->fA8 = 0;
    list->fA9 = 0;
    { s32 t = desc->fC * 0x44; cells_size = desc->f14 * t; }
    if (cells_size >= desc->f0) {
        ok = 0;
    } else {
        list->f4 = 0;
        list->f8 = 0;
        list->fC = desc->fC;
        list->f10 = desc->f10;
        list->f14 = desc->f14;
        list->f18 = desc->f8;
        list->f1C = 0;
        for (k = 0; k < 4; k++) {
            list->a20[k] = desc->a24[k];
            list->a30[k] = desc->a44[k];
            list->a40[k] = desc->a34[k];
        }
        list->f50 = desc->f1C;
        list->f54 = desc->f20;
        list->fAC = desc->f18;
        list->fB0 = desc->f4;
        list_widget_build(list);
        list->f0 = 1;
    }
    fill_words(list->fB0, 0, cells_size);
    for (i = 0; i < list->f14; i++) {
        for (j = 0; j < list->fC; j++) {
            *(s32 *)((u8 *)list_widget_cell(list, i, j) + 0x40) = 0;
        }
    }
    list_widget_set_colors(list, 0x8066CCFF, 0x80808080, 0x666690CC, 0x80FFFFFF);
    list->f58 = 0;
    return ok;
}
/* localdecomp:end func_003B9C68 */

/* localdecomp:start func_003B9E30 */
/* Returns the address of the cell at (column x, row y). Cells are 0x44 bytes each, stored row by
   row from the list's cell buffer. */
s32 list_widget_cell(void *list, s32 column, s32 row) {
    return *(s32 *)((u8 *)list + 0xB0) + (*(s32 *)((u8 *)list + 0x14) * row + column) * 0x44;
}
/* localdecomp:end func_003B9E30 */

/* localdecomp:start func_003B9E50 */
/* Returns the GUI element id of the text in column x, visible row y. */
s32 list_widget_text_id(void *list, s32 column, s32 row) {
    row += 0x4F0000;
    return column * (*(s32 *)((u8 *)list + 0x14) * *(s32 *)((u8 *)list + 0x10)) + row;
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
s32 list_widget_release(u8 *list) {
    s32 released = 0;
    if (list[0] != 0) {
        list[0] = 0;
        gui_slot_release_current_page(*(s32 *)(list + 0x18));
        released = 1;
    }
    return released;
}
/* localdecomp:end func_003B9E90 */
