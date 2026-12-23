#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_0041CCF8 */
/* from rac4-decomp's func_L01_004E5DC0, renamed */
/* moby_set_fully_visible: sets the moby's draw distance byte (+0x30) to 0xFF so it is always drawn.
 * @param moby the moby */
void moby_set_fully_visible(void *moby) {
    *(u8*)((u8*)moby + 0x30) = 0xff;
}
/* localdecomp:end func_L41_0041CCF8 */
