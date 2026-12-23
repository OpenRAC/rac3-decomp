#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0044AF68 */
/* Returns whether the moby's class is 0xCDB. */
s32 func_L01_0044AF68(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0xcdb;
}
/* localdecomp:end func_L01_0044AF68 */
