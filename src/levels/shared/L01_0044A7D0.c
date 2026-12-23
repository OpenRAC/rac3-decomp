#include "common.h"

/* localdecomp:start func_L01_0044A7D0 */
extern u8 *D_001A71A0[];
/* Copies the eight bytes of lighting at +0x38 from the hero's body moby to this moby. */
void func_L01_0044A7D0(u8 *moby) {
    *(unsigned long *)(moby + 56) = *(unsigned long *)(D_001A71A0[0] + 56);
}
/* localdecomp:end func_L01_0044A7D0 */
