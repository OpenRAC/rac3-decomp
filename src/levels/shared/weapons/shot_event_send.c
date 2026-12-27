#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vector.h"
#include "structs/globals_network.h"
#include "structs/weapons_types.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_0066E010 */
typedef struct S_0066E010q {
    u8 pad0[0x38];
    s32 unk_38;
} S_0066E010q;

typedef struct S_0066E010p {
    u8 pad0[4];
    S_0066E010q *unk_04;
} S_0066E010p;


extern struct MpNetworkState mp_network_state;
extern struct Hero *mp_player_from_moby(s32);
extern s32 *vehicle_find_by_moby(s32);
extern s32 *unit_find_by_moby(s32);
extern s32 shot_event_add(s32, s32, s32, s32, s32, s32, s32, void *);

/* Records a shot event for shooter: resolves the object ID of the target moby (player, vehicle
   or unit, 0 if none) and passes it on as a local shot with the shot's moby and aim vector.
   Returns the event's ID, or -1. */
s32 shot_event_send(struct VehicleRecord *shooter, s32 kind, void *shot_moby, s32 target_moby, void *aim) {
    struct Hero *target_player;
    s32 *target_uid;
    s32 target_id;
    struct MpNetworkState *net = &mp_network_state;
    if (net->client < 0 || net->offline != 0) {
        return -1;
    }
    target_id = 0;
    target_player = mp_player_from_moby(target_moby);
    if (target_player != 0) {
        target_id = (*(struct S_0066E010p **)&target_player->unk_2558)->unk_04->unk_38;
    } else {
        target_uid = vehicle_find_by_moby(target_moby);
        if (target_uid != 0) {
            target_id = *target_uid;
        } else {
            target_uid = unit_find_by_moby(target_moby);
            if (target_uid != 0) {
                target_id = *target_uid;
            }
        }
    }
    return shot_event_add((*(struct S_0066E010p **)&((struct Hero *)shooter)->unk_2558)->unk_04->unk_38, target_id, kind, 1, 0, 0, (s32)shot_moby, aim);
}
/* localdecomp:end func_L39_0066E010 */

/* localdecomp:start func_L39_0066E100 */
#include "vu0.h"


typedef struct S_0066E100v4 {
    f32 x;
    f32 y;
    f32 z;
    s32 w;
} S_0066E100v4;

typedef struct S_0066E100pl {
    u8 pad0[0x2524];
    s32 unk_2524;
} S_0066E100pl;

typedef struct S_0066E100n {
    u8 pad0[0x10];
    S_0066E100v4 pos;
    u8 pad20[0x28 - 0x20];
    s32 shot_moby;
    s32 unk_2C;
    u8 pad30[0x34 - 0x30];
    s16 kind;
    s16 unk_36;
    s32 unk_38;
    s32 remote_time;
    void *unk_40;
    void *unk_44;
    void *unk_48;
    S_0066E100pl *unk_4C;
    s32 target_id;
    s32 shooter_id;
    s32 remote_id;
    s32 unk_5C;
    s32 unk_60;
    s32 unk_64;
} S_0066E100n;


typedef struct ShotEventMsg {
    Vec3f pos;
    s32 unk_0C;
    s32 shooter_id;
    s32 target_id;
    s32 remote_id;
    u8 kind;
} ShotEventMsg;

extern s32 D_L39_00241160;
extern s32 mp_app_channel_1;
extern S_0066E100n *shot_event_alloc(void);
extern S_0066E100pl *guber_find_player(s32);
extern void *vehicle_find(s32);
extern void *guber_find_unit(s32);
extern s32 net_next_object_id(s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Queues a shot event of kind 5 or more and returns its ID, or -1. A local shot gets a new ID
   and is sent to the other consoles; a remote one keeps the given ID and time. */
s32 shot_event_add(s32 shooter_id, s32 target_id, s32 kind, s32 is_local, s32 remote_id, s32 remote_time, s32 shot_moby, void *aim_ptr) {
    Vec3f *aim = aim_ptr;
    S_0066E100n *shot;
    ShotEventMsg msg;
    s32 target_type;
    if (kind >= 5) {
    shot = shot_event_alloc();
    if (shot != 0) {
    shot->kind = kind;
    shot->unk_64 = is_local;
    if (aim != 0) {
        S_0066E100v4 *pos = &shot->pos;
        pos->x = aim->x;
        pos->y = aim->y;
        pos->z = aim->z;
        pos->w = 0;
    } else {
        qzero(&shot->pos);
    }
    shot->shooter_id = shooter_id;
    if ((((u32)shooter_id >> 24) & 0xF) == 0) {
        shot->unk_4C = guber_find_player(shooter_id);
        if (shot->unk_4C != 0) {
            shot->unk_2C = shot->unk_4C->unk_2524;
        } else {
            shot->unk_2C = 0;
        }
    }
    shot->target_id = target_id;
    shot->unk_40 = 0;
    shot->unk_44 = 0;
    shot->unk_48 = 0;
    target_type = ((u32)target_id >> 24) & 0xF;
    if (target_type == 0) {
        shot->unk_40 = guber_find_player(target_id);
    } else if (target_type == 3) {
        shot->unk_44 = vehicle_find(target_id);
    } else if (target_type == 2) {
        shot->unk_48 = guber_find_unit(target_id);
    }
    shot->unk_60 = 0;
    shot->unk_5C = 0x106D;
    if (is_local != 0) {
        struct MpNetworkState *net;
        S_0066E100v4 *sent_pos;
        shot->shot_moby = shot_moby;
        shot->unk_36 = 0;
        shot->unk_38 = (D_L39_00241160 * 5 + 2) / 6;
        net = (struct MpNetworkState *)&mp_network_state;
        shot->remote_time = net->time;
        shot->remote_id = net_next_object_id(1);
        sent_pos = &shot->pos;
        msg.kind = kind;
        msg.remote_id = shot->remote_id;
        msg.shooter_id = shooter_id;
        msg.target_id = target_id;
        msg.pos.x = sent_pos->x;
        msg.pos.y = sent_pos->y;
        msg.pos.z = sent_pos->z;
        msg.unk_0C = net->time;
        if (net->offline == 0) {
            dme_send_app(net->reliable, net->connection, -1, mp_app_channel_1, 0x20, &msg);
        }
    } else {
        shot->remote_time = remote_time;
        shot->unk_36 = 1;
        shot->remote_id = remote_id;
        shot->unk_38 = 0;
    }
    return shot->remote_id;
    }
    }
    return -1;
}
/* localdecomp:end func_L39_0066E100 */
