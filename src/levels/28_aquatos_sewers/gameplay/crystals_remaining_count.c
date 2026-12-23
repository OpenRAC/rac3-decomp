#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L28_003420C0 */
__asm__(".extern D_L28_001DECA0, 16");
__asm__(".extern D_L28_001DEC9C, 16");
__asm__(".extern D_001D545C, 16");
extern u8 *moby_table_end_aquatos_sewers;
extern u8 *moby_table_base_aquatos_sewers;
__asm__(".extern D_L28_001DCF18, 4");
extern s32 sewer_crystals_remaining;
extern s32 level_current;
extern u8 moby_uid_killed_flags_aquatos_sewers[];
extern u8 moby_kill_counts[];
extern s32 func_L28_004104C0(s32);
/* Counts the crystals still to be had in the level (live mobys of classes 0x1A9E and 0x8C4, plus
   enemies of classes 0x199F and 0x19C2 that have never been killed), stores it in `sewer_crystals_remaining`
   and returns it. */
s32 crystals_remaining_count(void) {
    u8 *moby;
    s32 pending_drops;
    s32 kill_counts;
    u16 uid;
    sewer_crystals_remaining = func_L28_004104C0(0x1A9E) + func_L28_004104C0(0x8C4);
    pending_drops = 0;
    for (moby = moby_table_base_aquatos_sewers; moby < moby_table_end_aquatos_sewers; moby += 0x100) {
        if (moby != 0 && (*(s16 *)(moby + 0xAA) == 0x199F || *(s16 *)(moby + 0xAA) == 0x19C2) && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
            uid = *(u16 *)(moby + 0xB2);
            if (moby_uid_killed_flags_aquatos_sewers[(s16)uid] == 0) {
                kill_counts = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)]; if ((((uid & 1) ? kill_counts >> 4 : kill_counts) & 7) == 0) pending_drops++;
            }
        }
    }
    sewer_crystals_remaining += pending_drops;
    return sewer_crystals_remaining;
}
/* localdecomp:end func_L28_003420C0 */
