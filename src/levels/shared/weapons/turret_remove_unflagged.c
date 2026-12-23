#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_remove_unflagged.h"

/* localdecomp:start func_L18_003E9DC8 */
extern void turret_remove_unflagged(void *p);
extern void turret_remove_unflagged(void *);

extern void turret_remove(void *, s32);

/* Runs the shared moby teardown `turret_remove` with its flag clear: it removes the moby's
   attached mobys, then hands the moby to its handler or removes it. */
void turret_remove_unflagged(void *moby) {
    turret_remove(moby, 0);
}
/* localdecomp:end func_L18_003E9DC8 */
