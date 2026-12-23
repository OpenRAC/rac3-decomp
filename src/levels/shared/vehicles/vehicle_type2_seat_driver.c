#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0052CA90 */
#include "vu0.h"

typedef struct VehicleType2SeatDriverBody {
    u8 pad0[0x10];
    vu0_q q10;
} VehicleType2SeatDriverBody;

typedef struct VehicleType2SeatDriver {
    u8 pad0[0xA0];
    vu0_q qA0;
    vu0_q qB0;
    u8 padC0[0x424 - 0xC0];
    VehicleType2SeatDriverBody *p424;
} VehicleType2SeatDriver;

typedef struct VehicleType2SeatRecord {
    u8 pad0[0x250];
    vu0_q q250;
    u8 pad260_[0];
    vu0_q q260;
    u8 pad270[0x2D8 - 0x270];
    VehicleType2SeatDriver *p2D8;
} VehicleType2SeatRecord;

typedef struct VehicleType2SeatPvars {
    u8 pad0[0x1F8];
    VehicleType2SeatRecord *p1F8;
} VehicleType2SeatPvars;

typedef struct VehicleType2SeatMoby {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 pad20[0x68 - 0x20];
    VehicleType2SeatPvars *p68;
    u8 pad6C[0xC0 - 0x6C];
    u8 bC0[0x30];
    vu0_q qF0;
} VehicleType2SeatMoby;

extern vu0_v4 vehicle_type2_driver_offset;
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);

/* Keeps the driver seated: places the seat point (a fixed offset turned by the vehicle's
   orientation) and the vehicle's rotation into the vehicle record and onto the driver, then
   updates the driver's body there. */
void vehicle_type2_seat_driver(VehicleType2SeatMoby *moby) {
    VehicleType2SeatPvars *pvars = moby->p68;
    vu0_v4 seat_pos;

    if (pvars->p1F8->p2D8 != 0) {
        mat3_from_euler_vu0(moby->bC0, &moby->qF0);
        vec_rotate_by_matrix(&seat_pos, &vehicle_type2_driver_offset, moby->bC0);
        vec_add_ab(&seat_pos, &seat_pos, &moby->v10);
        pvars->p1F8->q250 = *(vu0_q *)&seat_pos;
        pvars->p1F8->p2D8->qA0 = *(vu0_q *)&seat_pos;
        pvars->p1F8->q260 = moby->qF0;
        pvars->p1F8->p2D8->qB0 = moby->qF0;
        pvars->p1F8->p2D8->p424->q10 = *(vu0_q *)&seat_pos;
        mat3_from_euler_vu0((u8 *)pvars->p1F8->p2D8->p424 + 0xC0, &pvars->p1F8->p2D8->qB0);
        hero_point_local_mp(pvars->p1F8->p2D8, (u8 *)pvars->p1F8->p2D8 + 0xE0, 1, 0.0f, 0.0f, 0.7f);
    }
}
/* localdecomp:end func_L39_0052CA90 */
