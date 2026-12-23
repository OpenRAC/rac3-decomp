#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00668620 */
typedef struct { s32 id; u8 p4[0x2CC]; s32 moby; u8 p2D4[0x340 - 0x2D4]; } MpVehicleListEntry;
extern s32 mp_vehicle_count;
extern MpVehicleListEntry mp_vehicles[];
/* Returns the vehicle whose moby is the given one, or 0. */
MpVehicleListEntry *vehicle_find_by_moby(s32 moby) {
    s32 i;
    MpVehicleListEntry *vehicle;
    for (i = 0; i < mp_vehicle_count; i++) {
        vehicle = &mp_vehicles[i];
        if (vehicle->moby == moby) return vehicle;
    }
    return 0;
}
/* localdecomp:end func_L39_00668620 */
