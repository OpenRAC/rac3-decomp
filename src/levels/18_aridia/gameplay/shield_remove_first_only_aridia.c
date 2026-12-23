#include "common.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_003F6918 */
extern void shield_remove_first_only_aridia(void *p);
extern void shield_remove_first_only_aridia(void *);

extern void shield_l12_remove(void *, s32);

/* Removes the moby with `shield_l12_remove`, with its second step switched off. */
void shield_remove_first_only_aridia(void *moby) {
    shield_l12_remove(moby, 0);
}
/* localdecomp:end func_L18_003F6918 */
