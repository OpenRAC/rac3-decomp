#include "common.h"
#include "names/levels/frontbin.h"

/* localdecomp:start func_L21_003BE250 */
extern void moby_remove(void *);

/* Removes the moby if it has no pvars; on its first frame sets bit 0 of the flags at pvars
   +0x6C. */
void func_L21_003BE250(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (pvars == 0) {
        moby_remove(moby);
        return;
    }
    if (moby[0x20] == 0) {
        *(u32 *)(pvars + 0x6C) |= 1;
        moby[0x20] = 1;
    }
}
/* localdecomp:end func_L21_003BE250 */
