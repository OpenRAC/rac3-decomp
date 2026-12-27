#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00611628 */
extern s32 gui_l01_element_get_bounds(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);

/* from rac4-decomp's func_L00_0069D2F0, renamed */
void gui_element_get_rect_mp(s32 label_id, s32 *rect) {
    gui_l01_element_get_bounds(label_id, rect, rect + 1, rect + 2, rect + 3);
}
/* localdecomp:end func_L39_00611628 */
