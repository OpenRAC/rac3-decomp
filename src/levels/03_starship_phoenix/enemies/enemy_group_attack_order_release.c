#include "common.h"

/* localdecomp:start func_L03_0032DA08 */
extern u8 *func_L03_0032F6A8(u8 *a0);
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;

/* Removes an enemy from the attack order, moving every later token holder of its class and group
   up one place. */
void func_L03_0032DA08(u8 *moby) {
    u8 *block;
    u8 *other;
    u16 *member;
    s32 order;

    block = func_L03_0032F6A8(moby);
    order = *(s16 *)(block + 0x1A);
    if (order == -1) return;
    member = D_L03_0021C620[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L03_001DF9D8 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L03_0021C620[moby[0x21]])) {
        other = D_L03_001DF99C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            u8 *other_block = func_L03_0032F6A8(other);
            if (other_block[0x1C] == 1) {
                s16 other_order = *(s16 *)(other_block + 0x1A);
                if (other_order != -1 && other_order >= order) *(s16 *)(other_block + 0x1A) = *(u16 *)(other_block + 0x1A) - 1;
            }
        }
        member++;
    }
    *(s16 *)(block + 0x1A) = -1;
}
/* localdecomp:end func_L03_0032DA08 */
