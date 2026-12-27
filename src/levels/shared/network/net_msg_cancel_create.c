#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/net_msg_cancel_create.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_network_records.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066BB58 */
extern struct NetInPendingList *net_in_pending_list;
extern void *net_msg_recv_free(struct NetInPendingList *, struct NetInPendingList **);
/* Drops the pending create message (type 0) for the given UID from the received list, if there
   is one. */
void net_msg_cancel_create(s32 uid) {
    struct NetInPendingList *msg = net_in_pending_list;
    while (msg != 0) {
        s32 *q = &msg->unk_08;
        if (*q == 0 && q[1] == uid) {
            net_msg_recv_free(msg, &net_in_pending_list);
            return;
        }
        msg = msg->msg;
    }
}
/* localdecomp:end func_L39_0066BB58 */

/* localdecomp:start func_L39_0066BBB8 */
extern struct UnitGroups unit_groups[];
extern NetUnitClassRow net_unit_class_rows[];
extern struct MpNetworkState mp_network_state;
extern s32 net_class_find(s32);
extern s32 unit_group_alloc(void);
/* Processes the received messages that are due: a create message (type 0) goes to its class's
   create callback and a type-3 message fills a unit group with its list of UIDs; handled
   messages are freed. */
void net_msg_process_pending(void) {
    struct NetInPendingList *msg;
    s32 *q;
    s32 *src;
    s32 i;
    s32 j;
    s32 class_row;
    for (msg = (struct NetInPendingList *)net_in_pending_list; msg != 0; ) {
        q = &msg->unk_08;
        switch (msg->unk_08) {
        default:
            msg = msg->msg;
            continue;
        case 0:
            if (q[2] > mp_network_state.time) {
                msg = msg->msg;
                continue;
            }
            class_row = net_class_find(q[3]);
            if (class_row < 0) {
                continue;
            }
            (*net_unit_class_rows[class_row].fn)(q[1], q[3], msg);
            break;
        case 3:
            if (q[2] > mp_network_state.time) {
                msg = msg->msg;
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
            unit_groups[i].unk_04 = q[3];
            for (j = 0; j < q[3]; j++) {
                unit_groups[i].data[j] = *src++;
            }
            break;
        }
        msg = ((struct NetInPendingList *(*)(struct NetInPendingList *, void *))net_msg_recv_free)(msg, &net_in_pending_list);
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
    struct MpNetworkState *net_state;
    s32 *msg;
    s32 i;

    msg = net_out_pending_list;
    i = 0;
    if (msg != 0) {
        net_state = mp_network_state_short;
        do {
            if (net_state->offline == 0) {
                dme_send_app(net_state->reliable | 0x50, net_state->connection, -1, *(s32 *)0x2405C4, msg[0], msg);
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
extern NetUnit net_units[50];
extern s32 net_messages_received;
extern s32 net_unit_update_time __attribute__((section(".sdata")));
extern s32 net_time[];
extern s32 frame_count_mp;
extern void func_L39_0066C420_0066BE40(void);
extern void net_msg_process_pending(void);
extern void net_msg_send_destroy(s32);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(struct Moby *);

/* Per-frame update of the units: processes received messages, flushes up to five outgoing ones
   every 15 frames, runs each active unit's think (when owned) and update callbacks, and sends
   destroy for units outside 2 to 1021 on any axis. */
void unit_update_all(void) {
    s32 i;
    struct Moby *moby;

    func_L39_0066C420_0066BE40();
    net_messages_received = 0;
    net_unit_update_time = net_time[0];
    net_msg_process_pending();
    if (frame_count_mp % 15 == 0) {
        net_msg_send_flush(5);
    }
    for (i = 0; i < 50; i++) {
        if (net_units[i].unk_31 == 1 && (moby = net_units[i].obj) != 0 && moby->guber != 0 && moby->pvar != 0) {
            if (net_units[i].unk_30 != 0 && net_units[i].unk_2C != 0) {
                net_units[i].unk_2C();
            }
            if (net_units[i].unk_28 != 0) {
                net_units[i].unk_28(net_units[i].obj);
            }
            if ((moby = net_units[i].obj) != 0 && moby->oclass == 0x109D) {
                moby_anim_advance(moby);
                moby_update_bounds(net_units[i].obj);
            }
            if (net_units[i].obj->position.x < 2.0f || net_units[i].obj->position.x > 1021.0f || net_units[i].obj->position.y < 2.0f ||
                net_units[i].obj->position.y > 1021.0f || net_units[i].obj->position.z < 2.0f || net_units[i].obj->position.z > 1021.0f) {
                net_msg_send_destroy(net_units[i].uid);
            }
        }
    }
    func_L39_0066C420_0066BE40();
}
/* localdecomp:end func_L39_0066BE40 */
