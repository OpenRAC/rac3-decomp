#include "common.h"

/* localdecomp:start func_L28_003420C0 */
__asm__(".extern D_L28_001DECA0, 16");
__asm__(".extern D_L28_001DEC9C, 16");
__asm__(".extern D_001D545C, 16");
extern u8 *D_L28_001DECA0;
extern u8 *D_L28_001DEC9C;
__asm__(".extern D_L28_001DCF18, 4");
extern s32 D_L28_001DCF18;
extern s32 D_001D545C;
extern u8 D_L28_00234EE4[];
extern u8 D_001BBE90[];
extern s32 func_L28_004104C0(s32);
/* Counts the crystals still to be had in the level (live mobys of classes 0x1A9E and 0x8C4, plus
   enemies of classes 0x199F and 0x19C2 that have never been killed), stores it in D_L28_001DCF18
   and returns it. */
s32 func_L28_003420C0(void) {
    u8 *moby;
    s32 pending_drops;
    s32 kill_counts;
    u16 uid;
    D_L28_001DCF18 = func_L28_004104C0(0x1A9E) + func_L28_004104C0(0x8C4);
    pending_drops = 0;
    for (moby = D_L28_001DEC9C; moby < D_L28_001DECA0; moby += 0x100) {
        if (moby != 0 && (*(s16 *)(moby + 0xAA) == 0x199F || *(s16 *)(moby + 0xAA) == 0x19C2) && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
            uid = *(u16 *)(moby + 0xB2);
            if (D_L28_00234EE4[(s16)uid] == 0) {
                kill_counts = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)]; if ((((uid & 1) ? kill_counts >> 4 : kill_counts) & 7) == 0) pending_drops++;
            }
        }
    }
    D_L28_001DCF18 += pending_drops;
    return D_L28_001DCF18;
}
/* localdecomp:end func_L28_003420C0 */
