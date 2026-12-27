#include "common.h"
#include "structs/moby.h"

/* localdecomp:start func_L10_0042A4D0 */

/* Clears the word of the moby and sets the float to 0.2. */
void func_L10_0042A4D0(struct Moby *moby) {
    *(s32 *)&moby->ground_offset = 0;
    moby->shadow_depth = 0.2f;
}
/* localdecomp:end func_L10_0042A4D0 */
