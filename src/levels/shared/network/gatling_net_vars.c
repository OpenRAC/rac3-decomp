#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_004259E0 */
/* gatling_net_vars: a net-sync callback: returns the turret's network block (pVar +0x220: target UID, event time, flags; 16 bytes) in *out_vars and its size in *out_size.
 * @return 0 */
s32 gatling_net_vars(u8 *turret, u8 **out_vars, s32 *out_size) {
    u8 *vars = *(u8 **)(turret + 104);
    *out_size = 16;
    *out_vars = vars + 544;
    return 0;
}
/* localdecomp:end func_L40_004259E0 */
