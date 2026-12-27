#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_0066A398 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x298];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 unk_29C[0x2D0 - 0x29C];
    /* 0x2D0 */ struct Moby *moby;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ VehicleCheckFallenView *driver;
    /* 0x2DC */ VehicleCheckFallenView *gunner;
    /* 0x2E0 */ u8 unk_2E0[0x2F0 - 0x2E0];
    /* 0x2F0 */ s32 respawn_timer;
} VehicleFallView;
extern f32 level_death_height;
extern s32 hero_local_index(void *);
extern void vehicle_remove_driver(void *, void *, s32);
extern void vehicle_remove_gunner(void *, void *, s32);
extern void tyhrranoid_two_eyed_release(void *);

/* When the vehicle has fallen arg units below its home height, or under the level's lower height
   limit, ejects both riders, hides the moby in state 7 and starts a 25-frame respawn countdown. */
void vehicle_check_fallen(VehicleFallView *vehicle, f32 max_drop) {
    VehicleCheckFallenView *rider;
    f32 height = vehicle->moby->position.z;
    if (height + max_drop < vehicle->unk_298 || height < level_death_height) {
        if (hero_local_index(vehicle->driver) >= 0) {
            rider = vehicle->driver;
            rider->unk_1A0A = 2;
            vehicle_remove_driver(vehicle, vehicle->driver, 0);
            tyhrranoid_two_eyed_release(rider);
            rider->unk_1A0A = 1;
        }
        if (hero_local_index(vehicle->gunner) >= 0) {
            rider = vehicle->gunner;
            rider->unk_1A0A = 2;
            vehicle_remove_gunner(vehicle, vehicle->gunner, 1);
            tyhrranoid_two_eyed_release(rider);
            rider->unk_1A0A = 1;
        }
        vehicle->moby->collision = 0;
        vehicle->moby->mode_flags |= 0x41;
        vehicle->moby->class_byte = 7;
        vehicle->respawn_timer = 25;
    }
}
/* localdecomp:end func_L39_0066A398 */
