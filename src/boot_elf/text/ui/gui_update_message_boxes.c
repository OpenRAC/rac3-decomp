#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 hud_gui;
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003AF760 */
extern void hud_gui_update_message_box(void *, s32);
/*
 * Updates the one element of the array in the object at `hud_gui` (probably the HUD manager), if
 * that object exists.
 */
void gui_update_message_boxes(void) {
    s32 i;
    if (hud_gui != 0) {
        for (i = 0; i < 1; i++) {
            hud_gui_update_message_box((void *)(hud_gui + 0x1FCA8), i);
        }
    }
}
/* localdecomp:end func_003AF760 */
