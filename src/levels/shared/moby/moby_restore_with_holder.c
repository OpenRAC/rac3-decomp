#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_00335DB0 */
extern u8 *func_L01_00301798(u8 *, s32, s32, s32, s32);

/* Brings a moby back into play: clears mode flags 0x41, restores two values from its class, sets
   state 1 and, for classes 501 and 512, creates the holder that goes with it (probably a
   nanotech holder). */
void moby_restore_with_holder(u8 *moby) {
    u8 *cls;
    u8 *pvars;

    cls = *(u8 **)(moby + 36);
    pvars = *(u8 **)(moby + 104);
    *(u16 *)(moby + 52) &= ~0x41;
    *(u16 *)(moby + 52) |= *(u16 *)(cls + 68) & 0x1000;
    *(s32 *)(moby + 152) = *(s32 *)(cls + 16);
    moby[32] = 1;
    *(s32 *)(pvars + 304) = 0;
    if (*(s16 *)(moby + 170) == 501) {
        *(s32 *)(pvars + 300) = func_L01_00301798(moby, 0, *(s32 *)(pvars + 308), *(s32 *)(pvars + 312), *(s32 *)(pvars + 316));
    } else if (*(s16 *)(moby + 170) == 512) {
        *(s32 *)(pvars + 300) = func_L01_00301798(moby, 1, *(s32 *)(pvars + 308), *(s32 *)(pvars + 312), *(s32 *)(pvars + 316));
    }
    moby[127] = 0;
}
/* localdecomp:end func_L02_00335DB0 */
