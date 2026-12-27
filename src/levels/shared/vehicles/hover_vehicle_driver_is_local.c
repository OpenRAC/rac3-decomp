#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x0000 */ u8 pad_00[0x1A14];
    /* 0x1A14 */ u8 unk_1A14;
} HoverVehicleDriverIsLocalDriver;

typedef struct {
    /* 0x000 */ u8 pad_00[0x384];
    /* 0x384 */ s32 unk_384;
} HoverVehicleDriverIsLocalPvar;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D8];
    /* 0x2D8 */ s32 driver;
} HoverVehicleDriverIsLocalPvarUnk384;




/* localdecomp:start func_L39_00546250 */
/* Returns 1 if the vehicle has a driver who is on this console, else 0. */
s32 hover_vehicle_driver_is_local(s32 moby) {
    s32 driver = ((HoverVehicleDriverIsLocalPvarUnk384 *)((HoverVehicleDriverIsLocalPvar *)(s32)((struct Moby *)moby)->pvar)->unk_384)->driver;
    s32 result = 0;
    if (driver != 0) {
        result = ((HoverVehicleDriverIsLocalDriver *)driver)->unk_1A14 != 0;
    }
    return result;
}
/* localdecomp:end func_L39_00546250 */
