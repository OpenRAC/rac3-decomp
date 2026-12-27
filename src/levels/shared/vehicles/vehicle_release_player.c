#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_release_player.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

typedef struct {
    /* 0x000 */ u8 pad[0x2D8];
    /* 0x2D8 */ s32 driver;
    /* 0x2DC */ s32 gunner;
    /* 0x2E0 */ u8 pad2E0[0x2F8 - 0x2E0];
    /* 0x2F8 */ s32 flags;
} X_006683F8;
typedef struct {
    /* 0x0000 */ u8 pad[0x2528];
    /* 0x2528 */ X_006683F8 *vehicle;
    /* 0x252C */ u8 pad2[0x254C - 0x252C];
    /* 0x254C */ s32 seat_state;
} P_006683F8;

/* declared by functions of L39_00666F88.c, which this file was cut from */
extern s32 mp_vehicle_count;
extern char mp_vehicles[];

/* localdecomp:start func_L39_006683F8 */
extern s32 net_client_index[];

/* Detaches a departing client's player from his vehicle and empties his seat. When this console
   is the next client after the departing one and the player was driving, the vehicle gets flags
   4 and 2 and loses 0x20. */
void vehicle_release_player(P_006683F8 *player, s32 next_client) {
    X_006683F8 *vehicle;
    s32 seat_state;

    next_client = next_client + 1;
    if (next_client >= 8) next_client = 0;
    vehicle = player->vehicle;
    if (vehicle == 0) return;
    seat_state = player->seat_state;
    if (seat_state == 5 || seat_state == 3) {
        vehicle->driver = 0;
        if (net_client_index[0] == next_client) {
            player->vehicle->flags |= 4;
            player->vehicle->flags |= 2;
            player->vehicle->flags &= 0xFFFFFFDF;
        }
    } else if (seat_state == 6 || seat_state == 4) {
        vehicle->gunner = 0;
    }
    player->vehicle = 0;
    player->seat_state = 0;
}
/* localdecomp:end func_L39_006683F8 */

/* localdecomp:start func_L39_006684A0 */

typedef struct {
    f32 pos[3];
    f32 dir[3];
    s32 time;
    s32 uid;
    u8 flags;
} VehicleStateMsg;


typedef struct {
    u8 pad0[0x1F0];
    vu0_v4 unk_1F0;
    vu0_v4 unk_200;
    u8 pad210[0x10];
    vu0_v4 unk_220;
    u8 pad230[0x80];
    vu0_v4 pos;
    vu0_v4 unk_2C0;
    VehicleStateMoby *moby;
    u8 pad2D4[0xC];
    s32 time;
    s32 time2;
    u8 pad2E8[0x10];
    s32 flags;
    u8 pad2FC[5];
    u8 unk_301;
    u8 pad302[0x16];
    s32 blend_frames;
} MpVehicle;

/* `vehicle_find` is defined later in this file, returning a pointer to a typedef of its own
 * block (E_665D00), so it cannot be prototyped here under its name: an alias of it. */
extern void *vehicle_find_006684A0(s32);

/* Copies three floats from s into the vector d and sets its w to 0. */
static __inline__ void Set_006684A0(vu0_v4 *dst, f32 *src) {
    dst->x = src[0];
    dst->y = src[1];
    dst->z = src[2];
    dst->w = 0.0f;
}

/* Applies a received vehicle state message: an aim-only message stores the aim vector, otherwise
   it stores the target position and angles and marks them new, to snap (flag 1) or to blend the
   position over 25 frames (flag 2). */
void vehicle_receive_state(void *packet) {
    VehicleStateMsg *msg = packet;
    MpVehicle *vehicle = vehicle_find_006684A0(msg->uid);
    u8 msg_flags;
    s32 flags;

    if (vehicle == 0) {
        return;
    }
    msg_flags = msg->flags;
    if (msg_flags & 4) {
        Set_006684A0(&vehicle->unk_220, msg->dir);
        vehicle->time2 = msg->time;
        return;
    }
    if (msg_flags & 8) {
        vehicle->unk_301 = 1;
    } else {
        vehicle->unk_301 = 0;
    }
    Set_006684A0(&vehicle->unk_1F0, msg->pos);
    Set_006684A0(&vehicle->unk_200, msg->dir);
    flags = vehicle->flags;
    vehicle->time = msg->time;
    vehicle->flags = flags | 1;
    if (msg->flags & 1) {
        vehicle->flags = flags | 0x11;
    } else if (msg->flags & 2) {
        vehicle->blend_frames = 0x19;
        vehicle->pos = vehicle->moby->pos;
        __asm__ __volatile__(
            "lqc2 $vf2, 0x10(%0)\n"
            "lqc2 $vf1, 0x1F0(%1)\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0x2C0(%1)\n"
            : : "r"(vehicle->moby), "r"(vehicle) : "memory");
        vehicle->flags |= 2;
    } else {
        vehicle->flags = flags | 1;
    }
}
/* localdecomp:end func_L39_006684A0 */

/* localdecomp:start func_L39_006685D8 */
typedef struct {
    /* 0x000 */ s32 id;
    /* 0x004 */ u8 unk_04[0x2CC];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x340 - 0x2D4];
} MpVehicleEntry;
/* Returns the vehicle with the given UID, or 0. */
MpVehicleEntry *vehicle_find(s32 uid) {
    s32 i;
    for (i = 0; i < mp_vehicle_count; i++) {
        if (((MpVehicleEntry *)&mp_vehicles)[i].id == uid) return &((MpVehicleEntry *)&mp_vehicles)[i];
    }
    return 0;
}
/* localdecomp:end func_L39_006685D8 */
