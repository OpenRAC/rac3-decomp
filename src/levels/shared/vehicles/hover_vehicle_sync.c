#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

extern f32 vec_length(void *);
extern void vehicle_check_fallen(void *, f32);

/* localdecomp:start func_L39_00543410 */
#include "vu0.h"


extern void vec_scale(void *, void *, f32);
extern f32 angle_between(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void hover_vehicle_move(struct Moby *);
extern void hover_vehicle_collide_move(struct Moby *);


/*
 * Moves a vehicle toward where its record says it should be. With flag 2 clear it eases position
 * and heading toward the stored ones (or the driver's, when flagged 4) and then runs the normal
 * movement; with it set, it steers by the offset to the point and springs all three angles toward
 * the stored ones.
 */
void hover_vehicle_sync(struct Moby *moby) {
    vu0_v4 offset;
    struct HoverVehicle3Vars *pvars;
    struct HoverVehicleSyncRecord *vehicle;
    struct HoverVehicleSyncDriver *driver;
    f32 distance;
    f32 step;
    f32 turn_rate;
    f32 angle_error;

    pvars = moby->pvar;
    vehicle = pvars->vehicle;
    if (!(vehicle->unk_2F8 & 2)) {
        driver = vehicle->driver;
        if (driver != 0 && driver->unk_1A14 == 0 && (((HoverVehicleSyncDriverUnk2558 *)driver->unk_2558)->unk_1AC & 4)) {
            vec_sub_ab(&offset, &driver->unk_4D30, &moby->position);
            distance = vec_length(&offset);
            step = 0.0f;
            if (distance < 1.5f) {
                step = 1.0f;
            } else if (distance < 3.0f) {
                step = 1.75f;
            } else if (distance < 5.0f) {
                step = 2.5f;
            }
            if (0.0f < step) {
                vec_scale(&offset, &offset, step / 10.0f);
            }
            vec_add_ab(&moby->position, &moby->position, &offset);
            pvars->position_z=moby->position.z;
            angle_error = angle_between(moby->rotation.z, vehicle->target);
            turn_rate = 10.0f;
            if (0.7853982f < angle_error) {
                turn_rate = 120.0f;
            }
            StepAngleTowardTarget(&moby->rotation.z, 0, driver->target, turn_rate * 0.017453292f * 0.020000001f);
        } else {
            vec_sub_ba(&offset, &vehicle->unk_1F0, &moby->position);
            vec_scale(&offset, &offset, 0.1f);
            vec_add_ab(&moby->position, &moby->position, &offset);
            pvars->position_z=moby->position.z;
            angle_error = angle_between(moby->rotation.z, vehicle->target);
            turn_rate = 10.0f;
            if (0.7853982f < angle_error) {
                turn_rate = 120.0f;
            }
            StepAngleTowardTarget(&moby->rotation.z, 0, vehicle->target, turn_rate * 0.017453292f * 0.020000001f);
        }
    }
    if (vehicle->unk_2F8 & 2) {
        vec_sub_ab(&pvars->unk_290,&vehicle->unk_B0,&moby->position);
        vehicle->unk_270=pvars->unk_290;
        vehicle->length=vec_length(&pvars->unk_290);
        if (vehicle->length<0.002f) vehicle->length=0.0f;
        hover_vehicle_collide_move(moby);
        vehicle_check_fallen(vehicle,50.0f);
        angle_spring(&moby->rotation,vehicle->rate_200,vehicle->direction,0.0029321532f,0.014400001f,0.20943952f,0);
        angle_spring(&moby->rotation.y,vehicle->rate_204,vehicle->direction2,0.0029321532f,0.014400001f,0.20943952f,0);
        angle_spring(&moby->rotation.z,vehicle->target,vehicle->direction3,0.0029321532f,0.014400001f,0.20943952f,0);
    } else {
        hover_vehicle_move(moby);
    }
}
/* localdecomp:end func_L39_00543410 */
