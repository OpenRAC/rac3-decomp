#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_behavior_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA910 */
extern s32 operator_delete();
extern u8 gui_behavior_vtable[];
/* Base destructor of a GUI behavior: restores the base vtable and frees the object when bit 0 of
   `flags` is set. */
void gui_behavior_destroy(u8 *behavior, s32 flags) {
    *(void **)(behavior + 4) = gui_behavior_vtable;
    if (flags & 1) operator_delete(behavior);
}
/* localdecomp:end func_003AA910 */
