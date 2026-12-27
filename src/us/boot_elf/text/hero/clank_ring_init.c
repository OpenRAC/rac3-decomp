#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"

/* NTSC-U version of `clank_ring_init`: (boot_elf): 25 -> 30. */
/* localdecomp:start func_U_00395240 */
extern s32 ring_slot_count_us[];
extern s32 ring_slot_tables_us[];
extern s32 clank_ring_slot_pages_us;
extern s32 quick_select_page_us;
/* Initializes Clank's ring widget: four slots, the first page, nothing selected (-2), and the
   same size and timer as the quick-select ring. */
void clank_ring_init_us(struct ClankRingWidget *p) {
    ring_slot_count_us[0] = 4;
    ring_slot_tables_us[0] = (s32)&clank_ring_slot_pages_us;
    p->unk_58 = 0xD2;
    p->unk_5C = 0xC8;
    p->unk_74 = -2;
    p->unk_48 = 0;
    p->unk_4A = 0;
    p->unk_78 = 0x1E;
    quick_select_page_us = 0;
}
/* localdecomp:end func_U_00395240 */
