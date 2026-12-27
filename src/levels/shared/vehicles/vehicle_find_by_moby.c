#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L39_00668620 */
extern s32 mp_vehicle_count;
extern struct MpVehicles mp_vehicles[];
/* Returns the vehicle whose moby is the given one, or 0. */
struct MpVehicles *vehicle_find_by_moby(s32 moby) {
    s32 i;
    struct MpVehicles *vehicle;
    for (i = 0; i < mp_vehicle_count; i++) {
        vehicle = &mp_vehicles[i];
        if (vehicle->moby == moby) return vehicle;
    }
    return 0;
}
/* localdecomp:end func_L39_00668620 */
