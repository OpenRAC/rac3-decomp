#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00664B10 */
#include "vu0.h"


extern struct MpRequestSlots mp_request_slots_us[];
extern vu0_v4 world_up_mp_us __attribute__((section(".sdata")));
extern void vec_set_length_us(void *, void *, f32);


/* Takes the player out of a vehicle's gunner seat: restores the hero's normal state and camera,
   advances the vehicle's exit-position counter, and for a local hero pushes him to a new
   position. The vehicle moby is then linked back to the driver, or to nobody. */
void vehicle_remove_gunner_us(void *a0, void *a1, s32 c) {
    struct VehicleRemoveGunnerVeh *a = a0;
    struct VehicleRemoveGunnerRatchet *b = a1;
    u8 save;
    VehicleRemoveGunnerDriver *t;
    vu0_v4 v;

    save = b->saved_flag;
    a->unk_2DC = 0;
    if (b != 0) {
        b->unk_2578 = a->unk_2D0;
        b->ground_frames = 0x3C;
        b->unk_2528 = 0;
        b->seat_state = 0;
        (*(VehicleGunnerExitMethods **)&b->unk_14)->fn34(b, 0, 1, 0, 1);
        mp_request_slots_us[b->mp_request_slot_index].unk_00 = 5;
        mp_request_slots_us[b->mp_request_slot_index].left_slot = 10;
        if (c != 0) {
            b->saved_flag = 0;
        } else {
            b->saved_flag = save;
        }
        if (++a->counter >= 4) {
            a->counter = 0;
        }
        if (b->unk_1A14 != 0) {
            vec_set_length_us(&v, &world_up_mp_us, b->unk_132C);
            vec_add_ab(&b->unk_1180, &b->unk_A0, &v);
        }
    }
    t = a->driver;
    if (t != 0) {
        ((VehicleRemoveGunnerVehUnk2D0 *)a->unk_2D0)->unk_B8 = t->unk_2524;
    } else {
        *((u8 *)a->unk_2D0 + 0xBE) &= 0xF7;
        *((u8 *)a->unk_2D0 + 0xBE) &= 0xEF;
        ((VehicleRemoveGunnerVehUnk2D0 *)a->unk_2D0)->unk_B8 = 0;
    }
}
/* localdecomp:end func_L39_00664B10 */
