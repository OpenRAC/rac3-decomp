#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00356B88 */
extern void tyhrranoid_two_eyed_release(void *p);
extern void tyhrranoid_two_eyed_release(void *);

extern void tyhrranoid_two_eyed_remove(void *, s32);

/* Removes a Two-Eyed Tyhrranoid with `tyhrranoid_two_eyed_remove`, without the second class 0x19E1
   interface call. */
void tyhrranoid_two_eyed_release(void *moby) {
    tyhrranoid_two_eyed_remove(moby, 0);
}
/* localdecomp:end func_L01_00356B88 */
