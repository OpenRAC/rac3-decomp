#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x2D8]; s32 x2D8; s32 x2DC; u8 pad2E0[0x2F8 - 0x2E0]; s32 x2F8; } VehicleSeatRecordView;
typedef struct { u8 pad[0x2528]; VehicleSeatRecordView *x2528; u8 pad2[0x254C - 0x252C]; s32 x254C; } VehicleSeatHeroView;

/* localdecomp:start func_L39_006673E8 */
#include "vu0.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0x10];
} VehicleGunnerExitSlot;

typedef struct {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} VehicleGunnerExitMethods;

extern VehicleGunnerExitSlot mp_request_slots[];
extern vu0_v4 world_up_mp __attribute__((section(".sdata")));
extern void vec_set_length(void *, void *, f32);

/* Takes the player out of a vehicle's gunner seat: restores the hero's normal state and camera,
   advances the vehicle's exit-position counter, and for a local hero pushes him to a new
   position. The vehicle moby is then linked back to the driver, or to nobody. */
void vehicle_remove_gunner(void *vehicle, void *player, s32 clear_flag) {
    u8 *veh = vehicle;
    u8 *ratchet = player;
    u8 saved_flag;
    u8 *driver;
    vu0_v4 offset;

    saved_flag = ratchet[0x1A0A];
    *(s32 *)(veh + 0x2DC) = 0;
    if (ratchet != 0) {
        *(s32 *)(ratchet + 0x2578) = *(s32 *)(veh + 0x2D0);
        *(s32 *)(ratchet + 0x360) = 0x32;
        *(s32 *)(ratchet + 0x2528) = 0;
        *(s32 *)(ratchet + 0x254C) = 0;
        (*(VehicleGunnerExitMethods **)(ratchet + 0x14))->fn34(ratchet, 0, 1, 0, 1);
        mp_request_slots[*(s32 *)(ratchet + 0x2544)].x0 = 5;
        mp_request_slots[*(s32 *)(ratchet + 0x2544)].x8 = 10;
        if (clear_flag != 0) {
            ratchet[0x1A0A] = 0;
        } else {
            ratchet[0x1A0A] = saved_flag;
        }
        if (++*(s16 *)(veh + 0x306) >= 4) {
            *(s16 *)(veh + 0x306) = 0;
        }
        if (ratchet[0x1A14] != 0) {
            vec_set_length(&offset, &world_up_mp, *(f32 *)(ratchet + 0x132C));
            vec_add_ab(ratchet + 0x1180, ratchet + 0xA0, &offset);
        }
    }
    driver = *(u8 **)(veh + 0x2D8);
    if (driver != 0) {
        *(s32 *)(*(u8 **)(veh + 0x2D0) + 0xB8) = *(s32 *)(driver + 0x2524);
    } else {
        *(*(u8 **)(veh + 0x2D0) + 0xBE) &= 0xF7;
        *(*(u8 **)(veh + 0x2D0) + 0xBE) &= 0xEF;
        *(s32 *)(*(u8 **)(veh + 0x2D0) + 0xB8) = 0;
    }
}
/* localdecomp:end func_L39_006673E8 */
