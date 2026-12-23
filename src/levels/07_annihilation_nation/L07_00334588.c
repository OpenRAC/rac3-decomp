#include "common.h"

/* localdecomp:start func_L07_00334588 */
extern u16 *D_L07_0021C020[];
extern u8 *D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 D_001DF458_sda;
__asm__(".extern D_001DF458_sda, 4");

extern u8 *func_L07_00333918(u8 *);

/* Removes an enemy from the attack order, moving every later token holder of its class and group
   up one place. */
void func_L07_00334588(u8 *moby) {
    u8 *block = func_L07_00333918(moby);
    s16 order = *(s16 *)(block + 0xC);
    u16 *member;
    u8 *other;
    u8 *other_block;
    s16 other_order;

    if (order == -1) return;
    member = D_L07_0021C020[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_001DF458_sda && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L07_0021C020[moby[0x21]])) {
        other = D_L07_001DF41C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            other_block = func_L07_00333918(other);
            if (other_block[0x1C] == 1) {
                other_order = *(s16 *)(other_block + 0xC);
                if (other_order != -1 && other_order >= order) {
                    *(u16 *)(other_block + 0xC) = *(u16 *)(other_block + 0xC) - 1;
                }
            }
        }
        member++;
    }
    *(s16 *)(block + 0xC) = -1;
}
/* localdecomp:end func_L07_00334588 */
