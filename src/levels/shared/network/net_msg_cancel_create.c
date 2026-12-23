#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/net_msg_cancel_create.h"

/* localdecomp:start func_L39_0066BB58 */
typedef struct N_0066BB58 N_0066BB58;
struct N_0066BB58 {
    s32 pad0[2];
    s32 f8;
    s32 fC;
    u8 pad10[0x74];
    N_0066BB58 *f84;
};
extern N_0066BB58 *net_in_pending_list;
extern void *net_msg_recv_free(N_0066BB58 *, N_0066BB58 **);
/* Drops the pending create message (type 0) for the given UID from the received list, if there
   is one. */
void net_msg_cancel_create(s32 uid) {
    N_0066BB58 *msg = net_in_pending_list;
    while (msg != 0) {
        s32 *q = &msg->f8;
        if (*q == 0 && q[1] == uid) {
            net_msg_recv_free(msg, &net_in_pending_list);
            return;
        }
        msg = msg->f84;
    }
}
/* localdecomp:end func_L39_0066BB58 */

/* localdecomp:start func_L39_0066BBB8 */
typedef struct NetMessage {
    s32 w0;
    s32 w4;
    s32 type;
    s32 wC;
    s32 time;
    s32 n;
    s32 data[(0x84 - 0x18) / 4];
    struct NetMessage *next;
} NetMessage;
typedef struct { s32 id; s32 a; s32 data[10]; } NetUnitGroup;
typedef struct { s32 id; s32 w4; s32 w8; s32 (*fn)(s32, s32, NetMessage *); } NetUnitClassRow;
typedef struct { u8 pad[0x128]; s32 w128; } NetStateClock;
extern NetUnitGroup unit_groups[];
extern NetUnitClassRow net_unit_class_rows[];
extern NetStateClock mp_network_state;
extern struct N_0066BB58 *net_in_pending_list;
extern void *net_msg_recv_free(struct N_0066BB58 *, struct N_0066BB58 **);
extern s32 net_class_find(s32);
extern s32 unit_group_alloc(void);
/* Processes the received messages that are due: a create message (type 0) goes to its class's
   create callback and a type-3 message fills a unit group with its list of UIDs; handled
   messages are freed. */
void net_msg_process_pending(void) {
    NetMessage *msg;
    s32 *q;
    s32 *src;
    s32 i;
    s32 j;
    s32 class_row;
    for (msg = (NetMessage *)net_in_pending_list; msg != 0; ) {
        q = &msg->type;
        switch (msg->type) {
        default:
            msg = msg->next;
            continue;
        case 0:
            if (q[2] > mp_network_state.w128) {
                msg = msg->next;
                continue;
            }
            class_row = net_class_find(q[3]);
            if (class_row < 0) {
                continue;
            }
            (*net_unit_class_rows[class_row].fn)(q[1], q[3], msg);
            break;
        case 3:
            if (q[2] > mp_network_state.w128) {
                msg = msg->next;
                continue;
            }
            for (i = 0; i < 40; i++) {
                if (unit_groups[i].id == 0) {
                    break;
                }
            }
            if (i == 40) {
                i = unit_group_alloc();
                if (i == -1) {
                    return;
                }
            }
            src = &q[4];
            unit_groups[i].id = q[1];
            unit_groups[i].a = q[3];
            for (j = 0; j < q[3]; j++) {
                unit_groups[i].data[j] = *src++;
            }
            break;
        }
        msg = ((NetMessage *(*)(NetMessage *, void *))net_msg_recv_free)(msg, &net_in_pending_list);
    }
}
/* localdecomp:end func_L39_0066BBB8 */

/* localdecomp:start func_L39_0066BD80 */
extern u8 mp_network_state_short[];
extern s32 *net_out_pending_list;
extern s32 *net_out_pending_list_b;
extern s32 dme_send_app();
extern s32 net_msg_receive(s32, s32, s32, s32 *);
extern s32 *net_msg_free(s32 *);

/* Sends up to n queued outgoing messages to the other consoles, handles each locally as well,
   and frees it. */
void net_msg_send_flush(s32 max_count) {
    u8 *net_state;
    s32 *msg;
    s32 i;

    msg = net_out_pending_list;
    i = 0;
    if (msg != 0) {
        net_state = mp_network_state_short;
        do {
            if (*(s32 *)(net_state + 0x170) == 0) {
                dme_send_app(net_state[0x7D4] | 0x50, *(s32 *)(net_state + 4), -1, *(s32 *)0x2405C4, msg[0], msg);
            }
            net_msg_receive(0, 0, 0, msg);
            i++;
            msg = net_msg_free(msg);
            if (i >= max_count) {
                net_out_pending_list_b = msg;
                break;
            }
        } while (msg != 0);
    }
}
/* localdecomp:end func_L39_0066BD80 */

/* localdecomp:start func_L39_0066BE40 */
typedef struct NetUnitMoby {
    u8 p0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 p1C[0x4C];
    s32 w68;
    u8 p6C[0x24];
    s32 w90;
    u8 p94[0x16];
    s16 hAA;
} NetUnitMoby;
typedef struct NetUnit {
    s32 w0;
    u8 p4[0x18];
    NetUnitMoby *obj;
    u8 p20[8];
    void (*f28)(NetUnitMoby *);
    void (*f2C)(void);
    u8 b30;
    u8 b31;
    u8 p32[0x12];
} NetUnit;
extern NetUnit net_units[50];
extern s32 net_messages_received;
extern s32 net_unit_update_time __attribute__((section(".sdata")));
extern s32 net_time[];
extern s32 frame_count_mp;
extern void func_L39_0066C420_0066BE40(void);
extern void net_msg_process_pending(void);
extern void net_msg_send_destroy(s32);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(NetUnitMoby *);

/* Per-frame update of the units: processes received messages, flushes up to five outgoing ones
   every 15 frames, runs each active unit's think (when owned) and update callbacks, and sends
   destroy for units outside 2 to 1021 on any axis. */
void unit_update_all(void) {
    s32 i;
    NetUnitMoby *moby;

    func_L39_0066C420_0066BE40();
    net_messages_received = 0;
    net_unit_update_time = net_time[0];
    net_msg_process_pending();
    if (frame_count_mp % 15 == 0) {
        net_msg_send_flush(5);
    }
    for (i = 0; i < 50; i++) {
        if (net_units[i].b31 == 1 && (moby = net_units[i].obj) != 0 && moby->w90 != 0 && moby->w68 != 0) {
            if (net_units[i].b30 != 0 && net_units[i].f2C != 0) {
                net_units[i].f2C();
            }
            if (net_units[i].f28 != 0) {
                net_units[i].f28(net_units[i].obj);
            }
            if ((moby = net_units[i].obj) != 0 && moby->hAA == 0x109D) {
                moby_anim_advance(moby);
                moby_update_bounds(net_units[i].obj);
            }
            if (net_units[i].obj->f10 < 2.0f || net_units[i].obj->f10 > 1021.0f || net_units[i].obj->f14 < 2.0f ||
                net_units[i].obj->f14 > 1021.0f || net_units[i].obj->f18 < 2.0f || net_units[i].obj->f18 > 1021.0f) {
                net_msg_send_destroy(net_units[i].w0);
            }
        }
    }
    func_L39_0066C420_0066BE40();
}
/* localdecomp:end func_L39_0066BE40 */
