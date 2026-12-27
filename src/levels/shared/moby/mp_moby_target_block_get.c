#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0055E770 */
/* Hands back the moby's 12-byte target block (pvars +0x200) and its size through the two out
   pointers, and returns 0. */
s32 mp_moby_target_block_get(struct Moby *moby, s32 *out_data, s32 *out_size) {
    s32 vars = (s32)moby->pvar;
    *out_size = 12;
    *out_data = vars + 512;
    return 0;
}
/* localdecomp:end func_L39_0055E770 */
