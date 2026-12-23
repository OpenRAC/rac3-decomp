#include "common.h"

/* localdecomp:start func_L39_005E9138 */
extern void func_0011D534(void *, s32, s32);
extern s32 func_L01_00517688(void);
extern s32 *func_003B9BD0(s32);
extern void *func_L39_005E7FF8(void *, s32, s32);
extern s32 func_0038E548(u8 *, s32, f32);
extern f32 D_L39_00245C38;
__asm__(".extern D_L39_00245C38, 16");

typedef struct { f32 widest; f32 scale; } P_005E9138;

/* Fits the list's text into total_width: finds for each row the scale at which its cells
   together fill the width, takes the smallest and returns it, adjusted. widths gets each row's
   widest cell, of which only the first column_count entries are cleared, summed and rescaled
   (probably meant to be one per column). */
void func_L39_005E9138(s32 row_count, s32 column_count, f32 *scale_out, f32 *widths, f32 total_width) {
    P_005E9138 row_fit[32];
    s32 context = 0;
    s32 i = 0;
    f32 sum, widest_cell, min_scale, cell_width;
    func_0011D534(row_fit, 0, 0x100);
    min_scale = 1000.0f;
    switch (func_L01_00517688()) {
    case 0: context = 0; break;
    case 1: context = 1; break;
    case 2: context = 2; break;
    case 3: context = 3; break;
    }
    for (i = 0; i < column_count; i++) widths[i] = 0;
    for (i = 0; i < row_count; i++) {
        s32 j;
        sum = widest_cell = cell_width = 0;
        for (j = 0; j < column_count; j++) {
            cell_width = (f32)func_0038E548(func_L39_005E7FF8(func_003B9BD0(context), j, i), -1, 1.0f) / D_L39_00245C38;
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
            cell_width = (f32)func_0038E548(func_L39_005E7FF8(func_003B9BD0(context), j, i), -1, row_fit[i].scale) / D_L39_00245C38;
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
