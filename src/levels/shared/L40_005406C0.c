#include "common.h"

/* localdecomp:start func_L40_005406C0 */
extern s32 func_L39_0061D7B0(void *);
extern s32 func_L40_005416F0(s32 *a);
extern s32 D_L40_002499F4 __attribute__((section(".sdata")));

/* guber_type7_owned_here: tells whether this console owns a moby's guber. A type-7 guber with
   the election flag (+0x2C) is owned when its owner word (+4) equals D_L40_002499F4; any other
   guber is asked through uid_matches_local_target. Returns 1 when owned here, 0 otherwise or
   when the moby has no guber. */
long func_L40_005406C0(u8 *moby) {
    u8 *guber = func_L39_0061D7B0(moby);
    u8 *other_guber;
    long result;
    s32 owned;

    if (guber != 0 && (guber[3] & 0xF) == 7 && guber[0x2C] != 0) {
        return *(s32 *)(guber + 4) == D_L40_002499F4;
    }
    other_guber = func_L39_0061D7B0(moby);
    result = 0;
    if (other_guber != 0) {
        owned = func_L40_005416F0((s32 *)other_guber) != 0;
        result = owned;
    }
    return result;
}
/* localdecomp:end func_L40_005406C0 */
