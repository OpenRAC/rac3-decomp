#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_00395328 (boot_elf): 25 -> 30 */
/* localdecomp:start func_U_00395240 */
extern s32 ring_slot_count_us[];
extern s32 ring_slot_tables_us[];
extern s32 clank_ring_slot_pages_us;
extern s32 quick_select_page_us;
void clank_ring_init_us(u8 *p) {
    ring_slot_count_us[0] = 4;
    ring_slot_tables_us[0] = (s32)&clank_ring_slot_pages_us;
    *(s32 *)(p + 0x58) = 0xD2;
    *(s32 *)(p + 0x5C) = 0xC8;
    *(s32 *)(p + 0x74) = -2;
    *(s16 *)(p + 0x48) = 0;
    *(s16 *)(p + 0x4A) = 0;
    *(s32 *)(p + 0x78) = 0x1E;
    quick_select_page_us = 0;
}
/* localdecomp:end func_U_00395240 */
