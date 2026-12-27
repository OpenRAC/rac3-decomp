#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x0000 */ u8 pad_00[0x1A14];
    /* 0x1A14 */ u8 unk_1A14;
} VehicleHasLocalDriverDriver;

typedef struct {
    /* 0x000 */ u8 pad_00[0x6D0];
    /* 0x6D0 */ s32 unk_6D0;
} VehicleHasLocalDriverPvar;

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D8];
    /* 0x2D8 */ s32 driver;
} VehicleHasLocalDriverPvarUnk6D0;




/* localdecomp:start func_L39_00531640 */
/* Returns 1 when the moby's vehicle has a driver whose byte 0x1A14 is set (probably a local
   player), else 0. */
s32 vehicle_has_local_driver(s32 moby) {
    s32 driver = ((VehicleHasLocalDriverPvarUnk6D0 *)((VehicleHasLocalDriverPvar *)(s32)((struct Moby *)moby)->pvar)->unk_6D0)->driver;
    s32 result = 0;
    if (driver != 0) {
        result = ((VehicleHasLocalDriverDriver *)driver)->unk_1A14 != 0;
    }
    return result;
}
/* localdecomp:end func_L39_00531640 */
