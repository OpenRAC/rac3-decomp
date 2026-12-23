#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066E010 */
typedef struct S_0066E010q {
    u8 pad0[0x38];
    s32 w38;
} S_0066E010q;

typedef struct S_0066E010p {
    u8 pad0[4];
    S_0066E010q *w4;
} S_0066E010p;

typedef struct ShotPlayerRecord {
    u8 pad0[0x2558];
    S_0066E010p *w2558;
} ShotPlayerRecord;

typedef struct S_0066E010d {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x170 - 0xC];
    s32 w170;
} S_0066E010d;

extern S_0066E010d mp_network_state;
extern ShotPlayerRecord *mp_player_from_moby(s32);
extern s32 *vehicle_find_by_moby(s32);
extern s32 *unit_find_by_moby(s32);
extern s32 shot_event_add(s32, s32, s32, s32, s32, s32, s32, void *);

/* Records a shot event for shooter: resolves the object ID of the target moby (player, vehicle
   or unit, 0 if none) and passes it on as a local shot with the shot's moby and aim vector.
   Returns the event's ID, or -1. */
s32 shot_event_send(void *shooter, s32 kind, void *shot_moby, s32 target_moby, void *aim) {
    ShotPlayerRecord *target_player;
    s32 *target_uid;
    s32 target_id;
    S_0066E010d *net = &mp_network_state;
    if (net->w8 < 0 || net->w170 != 0) {
        return -1;
    }
    target_id = 0;
    target_player = mp_player_from_moby(target_moby);
    if (target_player != 0) {
        target_id = target_player->w2558->w4->w38;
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
    return shot_event_add(((ShotPlayerRecord *)shooter)->w2558->w4->w38, target_id, kind, 1, 0, 0, (s32)shot_moby, aim);
}
/* localdecomp:end func_L39_0066E010 */

/* localdecomp:start func_L39_0066E100 */
#include "vu0.h"

typedef struct S_0066E100v {
    f32 x;
    f32 y;
    f32 z;
} S_0066E100v;

typedef struct S_0066E100v4 {
    f32 x;
    f32 y;
    f32 z;
    s32 w;
} S_0066E100v4;

typedef struct S_0066E100pl {
    u8 pad0[0x2524];
    s32 w2524;
} S_0066E100pl;

typedef struct S_0066E100n {
    u8 pad0[0x10];
    S_0066E100v4 pos;
    u8 pad20[0x28 - 0x20];
    s32 w28;
    s32 w2C;
    u8 pad30[0x34 - 0x30];
    s16 h34;
    s16 h36;
    s32 w38;
    s32 w3C;
    void *w40;
    void *w44;
    void *w48;
    S_0066E100pl *w4C;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5C;
    s32 w60;
    s32 w64;
} S_0066E100n;

typedef struct ShotSendNetState {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} ShotSendNetState;

typedef struct ShotEventMsg {
    S_0066E100v pos;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    u8 b1C;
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
    S_0066E100v *aim = aim_ptr;
    S_0066E100n *shot;
    ShotEventMsg msg;
    s32 target_type;
    if (kind >= 5) {
    shot = shot_event_alloc();
    if (shot != 0) {
    shot->h34 = kind;
    shot->w64 = is_local;
    if (aim != 0) {
        S_0066E100v4 *pos = &shot->pos;
        pos->x = aim->x;
        pos->y = aim->y;
        pos->z = aim->z;
        pos->w = 0;
    } else {
        qzero(&shot->pos);
    }
    shot->w54 = shooter_id;
    if ((((u32)shooter_id >> 24) & 0xF) == 0) {
        shot->w4C = guber_find_player(shooter_id);
        if (shot->w4C != 0) {
            shot->w2C = shot->w4C->w2524;
        } else {
            shot->w2C = 0;
        }
    }
    shot->w50 = target_id;
    shot->w40 = 0;
    shot->w44 = 0;
    shot->w48 = 0;
    target_type = ((u32)target_id >> 24) & 0xF;
    if (target_type == 0) {
        shot->w40 = guber_find_player(target_id);
    } else if (target_type == 3) {
        shot->w44 = vehicle_find(target_id);
    } else if (target_type == 2) {
        shot->w48 = guber_find_unit(target_id);
    }
    shot->w60 = 0;
    shot->w5C = 0x106D;
    if (is_local != 0) {
        ShotSendNetState *net;
        S_0066E100v4 *sent_pos;
        shot->w28 = shot_moby;
        shot->h36 = 0;
        shot->w38 = (D_L39_00241160 * 5 + 2) / 6;
        net = (ShotSendNetState *)&mp_network_state;
        shot->w3C = net->w128;
        shot->w58 = net_next_object_id(1);
        sent_pos = &shot->pos;
        msg.b1C = kind;
        msg.w18 = shot->w58;
        msg.w10 = shooter_id;
        msg.w14 = target_id;
        msg.pos.x = sent_pos->x;
        msg.pos.y = sent_pos->y;
        msg.pos.z = sent_pos->z;
        msg.wC = net->w128;
        if (net->w170 == 0) {
            dme_send_app(net->b7D4, net->w4, -1, mp_app_channel_1, 0x20, &msg);
        }
    } else {
        shot->w3C = remote_time;
        shot->h36 = 1;
        shot->w58 = remote_id;
        shot->w38 = 0;
    }
    return shot->w58;
    }
    }
    return -1;
}
/* localdecomp:end func_L39_0066E100 */
