#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_frame_is_type.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EEB80 */
extern s32 gui_outline_type_id;
extern s32 gui_element_is_kind_front(s32, s32);
/* Returns whether the element is a frame for type_id (`gui_outline_type_id`), falling back on the plain
   element's test. */
s32 frame_widget_is_a(s32 element, s32 type_id) {
    if (type_id != gui_outline_type_id) return gui_element_is_kind_front(element, type_id);
    return 1;
}
/* localdecomp:end func_003EEB80 */

/* localdecomp:start func_003EEBB0 */
extern s32 gui_outline_type_id;
/* Returns the frame element's type id. */
s32 frame_widget_get_type(void) { return gui_outline_type_id; }
/* localdecomp:end func_003EEBB0 */
