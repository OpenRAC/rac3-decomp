#include "common.h"

/* localdecomp:start func_L02_003A5138 */
extern u16 *D_L02_0021B460[];
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 D_001DE9D8_sda;

/* Walks the moby's group (byte +0x21, 0xFF for none) and, for each member of the same class,
   sets the word at pvars +0x2D8 to 1. */
void func_L02_003A5138(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) {
        return;
    }
    member = D_L02_0021B460[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_001DE9D8_sda && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L02_0021B460[moby[0x21]])) {
        other = D_L02_001DE99C + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2D8) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L02_003A5138 */
