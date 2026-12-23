#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060F298 */
extern s32 gui_object_release();
extern s32 gui_page_index();
extern s32 gui_page_element_sweep(s32);
extern s32 gui_sweep_all();
/* Releases the object in root slot idx (0 to 34) of the GUI page, clears the slot and runs the
   page's element sweep 16 times. Returns 1, or 0 for a slot out of range. */
s32 gui_page_release_slot_mp(s32 *page, u32 slot) {
    s32 *entry;
    s32 i;
    if (slot < 0x23) {
        entry = (s32 *)((u8 *)(slot * 4) + *page);
        entry += 0x14;
        if (*entry) gui_object_release(*entry);
        *entry = 0;
        for (i = 15; i >= 0; i--) {
            gui_sweep_all(gui_page_element_sweep(gui_page_index(page)));
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0060F298 */
