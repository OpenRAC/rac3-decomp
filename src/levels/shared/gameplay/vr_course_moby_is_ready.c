#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_00399D20 */
/* Returns whether the byte of the moby is 1. */
s32 vr_course_moby_is_ready(struct Moby *moby) {
    return moby->behavior == 1;
}
/* localdecomp:end func_L03_00399D20 */
