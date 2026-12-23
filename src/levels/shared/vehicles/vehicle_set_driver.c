#include "common.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x2D8]; s32 x2D8; s32 x2DC; u8 pad2E0[0x2F8 - 0x2E0]; s32 x2F8; } VehicleSeatRecordView;
typedef struct { u8 pad[0x2528]; VehicleSeatRecordView *x2528; u8 pad2[0x254C - 0x252C]; s32 x254C; } VehicleSeatHeroView;

/* declared by functions of L39_00666F88.c, which this file was cut from */
extern s32 hero_local_index(void *);
extern void rumble_stop(s32, void *);

/* localdecomp:start func_L39_00667540 */
struct VehicleDriverHero;
typedef struct { u8 p0[0xAA]; s16 hAA; u8 pAC[0xC]; s32 wB8; u8 pBC[2]; u8 bBE; } VehicleDriverVehicleMoby;
typedef struct { u8 p0[0x2D0]; VehicleDriverVehicleMoby *moby; u8 p2D4[4]; struct VehicleDriverHero *driver; u8 p2DC[0x1C]; s32 flags; } VehicleDriverRecord;
typedef struct { u8 p0[0x34]; s32 (*f34)(struct VehicleDriverHero *, s32, s32, s32, s32); } VehicleDriverHeroVtable;
typedef struct VehicleDriverHero { u8 p0[0x14]; VehicleDriverHeroVtable *vt; u8 p18[0x19F2]; u8 b1A0A; u8 p1A0B[0xB19]; s32 w2524; VehicleDriverRecord *vehicle; s32 w252C; u8 p2530[4]; void *w2534; u8 p2538[0x10]; s32 team; s32 seat_state; } VehicleDriverHero;
extern s32 hero_local_index(void *);
extern void rumble_stop(s32, void *);
extern s32 mp_profile_flag_test(VehicleDriverHero *, s32);
extern void help_show_mp(VehicleDriverHero *, s32);

/* Seats a player as a vehicle's driver: links the two, puts the hero in state 0x31, sets the
   team bit on the vehicle moby, shows the first-time help for the vehicle's class and flags the
   vehicle as driven locally (4) or remotely (0x20). */
void vehicle_set_driver(VehicleDriverRecord *vehicle, VehicleDriverHero *player) {
    s32 local_index = hero_local_index(player);
    if (local_index >= 0) rumble_stop(0, player->w2534);
    vehicle->driver = player;
    vehicle->flags &= 0xFFFFFBD1;
    vehicle->moby->wB8 = player->w2524;
    player->seat_state = 5;
    player->vehicle = vehicle;
    player->w252C = 0;
    player->vt->f34(player, 0x31, 1, 0, 1);
    if (local_index >= 0 || !(vehicle->flags & 0x4000000)) player->b1A0A = 1;
    if (player->team == 0) {
        vehicle->moby->bBE |= 0x10;
        vehicle->moby->bBE &= 0xF7;
    } else if (player->team == 1) {
        vehicle->moby->bBE |= 8;
        vehicle->moby->bBE &= 0xEF;
    }
    if (vehicle->moby->hAA == 0x107C) {
        if (mp_profile_flag_test(player, 0x1A) == 0) help_show_mp(player, 0x1A);
    } else if (vehicle->moby->hAA == 0x107E) {
        if (mp_profile_flag_test(player, 0x19) == 0) help_show_mp(player, 0x19);
    } else if (vehicle->moby->hAA == 0x10C2) {
        if (mp_profile_flag_test(player, 7) == 0) help_show_mp(player, 7);
    }
    if (local_index < 0) vehicle->flags |= 0x20;
    else vehicle->flags |= 4;
}
/* localdecomp:end func_L39_00667540 */
