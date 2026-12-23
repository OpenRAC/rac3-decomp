#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066A398 */
typedef struct { u8 p0[0x1A0A]; u8 b1A0A; } S_0066A398x;
typedef struct { u8 p0[0x18]; f32 f18; u8 p1C[0x34 - 0x1C]; u16 w34; u8 p36[0x98 - 0x36]; s32 w98; u8 p9C[0xBC - 0x9C]; u8 bBC; } VehicleFallMoby;
typedef struct {
    u8 p0[0x298]; f32 f298; u8 p29C[0x2D0 - 0x29C];
    VehicleFallMoby *moby; u8 p2D4[4]; S_0066A398x *driver; S_0066A398x *gunner;
    u8 p2E0[0x2F0 - 0x2E0]; s32 respawn_timer;
} VehicleFallView;
extern f32 level_death_height;
extern s32 hero_local_index(void *);
extern void vehicle_remove_driver(void *, void *, s32);
extern void vehicle_remove_gunner(void *, void *, s32);
extern void tyhrranoid_two_eyed_release(void *);

/* When the vehicle has fallen arg units below its home height, or under the level's lower height
   limit, ejects both riders, hides the moby in state 7 and starts a 25-frame respawn countdown. */
void vehicle_check_fallen(VehicleFallView *vehicle, f32 max_drop) {
    S_0066A398x *rider;
    f32 height = vehicle->moby->f18;
    if (height + max_drop < vehicle->f298 || height < level_death_height) {
        if (hero_local_index(vehicle->driver) >= 0) {
            rider = vehicle->driver;
            rider->b1A0A = 2;
            vehicle_remove_driver(vehicle, vehicle->driver, 0);
            tyhrranoid_two_eyed_release(rider);
            rider->b1A0A = 1;
        }
        if (hero_local_index(vehicle->gunner) >= 0) {
            rider = vehicle->gunner;
            rider->b1A0A = 2;
            vehicle_remove_gunner(vehicle, vehicle->gunner, 1);
            tyhrranoid_two_eyed_release(rider);
            rider->b1A0A = 1;
        }
        vehicle->moby->w98 = 0;
        vehicle->moby->w34 |= 0x41;
        vehicle->moby->bBC = 7;
        vehicle->respawn_timer = 25;
    }
}
/* localdecomp:end func_L39_0066A398 */
