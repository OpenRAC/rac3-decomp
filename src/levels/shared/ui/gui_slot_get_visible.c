#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00514D78 */
extern s32 gui_element_test_flags(void *p, s32 mask);

/* Writes to visible_out whether the element in a GUI page slot (below 35) is visible. Returns 0
   if the slot is empty or out of range. */
s32 gui_slot_get_visible(void *page, s32 slot, u8 *visible_out) {
    if ((u32)slot < 0x23) {
        if (*(s32 *)(slot * 4 + *(s32 *)page + 0x50) != 0) {
            s32 slot_offset = slot * 4 + 0x50;
            *visible_out = gui_element_test_flags(*(void **)(slot_offset + *(s32 *)page), 1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00514D78 */

/* localdecomp:start func_L01_00514DD0 */
extern void gui_element_set_flags_front(void *p, s32 mask, s32 set);

/* Shows or hides the element in a GUI page slot (below 35). Returns 0 if the slot is empty or
   out of range. */
s32 gui_slot_set_visible(void *page, s32 slot, s32 visible) {
    if ((u32)slot < 0x23) {
        if (*(s32 *)(slot * 4 + *(s32 *)page + 0x50) != 0) {
            s32 slot_offset = slot * 4 + 0x50;
            gui_element_set_flags_front(*(void **)(slot_offset + *(s32 *)page), 1, visible);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00514DD0 */

LINKER_REMNANT("asm/levels", func_L01_00515308);
