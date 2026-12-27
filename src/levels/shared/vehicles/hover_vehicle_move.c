#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00543238 */
#include "vu0.h"

typedef struct {
    char pad0[0x270];
    u8 unk_270[0x10];
    char pad280[0x2D0 - 0x280];
    void *moby;
    char pad2D4[0x308 - 0x2D4];
    f32 unk_308;
    f32 unk_30C;
    s32 unk_310;
} In_00543238;

typedef struct {
    char pad0[0x384];
    In_00543238 *vehicle;
} Mid;


extern void hover_vehicle_init_pvars(void *);

/*
 * Resets a vehicle: stops it, sets the two floats of its vehicle record to 60, and reinitializes
 * its moby's pvars.
 */
void mp_hover_vehicle_reset(struct Moby *moby) {
    Mid *pvars = moby->pvar;
    In_00543238 *vehicle = pvars->vehicle;
    qzero(vehicle->unk_270);
    vehicle->unk_308 = 60.0f;
    vehicle->unk_30C = 60.0f;
    vehicle->unk_310 = 0;
    hover_vehicle_init_pvars(vehicle->moby);
}
/* localdecomp:end func_L39_00543238 */

/* localdecomp:start func_L39_00543278 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x1AC];
    /* 0x1AC */ s32 unk_1AC;
} Z_00543278;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 unk_20[0xF0 - 0x20];
    /* 0xF0 */ vu0_q angles;
} VehicleRiderMoby;
typedef struct {
    /* 0x0000 */ u8 unk_00[0x1A14];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0x2524 - 0x1A15];
    /* 0x2524 */ VehicleRiderMoby *rider_moby;
    /* 0x2528 */ u8 unk_2528[0x2538 - 0x2528];
    /* 0x2538 */ f32 unk_2538;
    /* 0x253C */ f32 unk_253C;
    /* 0x2540 */ f32 unk_2540;
    /* 0x2544 */ u8 unk_2544[0x2558 - 0x2544];
    /* 0x2558 */ Z_00543278 *unk_2558;
} VehicleRiderHero;
typedef struct {
    /* 0x000 */ u8 unk_00[0x230];
    /* 0x230 */ vu0_q unk_230;
    /* 0x240 */ vu0_q angles2;
    /* 0x250 */ vu0_q position;
    /* 0x260 */ vu0_q angles;
    /* 0x270 */ vu0_q velocity;
    /* 0x280 */ u8 unk_280[0x2D8 - 0x280];
    /* 0x2D8 */ VehicleRiderHero *driver;
    /* 0x2DC */ VehicleRiderHero *gunner;
    /* 0x2E0 */ u8 unk_2E0[0x2F8 - 0x2E0];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x310 - 0x2FC];
    /* 0x310 */ f32 speed;
} MpHoverVehicle;
typedef struct {
    u8 unk_00[0x10];
    union { vu0_q v10; struct { f32 f10, f14, f18; } f; } unk_10;
    u8 unk_20[0xF0 - 0x20]; vu0_q angles;
} A_00543278;
extern void hover_vehicle_fly(void *);
extern s32 hover_vehicle_drift(void *);
extern f32 vec_length(void *);
extern void vehicle_check_fallen(void *, f32);

/*
 * Per-frame movement of a vehicle: runs the piloted flight model when its driver is on this
 * console (or flagged 4, probably a bot), else the empty-vehicle one, then carries the occupants'
 * hero mobys along and records its position and angles.
 */
void hover_vehicle_move(struct Moby *moby) {
    A_00543278 *self = moby;
    struct HoverVehicle3Vars *pvars = moby->pvar;
    MpHoverVehicle *vehicle = pvars->vehicle;
    VehicleRiderHero *driver = vehicle->driver;
    if (driver != 0 && (driver->unk_1A14 != 0 || (driver->unk_2558 != 0 && (driver->unk_2558->unk_1AC & 4)))) {
        hover_vehicle_fly(self);
    } else {
        hover_vehicle_drift(self);
    }
    vehicle->velocity = *(vu0_q *)&pvars->unk_290;
    vehicle->speed = vec_length(&vehicle->velocity);
    vehicle_check_fallen(vehicle, 50.0f);
    if (vehicle->driver != 0) {
        vehicle->driver->rider_moby->unk_10 = self->unk_10.v10;
        vehicle->driver->rider_moby->angles = self->angles;
    }
    if (vehicle->gunner != 0) {
        vehicle->gunner->rider_moby->unk_10 = self->unk_10.v10;
        vehicle->gunner->rider_moby->angles = self->angles;
    }
    if (vehicle->unk_2F8 & 4) {
        if (vehicle->driver != 0 && vehicle->driver->unk_1A14 != 0) {
            vehicle->driver->unk_2538 = self->unk_10.f.f10;
            vehicle->driver->unk_253C = self->unk_10.f.f14;
            vehicle->driver->unk_2540 = self->unk_10.f.f18;
        }
        if (vehicle->gunner != 0 && vehicle->gunner->unk_1A14 != 0) {
            vehicle->gunner->unk_2538 = self->unk_10.f.f10;
            vehicle->gunner->unk_253C = self->unk_10.f.f14;
            vehicle->gunner->unk_2540 = self->unk_10.f.f18;
        }
        vehicle->unk_230 = self->unk_10.v10;
        vehicle->angles2 = self->angles;
    }
    vehicle->position = self->unk_10.v10;
    vehicle->angles = self->angles;
}
/* localdecomp:end func_L39_00543278 */
