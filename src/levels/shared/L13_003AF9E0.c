#include "common.h"

/* localdecomp:start func_L13_003AF9E0 */
/* Clears the word at pvars +0x3D8. */
void func_L13_003AF9E0(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x3D8) = 0;
}
/* localdecomp:end func_L13_003AF9E0 */

/* localdecomp:start func_L13_003AF9F0 */
extern u16 *D_L13_0021C2A0[];
extern u8 *D_L13_001DF59C;
__asm__(".extern D_L13_001DF59C, 16");
extern s32 D_L13_001DF5D8;
extern void func_L01_00445BE0(s32 a, s32 b);

/* Alerts the moby's group: sets the alert word in the pvars of every member of its own class, of
   class 0x16BD and of class 0x1B39. */
void func_L13_003AF9F0(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) {
        return;
    }
    func_L01_00445BE0(moby[0x21], 0);
    member = D_L13_0021C2A0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L13_001DF5D8 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L13_0021C2A0[moby[0x21]])) {
        other = D_L13_001DF59C + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2F8) = 1;
        } else if (*(s16 *)(other + 0xAA) == 0x16BD) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2E8) = 1;
        } else if (*(s16 *)(other + 0xAA) == 0x1B39) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x3E4) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L13_003AF9F0 */
