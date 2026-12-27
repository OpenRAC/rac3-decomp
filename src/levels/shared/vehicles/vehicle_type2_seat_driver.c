#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0052CA90 */
#include "vu0.h"

typedef struct VehicleType2SeatDriverBody {
    u8 pad0[0x10];
    vu0_q unk_10;
} VehicleType2SeatDriverBody;

typedef struct VehicleType2SeatDriver {
    u8 pad0[0xA0];
    vu0_q unk_A0;
    vu0_q unk_B0;
    u8 padC0[0x424 - 0xC0];
    VehicleType2SeatDriverBody *unk_424;
} VehicleType2SeatDriver;

typedef struct VehicleType2SeatRecord {
    u8 pad0[0x250];
    vu0_q unk_250;
    u8 pad260_[0];
    vu0_q unk_260;
    u8 pad270[0x2D8 - 0x270];
    VehicleType2SeatDriver *ratchet;
} VehicleType2SeatRecord;

typedef struct VehicleType2SeatPvars {
    u8 pad0[0x1F8];
    VehicleType2SeatRecord *unk_1F8;
} VehicleType2SeatPvars;


extern vu0_v4 vehicle_type2_driver_offset;
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_point_local_mp(void *, void *, s32, f32, f32, f32);

/* Keeps the driver seated: places the seat point (a fixed offset turned by the vehicle's
   orientation) and the vehicle's rotation into the vehicle record and onto the driver, then
   updates the driver's body there. */
void vehicle_type2_seat_driver(struct Moby *moby) {
    VehicleType2SeatPvars *pvars = *(struct VehicleType2SeatPvars **)&moby->pvar;
    vu0_v4 seat_pos;

    if (pvars->unk_1F8->ratchet != 0) {
        mat3_from_euler_vu0(moby->matrix, &*(vu0_q *)&moby->rotation);
        vec_rotate_by_matrix(&seat_pos, &vehicle_type2_driver_offset, moby->matrix);
        vec_add_ab(&seat_pos, &seat_pos, &moby->position);
        pvars->unk_1F8->unk_250 = *(vu0_q *)&seat_pos;
        pvars->unk_1F8->ratchet->unk_A0 = *(vu0_q *)&seat_pos;
        pvars->unk_1F8->unk_260 = *(vu0_q *)&moby->rotation;
        pvars->unk_1F8->ratchet->unk_B0 = *(vu0_q *)&moby->rotation;
        pvars->unk_1F8->ratchet->unk_424->unk_10 = *(vu0_q *)&seat_pos;
        mat3_from_euler_vu0((u8 *)pvars->unk_1F8->ratchet->unk_424 + 0xC0, &pvars->unk_1F8->ratchet->unk_B0);
        hero_point_local_mp(pvars->unk_1F8->ratchet, (u8 *)pvars->unk_1F8->ratchet + 0xE0, 1, 0.0f, 0.0f, 0.7f);
    }
}
/* localdecomp:end func_L39_0052CA90 */
