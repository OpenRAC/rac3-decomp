#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L01_00499760 */
/* Stores a list widget's highlight layout like list_widget_set_highlight, and also sets its
   vertical offset. */
void list_widget_set_highlight_with_offset(struct ListWidgetSetRecord *list, f32 x, f32 width, f32 height, f32 y_offset, f32 end_offset, f32 end_angle) {
    list->width = width;
    list->height = height;
    list->end_offset = end_offset;
    list->end_angle = end_angle;
    list->unk_5C = x;
    list->y_offset = y_offset;
}
/* localdecomp:end func_L01_00499760 */
