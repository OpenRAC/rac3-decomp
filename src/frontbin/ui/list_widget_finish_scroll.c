#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void list_widget_set_highlight(struct ListWidgetRecord5 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(struct ListWidgetRecord3 *, f32, f32, f32, f32);

/* declarations of 3B9BD0.c's earlier functions */
extern s32 list_widget_text_id(void *, s32, s32);
extern s32 list_widget_row_panel_id(s32, s32);
extern void list_widget_finish_scroll(void *);
extern void list_widget_position_rows(void *);
extern void list_widget_handle_input(void *, s32);
extern void list_widget_refresh_cells(void *);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 list_widget_cell(void *p, s32 x, s32 y);
extern s32 list_widget_text_id(void *p, s32 x, s32 y);
extern s32 list_widget_row_panel_id(s32 a0, s32 a1);

/* localdecomp:start func_003BA6D0 */
/* Once the scroll offset exceeds one row height, moves the first visible row by one in the
   scroll's direction, keeps it within the rows and ends the scroll. */
void list_widget_finish_scroll(void *list)
{
  f32 row_height;
  f32 offset;
  s32 temp_2_2;
  s32 temp_2;
  s32 scroll_state;
  s32 row_count;
  s32 clamped_top;
  s32 top;
  offset = ((struct ListWidgetRecord2 *) list)->offset;
  row_height = ((struct ListWidgetRecord2 *) list)->row_height;
  if ((row_height < offset) || (offset < (-row_height)))
  {
    scroll_state = ((struct ListWidgetRecord2 *) list)->scroll_state;
    switch (scroll_state)
    {
      case 3:

      case 1:
        temp_2 = (((struct ListWidgetRecord2 *) list)->unk_04) + 1;
        ((struct ListWidgetRecord2 *) list)->unk_04 = temp_2;
        top = temp_2;
        break;

      default:
        temp_2_2 = (((struct ListWidgetRecord2 *) list)->unk_04) - 1;
        ((struct ListWidgetRecord2 *) list)->unk_04 = temp_2_2;
        top = temp_2_2;
        break;

    }

    row_count = ((struct ListWidgetRecord2 *) list)->row_count;
    clamped_top = (top > (-1)) ? (top) : (0);
    ((struct ListWidgetRecord2 *) list)->offset = 0.0f;
    ((struct ListWidgetRecord2 *) list)->scroll_state = 0;
    ((struct ListWidgetRecord2 *) list)->unk_04 = (s32) ((clamped_top < row_count) ? (clamped_top) : (row_count - 1));
  }
}
/* localdecomp:end func_003BA6D0 */

/* localdecomp:start func_003BA770 */
/* Keeps the first visible row (+4) below the row count. */
void list_widget_clamp_top_row(s32 *list) {
    s32 row_count = list[3];
    if (list[1] >= row_count) {
        list[1] = row_count - 1;
    }
}
/* localdecomp:end func_003BA770 */

/* localdecomp:start func_003BA790 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 column_x[12];
    /* 0x50 */ f32 top_y;
    /* 0x54 */ f32 row_spacing;
    /* 0x58 */ f32 scroll_offset;
    /* 0x5C */ f32 highlight_x;
    /* 0x60 */ u8 unk_60[0x10];
    /* 0x70 */ f32 bar_x_offset;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ f32 highlight_y_offset;
    /* 0x7C */ u8 unk_7C[0x20];
    /* 0x9C */ u32 bar_count;
} ListWidgetTextLayout;
/* Positions every text element from the column positions, top, row height and scroll offset, and
   the row panels along with the first column. */
void list_widget_position_rows(void *list) {
    ListWidgetTextLayout *o = list;
    s32 column;
    s32 row;
    u32 k;
    f32 y;
    for (column = 0; column < o->column_count; column++) {
        y = o->top_y + o->scroll_offset - o->row_spacing;
        for (row = 0; row < o->visible_rows + 2; row++) {
            gui_element_set_position_by_id(list_widget_text_id(o, column, row), o->column_x[column], y + o->row_spacing * row - o->highlight_y_offset);
        }
        if (column == 0) {
            for (k = 0; k < o->bar_count; k++) {
                gui_element_set_position_by_id(list_widget_row_panel_id((s32)o, k), o->highlight_x, y + (f32)(k - 1) * o->row_spacing + o->bar_x_offset);
            }
        }
    }
}
/* localdecomp:end func_003BA790 */

/* localdecomp:start func_003BA920 */
extern void level_sound_play(s32, s32, s32);
extern void gui_highlight_apply_pulse(s32);
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 first_row;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 row_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s32 scroll_state;
    /* 0x20 */ u8 unk_20[0x30];
    /* 0x50 */ f32 top_y;
    /* 0x54 */ f32 row_height;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 highlight_x;
    /* 0x60 */ u8 unk_60[8];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 unk_6C[0xC];
    /* 0x78 */ f32 highlight_y_offset;
} ListWidgetCursorView;
typedef struct {
    /* 0x00 */ u8 p[0x40];
    /* 0x40 */ s32 unk_40;
} ListCellStateView;
/* Moves the list cursor on up (0x1000) or down (0x4000), skipping rows whose cell state is 4 and
   scrolling when the cursor leaves the visible rows, then places the highlight on the cursor. */
void list_widget_handle_input(void *list, s32 pressed) {
    ListWidgetCursorView *o = list;
    f32 top_y = o->top_y;
    f32 row_height = o->row_height;
    f32 y;
    if (pressed & 0x1000) {
        s32 n, j, d;
        n = o->first_row + o->cursor;
        j = n - 1;
        if (n > 0) {
            while (j > 0 && ((ListCellStateView *)list_widget_cell(o, 0, j))->unk_40 == 4) j--;
            if (((ListCellStateView *)list_widget_cell(o, 0, j))->unk_40 != 4) {
                d = n - j;
                if (d <= o->cursor + 1) {
                    o->cursor = j - o->first_row;
                } else {
                    s32 t;
                    t = o->first_row + 1;
                    o->first_row = t - (d - o->cursor);
                    o->cursor = -1;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
        if (o->cursor < 0) {
            o->cursor = 0;
            if (o->first_row - 1 >= 0) o->scroll_state = 2;
        }
    } else if (pressed & 0x4000) {
        s32 n, j, d;
        n = o->first_row + o->cursor;
        j = n + 1;
        if (n < o->row_count - 1) {
            while (j < o->row_count - 1 && ((ListCellStateView *)list_widget_cell(o, 0, j))->unk_40 == 4) j++;
            if (((ListCellStateView *)list_widget_cell(o, 0, j))->unk_40 != 4) {
                d = j - n;
                if (d <= o->visible_rows - o->cursor) {
                    o->cursor = j - o->first_row;
                } else {
                    o->cursor = o->visible_rows;
                    o->first_row = j - o->visible_rows;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
        if (o->visible_rows - 1 < o->cursor) {
            o->cursor = o->visible_rows - 1;
            {
                s32 t = o->first_row + 1;
                if (!(o->row_count - o->visible_rows < t)) o->scroll_state = 1;
            }
        }
    }
    y = top_y + (f32)o->cursor * row_height;
    gui_element_set_position_by_id(0x4F00B0, o->highlight_x, y - o->unk_68);
    gui_element_set_position_by_id(0x4F00AF, o->highlight_x, y - o->highlight_y_offset);
    gui_element_set_position_by_id(0x4F00B1, o->highlight_x, y + o->unk_68);
    gui_highlight_apply_pulse(0x4F00AF);
}
/* localdecomp:end func_003BA920 */

LINKER_REMNANT("asm/remnants", func_003BABA8);

/* localdecomp:start func_003BABB0 */
/* Stores the highlight's layout: center x, width, height, end image offset and end image angle,
   and resets its vertical offset to 0. */
void list_widget_set_highlight(struct ListWidgetRecord5 *list, float x, float width, float height, float end_offset, float end_angle) {
    struct ListWidgetSetValues *values = list;
    
    values->width = width; // $f13 -> 0x60
    values->height = height; // $f14 -> 0x64
    values->end_offset = end_offset; // $f15 -> 0x68
    values->end_angle = end_angle; // $f16 -> 0x6c
    values->unk_5C = x; // $f12 -> 0x5c
    
    list->unk_78 = 0;          // $zero -> 0x78
}
/* localdecomp:end func_003BABB0 */

/* localdecomp:start func_003BABD0 */
/* Stores the list rectangle: position and size. */
void list_widget_set_rect(struct ListWidgetRecord3 *list, f32 x, f32 y, f32 width, f32 height) {
    __asm__ volatile (
        "swc1 $15, 0x88($4)\n"
        "swc1 $12, 0x7c($4)\n"
        "swc1 $13, 0x80($4)\n"
        :: "r"(list)
    );
    list->width = width;
}
/* localdecomp:end func_003BABD0 */

extern s32 gui_element_set_colour_by_id();
/* localdecomp:start func_003BABE8 */
extern s32 list_widget_text_id();
/* Colors a text element according to its cell's state: 0 to 3 pick the matching list color, 4
   uses color 1. */
void list_widget_color_cell(ListWidgetColors *list, s32 column, s32 visible_row, s32 row) {
    s32 element;
    switch (((ListCellColorState *)list_widget_cell(list, column, row))->state) {
    case 0:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->unk_8C);
        break;
    case 1:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->unk_90);
        break;
    case 2:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->unk_94);
        break;
    case 3:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->unk_98);
        break;
    case 4:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->unk_90);
        break;
    }
}
/* localdecomp:end func_003BABE8 */

/* localdecomp:start func_003BACD8 */
extern s32 gui_element_set_flags_by_id();
extern s32 gui_element_set_text_by_id();
extern void list_widget_clamp_top_row(s32 *);
/* Refreshes the text and color of each column's elements from the cells, starting one row above
   the first visible row so scrolling has something to show. Elements with no row are hidden. */
void list_widget_refresh_cells(void *list) {
    ListWidgetRefreshView *w = list;
    s32 i;
    s32 row;
    s32 rows_left;
    s32 element;
    s32 value;
    list_widget_clamp_top_row((s32 *)w);
    for (i = 0; i < w->unk_14; i++) {
        {
            row = w->row;
            value = row - 1;
            rows_left = w->rows_left;
            if (value <= -1) value = 0;
            element = list_widget_text_id(w, i, 0);
            gui_element_set_text_by_id(element, list_widget_cell(w, i, value));
            list_widget_color_cell(w, i, 0, value);
            if (row != 0) {
                gui_element_set_flags_by_id(list_widget_text_id(w, i, 0), 1, 1);
            } else {
                gui_element_set_flags_by_id(list_widget_text_id(w, i, 0), 1, 0);
            }
            element = 1;
            if (rows_left > 0) {
                do {
                    if (row >= 0 && row < w->unk_0C) {
                        gui_element_set_flags_by_id(list_widget_text_id(w, i, element), 1, 1);
                        value = list_widget_text_id(w, i, element);
                        gui_element_set_text_by_id(value, list_widget_cell(w, i, row));
                        list_widget_color_cell(w, i, element, row);
                    } else {
                        gui_element_set_flags_by_id(list_widget_text_id(w, i, element), 1, 0);
                    }
                    element++;
                    rows_left--;
                    row++;
                } while (rows_left > 0);
            }
            if (row != w->unk_0C) {
                gui_element_set_flags_by_id(list_widget_text_id(w, i, element), 1, 1);
                if (row >= w->unk_0C) row--;
                value = list_widget_text_id(w, i, element);
                gui_element_set_text_by_id(value, list_widget_cell(w, i, row));
                list_widget_color_cell(w, i, element, row);
            } else {
                gui_element_set_flags_by_id(list_widget_text_id(w, i, element), 1, 0);
            }
        }
    }
}
/* localdecomp:end func_003BACD8 */

/* localdecomp:start func_003BAF50 */
extern s32 text_get(s32);
extern void gui_title_fit(s32, s32, s32);
/* Like `gui_title_fit`, with the title given as a text id. */
void title_fit_by_text_id(s32 text_id, s32 scale_out, s32 angle_out) {
    gui_title_fit(text_get(text_id), scale_out, angle_out);
}
/* localdecomp:end func_003BAF50 */
