#include "common.h"
#include "names/boot_elf.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393FC8 */
extern void quick_select_fill_slots(s32);
/*
 * Initializes the quick-select ring widget: loads the first ring and sets its size, position flags
 * and fade state. The only PAL change is the last constant: w78 = 25 (0x19) instead of the US 30
 * (0x1e).
 */
void quick_select_ring_init(QuickSelectRingSetup *widget) {
    quick_select_fill_slots(0);
    widget->unk_58 = 0xD2; widget->unk_5C = 0xC8; widget->unk_74 = -2; widget->unk_78 = 25; widget->unk_48 = 0; widget->unk_4A = 0; widget->unk_70 = 0;
}
/* localdecomp:end func_00393FC8 */
