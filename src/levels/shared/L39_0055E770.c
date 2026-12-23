#include "common.h"

/* localdecomp:start func_L39_0055E770 */
/* Hands back the moby's 12-byte target block (pvars +0x200) and its size through the two out
   pointers, and returns 0. */
s32 func_L39_0055E770(u8 *moby, s32 *out_data, s32 *out_size) {
    s32 vars = *(s32 *)(moby + 104);
    *out_size = 12;
    *out_data = vars + 512;
    return 0;
}
/* localdecomp:end func_L39_0055E770 */
