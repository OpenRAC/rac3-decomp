#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_behavior_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AACC8 */
extern s32 operator_delete();
extern u8 gui_behavior_vtable[];
/* Base destructor of a GUI behavior: restores the base vtable and frees the object when bit 0 of
   `flags` is set. */
void gui_behavior_destroy(u8 *behavior, s32 flags) {
    *(void **)(behavior + 4) = gui_behavior_vtable;
    if (flags & 1) operator_delete(behavior);
}
/* localdecomp:end func_003AACC8 */
