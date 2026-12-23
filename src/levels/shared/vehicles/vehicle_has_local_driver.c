#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00531640 */
/* Returns 1 when the moby's vehicle has a driver whose byte 0x1A14 is set (probably a local
   player), else 0. */
s32 vehicle_has_local_driver(s32 moby) {
    s32 driver = *(s32 *)(*(s32 *)(*(s32 *)(moby + 104) + 1744) + 728);
    s32 result = 0;
    if (driver != 0) {
        result = *(u8 *)(driver + 6676) != 0;
    }
    return result;
}
/* localdecomp:end func_L39_00531640 */
