#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0053FFD8 */
/* guber_unit_moby: returns the moby of a unit-table entry (struct GuberUnit +0x1C).
 * @return the moby pointer */
s32 guber_unit_moby(void *unit) {
    return (*(s32 *)((u8 *)unit + 0x1C));
}
/* localdecomp:end func_L40_0053FFD8 */
