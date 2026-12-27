#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */


/* localdecomp:start func_00393BE8 */
extern void quick_select_fill_slots(s32);
/* Initializes the quick-select ring widget: loads the first ring, sets its size, clears its
   opening state, marks nothing selected (-2) and sets its timer to 25. */
void quick_select_ring_init(QuickSelectRingSetup *widget) {
    quick_select_fill_slots(0);
    widget->unk_58 = 0xD2; widget->unk_5C = 0xC8; widget->unk_74 = -2; widget->unk_78 = 25; widget->unk_48 = 0; widget->unk_4A = 0; widget->unk_70 = 0;
}
/* localdecomp:end func_00393BE8 */
