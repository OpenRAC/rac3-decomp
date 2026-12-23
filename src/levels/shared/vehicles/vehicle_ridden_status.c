#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_00354D88 */
extern s32 hero_ridden_vehicle[];
/* Returns 0 when the given moby is the one the hero is riding, otherwise 3. */
s32 vehicle_ridden_status(s32 moby) {
    return (hero_ridden_vehicle[0] == moby) ? 0 : 3;
}
/* localdecomp:end func_L18_00354D88 */
