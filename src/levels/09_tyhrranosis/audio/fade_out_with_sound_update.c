#include "common.h"

/* localdecomp:start func_L09_003BFFC0 */
extern s32 func_0038CB00(u8 *);
extern s32 func_003A52A0(s32, s32, u8 *);

/* Plays sound 9 every 5000 ticks and, once a second timer has expired, fades the moby out by
   lowering its opacity, then hides it. */
void func_L09_003BFFC0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (func_0038CB00(pvars + 0xD30)) {
        func_003A52A0(9, 0, moby);
        *(s16 *)(pvars + 0xD30) = 0x1388;
    }
    if (func_0038CB00(pvars + 0xD34)) {
        moby[0x23] -= 2;
        if ((u8)(moby[0x23] - 1) >= 0x7F) {
            *(u16 *)(moby + 0x34) |= 0x41;
        }
    }

}
/* localdecomp:end func_L09_003BFFC0 */
