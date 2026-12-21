#include "common.h"

/* localdecomp:start func_L40_005406C0 */
extern s32 func_L39_0061D7B0(void *);
extern s32 func_L40_005416F0(s32 *a);
extern s32 D_L40_002499F4 __attribute__((section(".sdata")));

/* guber_type7_owned_here: Tells whether this console owns a moby's guber: for a type-7 guber with the election flag (+0x2C) it compares the owner (+4) with D_L40_002499F4; otherwise it asks func_L40_005416F0.
 * @param a0 the moby.
 * @return 1 when owned here.
 */
long func_L40_005406C0(u8 *moby) {
    u8 *guber = func_L39_0061D7B0(moby);
    u8 *p;
    long t;
    s32 r;

    if (guber != 0 && (guber[3] & 0xF) == 7 && guber[0x2C] != 0) {
        return *(s32 *)(guber + 4) == D_L40_002499F4;
    }
    p = func_L39_0061D7B0(moby);
    t = 0;
    if (p != 0) {
        r = func_L40_005416F0((s32 *)p) != 0;
        t = r;
    }
    return t;
}
/* localdecomp:end func_L40_005406C0 */
