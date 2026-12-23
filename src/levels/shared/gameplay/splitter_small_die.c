#include "common.h"

/* localdecomp:start func_L08_003A0D40 */
extern void func_003A52A0(s32 a0, s32 a1, u8 *a2);
extern void func_L01_004443E8(u8 *a0, s32 a1, s32 a2);
/* Death handling: plays the moby's sound 0, clears the word at +0xB8, records the kill and
   clears flag 0x20. */
void func_L08_003A0D40(u8 *moby) {
    func_003A52A0(0, 0, moby);
    *(s32 *)(moby + 184) = 0;
    func_L01_004443E8(moby, 0, 3);
    *(u16 *)(moby + 52) &= ~0x20;
}
/* localdecomp:end func_L08_003A0D40 */
