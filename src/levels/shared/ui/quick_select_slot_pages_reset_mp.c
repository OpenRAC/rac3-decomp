#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L39_0059C540);

/* localdecomp:start func_L39_0059C5C0 */
extern s32 quick_select_slot_count_mp[];
extern void *mp_quick_select_slot_pages[];
extern s32 quick_select_first_slot_page_mp;
extern s32 D_L39_00242AD8;
/* Sets the first word of `quick_select_slot_count_mp` to 8, points the first entry of `mp_quick_select_slot_pages` at
   `quick_select_first_slot_page_mp` and clears D_L39_00242AD8. */
void quick_select_slot_pages_reset_mp(void) {
    quick_select_slot_count_mp[0] = 8;
    mp_quick_select_slot_pages[0] = &quick_select_first_slot_page_mp;
    D_L39_00242AD8 = 0;
}
/* localdecomp:end func_L39_0059C5C0 */
