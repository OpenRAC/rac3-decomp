#include "common.h"

/* localdecomp:start func_L14_003CF8A0 */
extern s32 D_L14_001D6694;
extern void func_L01_004AA7E8(u8 *a0, s32 a1);

/* Hides the moby and turns its collision off while the word at D_L14_001D6694 is 2, and restores
   both from its class otherwise. */
void func_L14_003CF8A0(u8 *moby) {
    if (D_L14_001D6694 == 2) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & ~0x1000;
        func_L01_004AA7E8(moby, 1);
    } else {
        u8 *moby_class = *(u8 **)(moby + 36);
        *(u16 *)(moby + 52) &= ~0x41;
        *(u16 *)(moby + 52) |= *(u16 *)(moby_class + 68) & 0x1000;
        *(s32 *)(moby + 152) = *(s32 *)(moby_class + 16);
    }
}
/* localdecomp:end func_L14_003CF8A0 */
