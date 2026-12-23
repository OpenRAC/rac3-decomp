#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00499760 */
/* Stores a list widget's highlight layout like list_widget_set_highlight, and also sets its
   vertical offset. */
void list_widget_set_highlight_with_offset(u8 *list, f32 x, f32 width, f32 height, f32 y_offset, f32 end_offset, f32 end_angle) {
    *(f32 *)(list + 96) = width;
    *(f32 *)(list + 100) = height;
    *(f32 *)(list + 104) = end_offset;
    *(f32 *)(list + 108) = end_angle;
    *(f32 *)(list + 92) = x;
    *(f32 *)(list + 120) = y_offset;
}
/* localdecomp:end func_L01_00499760 */
