#include "common.h"

/* localdecomp:start func_L01_003BE190 */
/* Returns the constant 0.7. */
float func_L01_003BE190(void) {
    return 0.7f;
}
/* localdecomp:end func_L01_003BE190 */

/* localdecomp:start func_L01_003BE1A8 */
extern void func_L01_003BE1A8(void *p);
extern void func_L01_003BE1A8(void *);

extern void func_L01_003BDC88(void *, s32);

/* Calls func_L01_003BDC88 on the moby with flag 0: it releases the moby together with the linked
   moby and group it holds, probably as on death, skipping the extra step that a non-zero flag
   adds. */
void func_L01_003BE1A8(void *moby) {
    func_L01_003BDC88(moby, 0);
}
/* localdecomp:end func_L01_003BE1A8 */
