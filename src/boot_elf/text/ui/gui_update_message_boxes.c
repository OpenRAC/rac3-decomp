#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_update_message_boxes.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 hud_gui;
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */
extern u8 gui_math_util_source_path[];
extern u8 gui_hermite_range_assert_text[];
extern void assert_fail(void *, s32, void *);

/* localdecomp:start func_003AF760 */
extern void hud_gui_update_message_box(void *, s32);
/* Updates the one element of the array at +0x1FCA8 in the object at `hud_gui` (probably the HUD
   manager), if that object exists. */
void gui_update_message_boxes(void) {
    s32 i;
    if (hud_gui != 0) {
        for (i = 0; i < 1; i++) {
            hud_gui_update_message_box((void *)(hud_gui + 0x1FCA8), i);
        }
    }
}
/* localdecomp:end func_003AF760 */
