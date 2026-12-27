#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L41_0041CCF8 */
/* from rac4-decomp's func_L01_004E5DC0, renamed */
/*
 * Sets the moby's draw distance byte to 0xFF so it is always drawn.
 * @param moby the moby.
 */
void moby_set_fully_visible(struct Moby *moby) {
    moby->update_dist = 0xff;
}
/* localdecomp:end func_L41_0041CCF8 */
