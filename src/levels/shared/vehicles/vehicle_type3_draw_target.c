#include "common.h"
#include "version.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00533210 */
extern void spinning_decals_draw_mp(f32, u8 *, u8 *, s32, s32);

/* Draws the target marker for the vehicle's gun when it has an auto-aim target. */
void vehicle_type3_draw_target(struct Moby *moby) {
    struct VehicleType3Vars *pvars;

    RETURN_IF_REMOVED(moby);
    pvars = moby->pvar;
    if (pvars->unk_164 != 0) {
        spinning_decals_draw_mp(1.0f, pvars->unk_120, pvars->unk_130, 0, 1);
    }
}
/* localdecomp:end func_L39_00533210 */
