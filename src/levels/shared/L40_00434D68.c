#include "common.h"

/* localdecomp:start func_L40_00434D68 */
extern u8 *D_L40_0024845C[];
extern s32 func_L40_003F6028(u8 *);

/* trigger_linked_light_enabled: Returns whether the Base Light linked to this object (moby index in pVar +0x50) lets it work (base_light_targetable); 0 when it has no link.
 * @param a0 the moby.
 */
s32 func_L40_00434D68(u8 *moby) {
    s32 light_index = *(s32 *)(*(u8 **)(moby + 104) + 80);
    s32 enabled = 0;
    if (light_index >= 0) {
        enabled = func_L40_003F6028(D_L40_0024845C[0] + (light_index << 8));
    }
    return enabled;
}
/* localdecomp:end func_L40_00434D68 */
