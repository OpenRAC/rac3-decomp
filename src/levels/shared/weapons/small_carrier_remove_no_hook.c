#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003BE190 */
/* Returns the constant 0.7. */
float small_carrier_class_value_get(void) {
    return 0.7f;
}
/* localdecomp:end func_L01_003BE190 */

/* localdecomp:start func_L01_003BE1A8 */
extern void small_carrier_remove_no_hook(void *p);
extern void small_carrier_remove_no_hook(void *);

extern void small_carrier_remove(void *, s32);

/* Calls `small_carrier_remove` on the moby with flag 0: it releases the moby together with the linked
   moby and group it holds, probably as on death, skipping the extra step that a non-zero flag
   adds. */
void small_carrier_remove_no_hook(void *moby) {
    small_carrier_remove(moby, 0);
}
/* localdecomp:end func_L01_003BE1A8 */
