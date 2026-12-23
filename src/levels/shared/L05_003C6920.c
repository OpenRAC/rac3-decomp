#include "common.h"

/* localdecomp:start func_L05_003C6920 */
extern u16 *D_L05_0021DAE0[];
extern u8 *D_L05_001DFB9C;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 D_L05_001DFBD8;

/* Alerts every moby of the same class in this moby's group by setting the word at pvars +0x2F8. */
void func_L05_003C6920(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    member = D_L05_0021DAE0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L05_001DFBD8 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L05_0021DAE0[moby[0x21]])) {
        other = D_L05_001DFB9C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2F8) = 1;
        }
    }
}
/* localdecomp:end func_L05_003C6920 */
