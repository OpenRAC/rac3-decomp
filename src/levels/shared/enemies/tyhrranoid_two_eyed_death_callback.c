#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_two_eyed_death_callback.h"

/* localdecomp:start func_L01_00356568 */
extern void tyhrranoid_two_eyed_remove(void *, s32);

/* Death-list callback of the Two-Eyed Tyhrranoid: removes it with `tyhrranoid_two_eyed_remove`, including
   the second class 0x19E1 interface call. */
void tyhrranoid_two_eyed_death_callback(void *moby) {
    tyhrranoid_two_eyed_remove(moby, 1);
}
/* localdecomp:end func_L01_00356568 */
