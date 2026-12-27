#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_0066A490 */
#include "vu0.h"


extern VehicleUpdateRemoteVehicleTypeCallbacks vehicle_type_callbacks[];
extern s32 net_time[];
extern void vec_scale(void *, void *, f32);
extern void net_smooth_reset(void *, void *, s32);
extern void net_smooth_update(void *, void *, s32 *);


/* Moves a vehicle that another console drives from the received state: feeds new targets to the
   motion tracker or blends a correction over 25 frames, handles a snap (flag 0x10) by
   teleporting the moby, then runs the class callbacks. Waits while a remote rider has bit 0 of
   +0x4D84 set. */
void vehicle_update_remote(struct VehicleUpdateRemoteRecord *vehicle) {
    vu0_v4 offset;
    s32 time;
    void *target;
    struct Moby *moby;
    u8 *rider;
    s32 frames_left;
    u32 flags;

    target = 0;
    moby = vehicle->moby;
    rider = vehicle->rider_2D8;
    if (rider != 0 && *(rider + 0x1A14) == 0 && (((VehicleUpdateRemoteRider *)rider)->unk_4D84 & 1)) {
        return;
    }
    rider = vehicle->rider_2DC;
    if (rider != 0 && *(rider + 0x1A14) == 0 && (((VehicleUpdateRemoteRider *)rider)->unk_4D84 & 1)) {
        return;
    }
    time = 0;
    if (vehicle->unk_2F8 & 1) {
        time = vehicle->time;
        vehicle->unk_2F8 &= ~1;
        target = &vehicle->target;
    }
    if (vehicle->unk_2F8 & 2) {
        vec_scale(&offset, &vehicle->unk_2C0, 1.0f - (f32)vehicle->frames_left / 25.0f);
        vec_add_ab(&vehicle->position_B0, &vehicle->unk_2B0, &offset);
        frames_left = vehicle->frames_left - 1;
        vehicle->frames_left = frames_left;
        if (frames_left <= 0) {
            net_smooth_reset(vehicle->track, &vehicle->position_B0, net_time[0]);
            qzero(&vehicle->unk_270);
            vehicle->unk_310 = 0;
            vehicle->unk_2F8 = (vehicle->unk_2F8 & ~0x22) | 8;
        }
    } else {
        net_smooth_update(vehicle->track, target, &time);
    }
    flags = vehicle->unk_2F8;
    if (flags & 0x10) {
        time = vehicle->time;
        vehicle->unk_2F8 = (flags & ~0x10) | 8;
        net_smooth_reset(vehicle->track, &vehicle->position_290, time);
        if (vehicle_type_callbacks[vehicle->unk_2FC].unk_00 != 0) {
            vehicle_type_callbacks[vehicle->unk_2FC].unk_00(moby);
        }
        *(vu0_v4 *)&moby->position = *(vu0_v4 *)&vehicle->position_290;
        *(vu0_v4 *)&moby->rotation = *(vu0_v4 *)&vehicle->position;
        *(vu0_v4 *)&vehicle->target = *(vu0_v4 *)&moby->position;
        *(vu0_v4 *)&vehicle->unk_200 = *(vu0_v4 *)&moby->rotation;
    }
    if (vehicle_type_callbacks[vehicle->unk_2FC].unk_08 != 0) {
        (vehicle_type_callbacks + vehicle->unk_2FC)->unk_08(moby);
    }
}
/* localdecomp:end func_L39_0066A490 */
