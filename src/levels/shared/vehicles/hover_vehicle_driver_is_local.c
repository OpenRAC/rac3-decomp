#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00546250 */
/* Returns 1 if the vehicle has a driver who is on this console, else 0. */
s32 hover_vehicle_driver_is_local(s32 moby) {
    s32 driver = *(s32 *)(*(s32 *)(*(s32 *)(moby + 104) + 900) + 728);
    s32 result = 0;
    if (driver != 0) {
        result = *(u8 *)(driver + 6676) != 0;
    }
    return result;
}
/* localdecomp:end func_L39_00546250 */
