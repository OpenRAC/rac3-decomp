#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern s32 quick_select_page;


/* localdecomp:start func_00394F48 */
extern s32 front_ring_slot_count[];
extern s32 ring_slot_tables[];
extern s32 front_clank_ring_slot_pages;
/* Initializes Clank's ring widget: four slots, the first page, nothing selected (-2), and the
   same size and timer as the quick-select ring. */
void clank_ring_init(struct ClankRingWidget2 *widget) {
    front_ring_slot_count[0] = 4;
    ring_slot_tables[0] = (s32)&front_clank_ring_slot_pages;
    widget->unk_58 = 0xD2;
    widget->unk_5C = 0xC8;
    widget->unk_74 = -2;
    widget->unk_48 = 0;
    widget->unk_4A = 0;
    widget->unk_78 = 0x19;
    quick_select_page = 0;
}
/* localdecomp:end func_00394F48 */
