#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00399D20 */
/* Returns whether the byte at +0x95 of the moby is 1. */
s32 vr_course_moby_is_ready(u8 *moby) {
    return moby[149] == 1;
}
/* localdecomp:end func_L03_00399D20 */
