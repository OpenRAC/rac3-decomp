#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E9138 */
extern void mp_memset(void *, s32, s32);
extern s32 gui_context_index(void);
extern s32 *list_widget_get(s32);
extern void *gui_text_table_cell(void *, s32, s32);
extern s32 font_string_width(u8 *, s32, f32);
extern f32 mp_text_screen_width;
__asm__(".extern D_L39_00245C38, 16");

typedef struct {
    /* 0x00 */ f32 widest;
    /* 0x04 */ f32 scale;
} ListRowFit;

/* Fits the list's text into total_width: finds for each row the scale at which its cells
   together fill the width, takes the smallest and returns it, adjusted. widths gets each row's
   widest cell, of which only the first column_count entries are cleared, summed and rescaled. The
   callers read them as one width for each column. */
void list_widget_fit_columns(s32 row_count, s32 column_count, f32 *scale_out, f32 *widths, f32 total_width) {
    ListRowFit row_fit[32];
    s32 context = 0;
    s32 i = 0;
    f32 sum, widest_cell, min_scale, cell_width;
    mp_memset(row_fit, 0, 0x100);
    min_scale = 1000.0f;
    switch (gui_context_index()) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    }
    /* BUG: widths has one entry for each column, but the loop over the cells fills one for each row. With more rows than
       columns it writes past the end of the caller's array. */
    for (i = 0; i < column_count; i++) widths[i] = 0;
    for (i = 0; i < row_count; i++) {
        s32 j;
        sum = widest_cell = cell_width = 0;
        for (j = 0; j < column_count; j++) {
            cell_width = (f32)font_string_width(gui_text_table_cell(list_widget_get(context), j, i), -1, 1.0f) / mp_text_screen_width;
            sum += cell_width;
            if (widest_cell < cell_width) widest_cell = cell_width;
        }
        {
            f32 r = total_width / sum;
            row_fit[i].scale = r;
            row_fit[i].widest = widest_cell * r;
        }
    }
    for (i = 0; i < row_count; i++) {
        if (row_fit[i].scale < min_scale) min_scale = row_fit[i].scale;
    }
    for (i = 0; i < row_count; i++) {
        row_fit[i].widest = row_fit[i].widest * (min_scale / row_fit[i].scale);
        row_fit[i].scale = min_scale;
    }
    for (i = 0; i < row_count; i++) {
        s32 j;
        for (j = 0; j < column_count; j++) {
            cell_width = (f32)font_string_width(gui_text_table_cell(list_widget_get(context), j, i), -1, row_fit[i].scale) / mp_text_screen_width;
            if (widths[i] < cell_width) widths[i] = cell_width;
        }
    }
    sum = 0;
    for (i = 0; i < column_count; i++) sum += widths[i];
    {
        f32 r = total_width / sum;
        min_scale = min_scale * r;
        for (i = 0; i < column_count; i++) widths[i] *= r;
    }
    *scale_out = min_scale;
}
/* localdecomp:end func_L39_005E9138 */
