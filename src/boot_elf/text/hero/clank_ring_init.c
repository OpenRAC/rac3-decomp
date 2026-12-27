#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00395328 */

/* Not carried: differs: did not build, or built to other bytes, in PAL. */
extern s32 ring_slot_count[];
extern s32 ring_slot_tables[];
extern s32 clank_ring_slot_pages;
extern s32 quick_select_page;
/* Initializes Clank's four-slot ring widget: four slots, the first page, and the same size and
   fade state as the quick-select ring. */
void clank_ring_init(struct ClankRingWidget *widget) {
    ring_slot_count[0] = 4;
    ring_slot_tables[0] = (s32)&clank_ring_slot_pages;
    widget->unk_58 = 0xD2;
    widget->unk_5C = 0xC8;
    widget->unk_74 = -2;
    widget->unk_48 = 0;
    widget->unk_4A = 0;
    widget->unk_78 = 0x19;
    quick_select_page = 0;
}
/* localdecomp:end func_00395328 */
