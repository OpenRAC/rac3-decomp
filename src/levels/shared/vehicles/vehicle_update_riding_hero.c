#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_update_riding_hero.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} VehiclePvars;

/* localdecomp:start func_L18_00350FB0 */
typedef int Quad_00350FB0 __attribute__((mode(TI)));
typedef union QF_00350FB0 {
    Quad_00350FB0 q;
    f32 f[4];
} QF_00350FB0;
typedef struct VehicleRideMoby {
    u8 pad00[0x10];
    Quad_00350FB0 q10;
    u8 pad20[0x68 - 0x20];
    u8 *vars;
    u8 pad6C[0xF0 - 0x6C];
    Quad_00350FB0 qF0;
} VehicleRideMoby;
typedef struct VehicleRideHero {
    u8 pad00[0x80];
    Quad_00350FB0 q80;
    Quad_00350FB0 q90;
    u8 padA0[0x30];
    QF_00350FB0 qD0;
    u8 padE0[0x110 - 0xE0];
    Quad_00350FB0 q110;
    u8 pad120[0x25C0 - 0x120];
    VehicleRideMoby *x25C0;
    u8 pad25C4[0x25E5 - 0x25C4];
    u8 b25E5;
} VehicleRideHero;

extern void moby_point_position(void *, s32, void *);
extern void map_reveal_around(void *);
extern VehicleRideHero hero;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

/* Keeps the hero riding the vehicle: places the hero on joint 8 with the vehicle's rotation and
   velocity and updates the point the hero structure tracks just above the vehicle. */
void vehicle_update_riding_hero(VehicleRideMoby *vehicle) {
    Quad_00350FB0 *ratchet_velocity = &hero.q110;
    Quad_00350FB0 *hero_pos;

    *ratchet_velocity = *(Quad_00350FB0 *)(vehicle->vars + 0x290);
    moby_point_position(vehicle, 8, (u8 *)hero.x25C0 + 0x10);
    hero_pos = &hero.q80;
    *hero_pos = hero.x25C0->q10;
    *(Quad_00350FB0 *)((u8 *)hero.x25C0 + 0xF0) = vehicle->qF0;
    hero.q90 = hero.x25C0->qF0;
    hero.b25E5 = 1;
    hero.qD0.q = vehicle->q10;
    hero.qD0.f[2] += 0.5f;
    if (level_current == 0x1A) {
        map_reveal_around(hero_pos);
    }
}
/* localdecomp:end func_L18_00350FB0 */
