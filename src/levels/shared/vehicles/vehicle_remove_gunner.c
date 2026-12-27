#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"


/* localdecomp:start func_L39_006673E8 */
#include "vu0.h"


extern struct MpRequestSlots mp_request_slots[];
extern vu0_v4 world_up_mp __attribute__((section(".sdata")));
extern void vec_set_length(void *, void *, f32);


/* Takes the player out of a vehicle's gunner seat: restores the hero's normal state and camera,
   advances the vehicle's exit-position counter, and for a local hero pushes him to a new
   position. The vehicle moby is then linked back to the driver, or to nobody. */
void vehicle_remove_gunner(void *vehicle, void *player, s32 clear_flag) {
    struct VehicleRemoveGunnerVeh *veh = vehicle;
    struct VehicleRemoveGunnerRatchet *ratchet = player;
    u8 saved_flag;
    VehicleRemoveGunnerDriver *driver;
    vu0_v4 offset;

    saved_flag = ratchet->saved_flag;
    veh->unk_2DC = 0;
    if (ratchet != 0) {
        ratchet->unk_2578 = veh->unk_2D0;
        ratchet->ground_frames = 0x32;
        ratchet->unk_2528 = 0;
        ratchet->seat_state = 0;
        (*(VehicleGunnerExitMethods **)&ratchet->unk_14)->fn34(ratchet, 0, 1, 0, 1);
        mp_request_slots[ratchet->mp_request_slot_index].unk_00 = 5;
        mp_request_slots[ratchet->mp_request_slot_index].left_slot = 10;
        if (clear_flag != 0) {
            ratchet->saved_flag = 0;
        } else {
            ratchet->saved_flag = saved_flag;
        }
        if (++veh->counter >= 4) {
            veh->counter = 0;
        }
        if (ratchet->unk_1A14 != 0) {
            vec_set_length(&offset, &world_up_mp, ratchet->unk_132C);
            vec_add_ab(&ratchet->unk_1180, &ratchet->unk_A0, &offset);
        }
    }
    driver = veh->driver;
    if (driver != 0) {
        ((VehicleRemoveGunnerVehUnk2D0 *)veh->unk_2D0)->unk_B8 = driver->unk_2524;
    } else {
        *((u8 *)veh->unk_2D0 + 0xBE) &= 0xF7;
        *((u8 *)veh->unk_2D0 + 0xBE) &= 0xEF;
        ((VehicleRemoveGunnerVehUnk2D0 *)veh->unk_2D0)->unk_B8 = 0;
    }
}
/* localdecomp:end func_L39_006673E8 */
