#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/list_widget_finish_scroll.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void title_fit_by_text_id();
/* --- end of declarations from other files --- */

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
  offset = *((f32 *) (((u8 *) list) + 0x58));
  row_height = *((f32 *) (((u8 *) list) + 0x54));
  if ((row_height < offset) || (offset < (-row_height)))
  {
    scroll_state = *((s32 *) (((u8 *) list) + 0x1C));
    switch (scroll_state)
    {
      case 3:

      case 1:
        temp_2 = (*((s32 *) (((u8 *) list) + 4))) + 1;
        *((s32 *) (((u8 *) list) + 4)) = temp_2;
        top = temp_2;
        break;

      default:
        temp_2_2 = (*((s32 *) (((u8 *) list) + 4))) - 1;
        *((s32 *) (((u8 *) list) + 4)) = temp_2_2;
        top = temp_2_2;
        break;

    }

    row_count = *((s32 *) (((u8 *) list) + 0xC));
    clamped_top = (top > (-1)) ? (top) : (0);
    *((f32 *) (((u8 *) list) + 0x58)) = 0.0f;
    *((s32 *) (((u8 *) list) + 0x1C)) = 0;
    *((s32 *) (((u8 *) list) + 4)) = (s32) ((clamped_top < row_count) ? (clamped_top) : (row_count - 1));
  }
}
/* localdecomp:end func_003BA6D0 */

/* localdecomp:start func_003BA770 */
/* Keeps the first visible row (+4) below the row count (+0xC). */
void list_widget_clamp_top_row(s32 *list) {
    s32 row_count = list[3];
    if (list[1] >= row_count) {
        list[1] = row_count - 1;
    }
}
/* localdecomp:end func_003BA770 */

/* localdecomp:start func_003BA790 */
typedef struct {
    u8 p0[0x10]; s32 f10; s32 f14; u8 p18[8]; f32 f20[12];
    f32 f50; f32 f54; f32 f58; f32 f5C; u8 p60[0x10]; f32 f70; u8 p74[4]; f32 f78; u8 p7C[0x20]; u32 f9C;
} ListWidgetTextLayout;
/* Positions every text element from the column positions, top, row height and scroll offset, and
   the row panels along with the first column. */
void list_widget_position_rows(void *list) {
    ListWidgetTextLayout *o = list;
    s32 column;
    s32 row;
    u32 k;
    f32 y;
    for (column = 0; column < o->f14; column++) {
        y = o->f50 + o->f58 - o->f54;
        for (row = 0; row < o->f10 + 2; row++) {
            gui_element_set_position_by_id(list_widget_text_id(o, column, row), o->f20[column], y + o->f54 * row - o->f78);
        }
        if (column == 0) {
            for (k = 0; k < o->f9C; k++) {
                gui_element_set_position_by_id(list_widget_row_panel_id((s32)o, k), o->f5C, y + (f32)(k - 1) * o->f54 + o->f70);
            }
        }
    }
}
/* localdecomp:end func_003BA790 */

/* localdecomp:start func_003BA920 */
extern void level_sound_play(s32, s32, s32);
extern void gui_highlight_apply_pulse(s32);
typedef struct {
    u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[8]; s32 f1C; u8 p20[0x30];
    f32 f50; f32 f54; u8 p58[4]; f32 f5C; u8 p60[8]; f32 f68; u8 p6C[0xC]; f32 f78;
} ListWidgetCursorView;
typedef struct { u8 p[0x40]; s32 f40; } ListCellStateView;
/* Moves the list cursor on up (0x1000) or down (0x4000), skipping rows whose cell state is 4 and
   scrolling when the cursor leaves the visible rows, then places the highlight on the cursor. */
void list_widget_handle_input(void *list, s32 pressed) {
    ListWidgetCursorView *o = list;
    f32 top_y = o->f50;
    f32 row_height = o->f54;
    f32 y;
    if (pressed & 0x1000) {
        s32 n, j, d;
        n = o->f4 + o->f8;
        j = n - 1;
        if (n > 0) {
            while (j > 0 && ((ListCellStateView *)list_widget_cell(o, 0, j))->f40 == 4) j--;
            if (((ListCellStateView *)list_widget_cell(o, 0, j))->f40 != 4) {
                d = n - j;
                if (d <= o->f8 + 1) {
                    o->f8 = j - o->f4;
                } else {
                    s32 t;
                    t = o->f4 + 1;
                    o->f4 = t - (d - o->f8);
                    o->f8 = -1;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
        if (o->f8 < 0) {
            o->f8 = 0;
            if (o->f4 - 1 >= 0) o->f1C = 2;
        }
    } else if (pressed & 0x4000) {
        s32 n, j, d;
        n = o->f4 + o->f8;
        j = n + 1;
        if (n < o->fC - 1) {
            while (j < o->fC - 1 && ((ListCellStateView *)list_widget_cell(o, 0, j))->f40 == 4) j++;
            if (((ListCellStateView *)list_widget_cell(o, 0, j))->f40 != 4) {
                d = j - n;
                if (d <= o->f10 - o->f8) {
                    o->f8 = j - o->f4;
                } else {
                    o->f8 = o->f10;
                    o->f4 = j - o->f10;
                }
            }
        }
        ((s32 (*)(s32, s32, s32))level_sound_play)(3, 0, 0);
        if (o->f10 - 1 < o->f8) {
            o->f8 = o->f10 - 1;
            {
                s32 t = o->f4 + 1;
                if (!(o->fC - o->f10 < t)) o->f1C = 1;
            }
        }
    }
    y = top_y + (f32)o->f8 * row_height;
    gui_element_set_position_by_id(0x4F00B0, o->f5C, y - o->f68);
    gui_element_set_position_by_id(0x4F00AF, o->f5C, y - o->f78);
    gui_element_set_position_by_id(0x4F00B1, o->f5C, y + o->f68);
    gui_highlight_apply_pulse(0x4F00AF);
}
/* localdecomp:end func_003BA920 */

LINKER_REMNANT("asm/remnants", func_003BABA8);

/* localdecomp:start func_003BABB0 */
/* Stores the highlight's layout: center x, width, height, end image offset and end image angle,
   and resets its vertical offset to 0. */
void list_widget_set_highlight(s32 *list, float x, float width, float height, float end_offset, float end_angle) {
    float *values = (float *)list;
    
    values[24] = width; // $f13 -> 0x60
    values[25] = height; // $f14 -> 0x64
    values[26] = end_offset; // $f15 -> 0x68
    values[27] = end_angle; // $f16 -> 0x6c
    values[23] = x; // $f12 -> 0x5c
    
    list[30] = 0;          // $zero -> 0x78
}
/* localdecomp:end func_003BABB0 */

/* localdecomp:start func_003BABD0 */
/* Stores the list rectangle: position (+0x7C, +0x80) and size (+0x84, +0x88). */
void list_widget_set_rect(void *list, f32 x, f32 y, f32 width, f32 height) {
    __asm__ volatile (
        "swc1 $15, 0x88($4)\n"
        "swc1 $12, 0x7c($4)\n"
        "swc1 $13, 0x80($4)\n"
        :: "r"(list)
    );
    *(f32 *)((u8 *)list + 0x84) = width;
}
/* localdecomp:end func_003BABD0 */

typedef struct { u8 p0[0x40]; s32 f40; } ListCellColorState;
typedef struct { u8 p0[0x8C]; s32 f8C; s32 f90; s32 f94; s32 f98; } ListWidgetColors;
extern s32 gui_element_set_colour_by_id();
/* localdecomp:start func_003BABE8 */
extern s32 list_widget_text_id();
/* Colors a text element according to its cell's state: 0 to 3 pick the matching list color, 4
   uses color 1. */
void list_widget_color_cell(ListWidgetColors *list, s32 column, s32 visible_row, s32 row) {
    s32 element;
    switch (((ListCellColorState *)list_widget_cell(list, column, row))->f40) {
    case 0:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->f8C);
        break;
    case 1:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->f90);
        break;
    case 2:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->f94);
        break;
    case 3:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->f98);
        break;
    case 4:
        element = list_widget_text_id(list, column, visible_row);
        gui_element_set_colour_by_id(element, list->f90);
        break;
    }
}
/* localdecomp:end func_003BABE8 */

/* localdecomp:start func_003BACD8 */
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; s32 f10; s32 f14; } ListWidgetRefreshView;
extern s32 gui_element_set_flags_by_id();
extern s32 gui_element_set_text_by_id();
extern void list_widget_clamp_top_row(s32 *);
/* Refreshes the text and color of each column's elements from the cells, starting one row above
   the first visible row so scrolling has something to show. Elements with no row are hidden. */
void list_widget_refresh_cells(void *list) {
    ListWidgetRefreshView *w = (ListWidgetRefreshView *)list;
    s32 i;
    s32 row;
    s32 rows_left;
    s32 element;
    s32 value;
    list_widget_clamp_top_row((s32 *)w);
    for (i = 0; i < w->f14; i++) {
        {
            row = w->f4;
            value = row - 1;
            rows_left = w->f10;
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
                    if (row >= 0 && row < w->fC) {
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
            if (row != w->fC) {
                gui_element_set_flags_by_id(list_widget_text_id(w, i, element), 1, 1);
                if (row >= w->fC) row--;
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
