#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00543238 */
#include "vu0.h"

typedef struct {
    char pad0[0x270];
    u8 q270[0x10];
    char pad280[0x2D0 - 0x280];
    void *f2D0;
    char pad2D4[0x308 - 0x2D4];
    f32 f308;
    f32 f30C;
    s32 f310;
} In_00543238;

typedef struct {
    char pad0[0x384];
    In_00543238 *f384;
} Mid_00543238;

typedef struct {
    char pad0[0x68];
    Mid_00543238 *f68;
} Out_00543238;

extern void hover_vehicle_init_pvars(void *);

/* Resets a vehicle: stops it, sets the two floats at +0x308 and +0x30C of its vehicle record to
   60, and reinitializes its moby's pvars. */
void mp_hover_vehicle_reset(Out_00543238 *moby) {
    Mid_00543238 *pvars = moby->f68;
    In_00543238 *vehicle = (In_00543238 *)pvars->f384;
    qzero(vehicle->q270);
    vehicle->f308 = 60.0f;
    vehicle->f30C = 60.0f;
    vehicle->f310 = 0;
    hover_vehicle_init_pvars(vehicle->f2D0);
}
/* localdecomp:end func_L39_00543238 */

/* localdecomp:start func_L39_00543278 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 p0[0x1AC]; s32 w1AC; } Z_00543278;
typedef struct { u8 p0[0x10]; u128_t v10; u8 p20[0xF0 - 0x20]; u128_t vF0; } VehicleRiderMoby;
typedef struct {
    u8 p0[0x1A14]; u8 b1A14; u8 p1A15[0x2524 - 0x1A15];
    VehicleRiderMoby *rider_moby; u8 p2528[0x2538 - 0x2528];
    f32 f2538, f253C, f2540; u8 p2544[0x2558 - 0x2544];
    Z_00543278 *z2558;
} VehicleRiderHero;
typedef struct {
    u8 p0[0x230]; u128_t v230; u128_t v240; u128_t position; u128_t angles; u128_t velocity;
    u8 p280[0x2D8 - 0x280];
    VehicleRiderHero *driver; VehicleRiderHero *gunner; u8 p2E0[0x2F8 - 0x2E0];
    s32 w2F8; u8 p2FC[0x310 - 0x2FC]; f32 speed;
} MpHoverVehicle;
typedef struct { u8 p0[0x290]; u128_t v290; } MpHoverVehiclePvars;
typedef struct {
    u8 p0[0x10];
    union { u128_t v10; struct { f32 f10, f14, f18; } f; } u10;
    u8 p20[0xF0 - 0x20]; u128_t vF0;
} A_00543278;
typedef struct { u8 p0[0x68]; MpHoverVehiclePvars *b68; } AA_00543278;
extern void hover_vehicle_fly(void *);
extern s32 hover_vehicle_drift(void *);
extern f32 vec_length(void *);
extern void vehicle_check_fallen(void *, f32);

/* Per-frame movement of a vehicle: runs the piloted flight model when its driver is on this
   console (or flagged 4 at +0x2558, probably a bot), else the empty-vehicle one, then carries
   the occupants' hero mobys along and records its position and angles. */
void hover_vehicle_move(void *moby) {
    A_00543278 *self = moby;
    MpHoverVehiclePvars *pvars = ((AA_00543278 *)moby)->b68;
    MpHoverVehicle *vehicle = *(MpHoverVehicle **)((u8 *)pvars + 0x384);
    VehicleRiderHero *driver = vehicle->driver;
    if (driver != 0 && (driver->b1A14 != 0 || (driver->z2558 != 0 && (driver->z2558->w1AC & 4)))) {
        hover_vehicle_fly(self);
    } else {
        hover_vehicle_drift(self);
    }
    vehicle->velocity = pvars->v290;
    vehicle->speed = vec_length(&vehicle->velocity);
    vehicle_check_fallen(vehicle, 50.0f);
    if (vehicle->driver != 0) {
        vehicle->driver->rider_moby->v10 = self->u10.v10;
        vehicle->driver->rider_moby->vF0 = self->vF0;
    }
    if (vehicle->gunner != 0) {
        vehicle->gunner->rider_moby->v10 = self->u10.v10;
        vehicle->gunner->rider_moby->vF0 = self->vF0;
    }
    if (vehicle->w2F8 & 4) {
        if (vehicle->driver != 0 && vehicle->driver->b1A14 != 0) {
            vehicle->driver->f2538 = self->u10.f.f10;
            vehicle->driver->f253C = self->u10.f.f14;
            vehicle->driver->f2540 = self->u10.f.f18;
        }
        if (vehicle->gunner != 0 && vehicle->gunner->b1A14 != 0) {
            vehicle->gunner->f2538 = self->u10.f.f10;
            vehicle->gunner->f253C = self->u10.f.f14;
            vehicle->gunner->f2540 = self->u10.f.f18;
        }
        vehicle->v230 = self->u10.v10;
        vehicle->v240 = self->vF0;
    }
    vehicle->position = self->u10.v10;
    vehicle->angles = self->vF0;
}
/* localdecomp:end func_L39_00543278 */
