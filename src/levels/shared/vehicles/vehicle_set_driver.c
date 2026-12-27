#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L39_00666F88.c, which this file was cut from */
extern s32 hero_local_index(void *);
extern void rumble_stop(s32, void *);

/* localdecomp:start func_L39_00667540 */
struct VehicleDriverHero;
typedef struct {
    /* 0x000 */ u8 unk_00[0x2D0];
    /* 0x2D0 */ struct Moby *moby;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ struct VehicleDriverHero *driver;
    /* 0x2DC */ u8 unk_2DC[0x1C];
    /* 0x2F8 */ s32 flags;
} VehicleDriverRecord;
typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 (*unk_34)(struct VehicleDriverHero *, s32, s32, s32, s32);
} VehicleDriverHeroVtable;
typedef struct VehicleDriverHero {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ VehicleDriverHeroVtable *vt;
    /* 0x0018 */ u8 unk_18[0x19F2];
    /* 0x1A0A */ u8 unk_1A0A;
    /* 0x1A0B */ u8 unk_1A0B[0xB19];
    /* 0x2524 */ s32 unk_2524;
    /* 0x2528 */ VehicleDriverRecord *vehicle;
    /* 0x252C */ s32 unk_252C;
    /* 0x2530 */ u8 unk_2530[4];
    /* 0x2534 */ void *unk_2534;
    /* 0x2538 */ u8 unk_2538[0x10];
    /* 0x2548 */ s32 team;
    /* 0x254C */ s32 seat_state;
} VehicleDriverHero;
extern s32 mp_profile_flag_test(VehicleDriverHero *, s32);
extern void help_show_mp(VehicleDriverHero *, s32);

/* Seats a player as a vehicle's driver: links the two, puts the hero in state 0x31, sets the
   team bit on the vehicle moby, shows the first-time help for the vehicle's class and flags the
   vehicle as driven locally (4) or remotely (0x20). */
void vehicle_set_driver(VehicleDriverRecord *vehicle, VehicleDriverHero *player) {
    s32 local_index = hero_local_index(player);
    if (local_index >= 0) rumble_stop(0, player->unk_2534);
    vehicle->driver = player;
    vehicle->flags &= 0xFFFFFBD1;
    vehicle->moby->parent = player->unk_2524;
    player->seat_state = 5;
    player->vehicle = vehicle;
    player->unk_252C = 0;
    player->vt->unk_34(player, 0x31, 1, 0, 1);
    if (local_index >= 0 || !(vehicle->flags & 0x4000000)) player->unk_1A0A = 1;
    if (player->team == 0) {
        vehicle->moby->pending_flags |= 0x10;
        vehicle->moby->pending_flags &= 0xF7;
    } else if (player->team == 1) {
        vehicle->moby->pending_flags |= 8;
        vehicle->moby->pending_flags &= 0xEF;
    }
    if (vehicle->moby->oclass == 0x107C) {
        if (mp_profile_flag_test(player, 0x1A) == 0) help_show_mp(player, 0x1A);
    } else if (vehicle->moby->oclass == 0x107E) {
        if (mp_profile_flag_test(player, 0x19) == 0) help_show_mp(player, 0x19);
    } else if (vehicle->moby->oclass == 0x10C2) {
        if (mp_profile_flag_test(player, 7) == 0) help_show_mp(player, 7);
    }
    if (local_index < 0) vehicle->flags |= 0x20;
    else vehicle->flags |= 4;
}
/* localdecomp:end func_L39_00667540 */
