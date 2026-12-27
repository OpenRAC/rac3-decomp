#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_get.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"


/* localdecomp:start func_L39_00666F88 */
extern s32 mp_vehicle_count;
extern char mp_vehicles[];
/* Returns the vehicle at the given index in the vehicle table (0x340-byte records), or 0 when
   the index is past the vehicle count. */
char *vehicle_get(s32 index) {
    char *vehicle = 0;
    if (index < mp_vehicle_count) vehicle = mp_vehicles + index * 832;
    return vehicle;
}
/* localdecomp:end func_L39_00666F88 */

/* localdecomp:start func_L39_00666FB8 */
#include "vu0.h"
typedef struct {
    s32 uid;
    u8 pad4[0x10];
    void *unk_14;
    u8 pad18[8];
    vu0_q track;
    u8 pad30[0x110 - 0x30];
    void *unk_110;
    u8 pad114[0x1F0 - 0x114];
    vu0_q unk_1F0, unk_200;
    u8 pad210[0x230 - 0x210];
    vu0_q unk_230, unk_240, unk_250, unk_260;
    u8 pad270[0x290 - 0x270];
    vu0_q unk_290, unk_2A0, unk_2B0, unk_2C0;
    s32 moby;
    u8 pad2D4[0x2E0 - 0x2D4];
    s32 last_send_time;
    u8 pad2E4[0x2F4 - 0x2E4];
    s32 respawn_frames, flags;
    s16 type;
    u8 pad2FE[0x304 - 0x2FE];
    s16 uid2;
    u8 pad306[0x314 - 0x306];
    f32 ride_height;
    s32 unk_318;
    u8 pad31C[0x340 - 0x31C];
} MpVehicle;
extern char vehicle_guber_vtable[] __attribute__((section(".sdata")));
extern VehicleTypeRecord vehicle_type_records[];
extern struct MpNetworkState mp_network_state_00666FB8;
extern void net_smooth_reset(void *, void *, s32);
/* Appends a vehicle of the given type for a moby: gives it a type-3 guber UID, records the
   moby's position and angles as current, target and home, and starts its network motion tracker.
   Returns the new record. */
MpVehicle *vehicle_create(s32 type, struct Moby *moby, u32 a2, s32 respawn_frames, s32 flags, f32 ride_height)
{
  MpVehicle *vehicle;
  s32 count = mp_vehicle_count;
  s32 uid;
  vehicle = (MpVehicle *)(count * sizeof(MpVehicle));
  vehicle = (MpVehicle *)((char *)vehicle + (u32)mp_vehicles);
  vehicle->unk_14 = vehicle_guber_vtable;
  vehicle->ride_height = ride_height;
  vehicle->type = type;
  uid = count + 1;
  uid |= 0x3000000;
  vehicle->uid = uid;
  vehicle->moby = (s32) moby;
  vehicle->uid2 = moby->uid;
  vehicle->respawn_frames = respawn_frames;
  vehicle->flags = flags;
  vehicle->unk_290 = *(vu0_q *)&moby->position;
  vehicle->unk_2A0 = *(vu0_q *)&moby->rotation;
  vehicle->unk_250 = *(vu0_q *)&moby->position;
  vehicle->unk_260 = *(vu0_q *)&moby->rotation;
  vehicle->unk_110 = &vehicle_type_records[type];
  vehicle->unk_1F0 = *(vu0_q *)&moby->position;
  vehicle->unk_200 = *(vu0_q *)&moby->rotation;
  vehicle->unk_230 = *(vu0_q *)&moby->position;
  vehicle->unk_240 = *(vu0_q *)&moby->rotation;
  vehicle->unk_318 = 0;
  qzero(&vehicle->unk_2B0);
  qzero(&vehicle->unk_2C0);
  vehicle->last_send_time = mp_network_state_00666FB8.time;
  net_smooth_reset(&vehicle->track, &*(vu0_q *)&moby->position, mp_network_state_00666FB8.time);
  mp_vehicle_count = mp_vehicle_count + 1;
  return vehicle;
}
/* localdecomp:end func_L39_00666FB8 */

/* localdecomp:start func_L39_006670C0 */
typedef struct {
    Vec3f pos;
    Vec3f angles;
    s32 time;
    s32 uid;
    u8 flags;
} VehicleStateMsg;
__asm__(".extern D_L39_002405B4, 16");
extern s32 D_L39_002405B4;
extern struct MpNetworkState mp_network_state;
extern void fill_words(void *, s32, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Copies a three-float vector from s to d. */
static __inline__ void cp_006670C0(Vec3f *dst, Vec3f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
/*
 * Sends a vehicle state message of 0x24 bytes to the other consoles: position and angles, or only
 * the aim vector when aim_only is set, with the time, the vehicle UID and flag bits for snap,
 * blend and the byte. Nothing is sent when the network state word +0x170 is set.
 */
void vehicle_send_state(u8 *vehicle, s32 time, s32 snap, s32 blend, s32 aim_only) {
    VehicleStateMsg message;
    if (aim_only) {
        fill_words(&message, 0, 12);
        cp_006670C0(&message.angles, (Vec3f *)(vehicle + 0x210));
    } else {
        cp_006670C0(&message.pos, (Vec3f *)(vehicle + 0x230));
        cp_006670C0(&message.angles, (Vec3f *)(vehicle + 0x240));
    }
    message.uid = *(s32 *)vehicle;
    message.time = time;
    if (snap) {
        message.flags = 1;
    } else if (aim_only) {
        message.flags = 4;
    } else {
        message.flags = 0;
    }
    if (vehicle[0x300]) {
        message.flags |= 8;
    }
    if (blend) {
        message.flags |= 2;
    }
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x10, mp_network_state.connection, -1, D_L39_002405B4, 0x24, &message);
    }
}
/* localdecomp:end func_L39_006670C0 */

/* localdecomp:start func_L39_00667208 */
typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ s32 target;
} VehicleGetVehicleGuberEvent;
typedef struct {
    /* 0x000 */ u8 pad[0x324];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 pad328[8];
    /* 0x330 */ s32 unk_330;
} O_664930;
extern s32 guber_event_find(O_664930 *, s32, s32);
extern VehicleGetVehicleGuberEvent *guber_event_new(O_664930 *, s32, s32, s32);
extern void guber_event_write(VehicleGetVehicleGuberEvent *, void *, s32);
/*
 * Queues a guber event of the given type for a vehicle, with a 4-byte value and a destination
 * word, unless one of that type is already pending. Types 6 and 14 are only ever sent once, until
 * the flag is cleared.
 */
void vehicle_guber_event_new(O_664930 *vehicle, s32 value, u16 type, s32 target) {
    s32 buf[4];
    VehicleGetVehicleGuberEvent *event;
    if (type == 6 || type == 14) {
        if (vehicle->unk_324 != 0) {
            return;
        }
        vehicle->unk_324 = 1;
    }
    if (guber_event_find(vehicle, type, 0) != 0) {
        return;
    }
    event = guber_event_new(vehicle, type, 0, -1);
    buf[0] = value;
    guber_event_write(event, buf, 4);
    event->target = target;
    vehicle->unk_330 = 0;
}
/* localdecomp:end func_L39_00667208 */

/* localdecomp:start func_L39_006672C0 */
struct Pl_006672C0;
struct HeroVtable {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
};
typedef struct Pl_006672C0 {
    u8 pad0[0x14];
    struct HeroVtable *vt;
    u8 pad18[0x1A0A - 0x18];
    u8 unk_1A0A;
    u8 pad1A0B[0x2524 - 0x1A0B];
    struct { u8 pad98[0x98]; s32 w98; } *unk_2524;
    void *vehicle;
    s32 unk_252C;
    u8 pad2530[0x2534 - 0x2530];
    void *unk_2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 team;
    s32 seat_state;
} Pl_006672C0;
typedef struct {
    u8 pad0[0x2D0];
    struct Moby *moby;
    u8 pad2D4[0x2DC - 0x2D4];
    void *gunner;
    u8 pad2E0[0x2F8 - 0x2E0];
    u32 flags;
} Self;
extern s32 hero_local_index(void *);
extern void rumble_stop(s32, void *);

/* Seats a player in a vehicle's second (gunner) seat: links the two, puts the hero in state
   0x31, attaches the player's hero moby to the vehicle moby and sets the team bit on the vehicle
   moby. */
void vehicle_set_gunner(Self *vehicle, Pl_006672C0 *player) {
    s32 local_index = hero_local_index(player);
    if (local_index >= 0) {
        rumble_stop(0, player->unk_2534);
    }
    vehicle->gunner = player;
    player->seat_state = 6;
    player->vehicle = vehicle;
    player->unk_252C = 0;
    player->vt->fn34(player, 0x31, 1, 0, 1);
    vehicle->moby->parent = player->unk_2524;
    vehicle->flags &= 0xFFFFFBFF;
    if (player->team == 0) {
        vehicle->moby->pending_flags |= 0x10;
        vehicle->moby->pending_flags &= 0xF7;
    } else if (player->team == 1) {
        vehicle->moby->pending_flags |= 8;
        vehicle->moby->pending_flags &= 0xEF;
    }
    player->unk_2524->w98 = 0;
    if (local_index >= 0 || (vehicle->flags & 0x4000000) == 0) {
        player->unk_1A0A = 1;
    }
}
/* localdecomp:end func_L39_006672C0 */
