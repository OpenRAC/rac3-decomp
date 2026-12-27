#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/system/unit_group_alloc.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_system_records.h"
#include "structs/globals_network.h"
#include "structs/globals_system.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066C038 */

extern struct UnitGroups unit_groups[40];
extern void *guber_find_unit_0066C038(s32 id);

/* Returns the index of a free unit group: an empty one, or one whose first member is no longer
   an active unit (which is then cleared). -1 when all 40 are in use. */
s32 unit_group_alloc(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 40; i++) {
        if (unit_groups[i].id == 0) {
            return i;
        }
        j = -1;
        while (++j < unit_groups[i].unk_04 && guber_find_unit_0066C038(unit_groups[i].data[j]) == 0) {
            unit_groups[i].id = 0;
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0066C038 */

/* localdecomp:start func_L39_0066C110 */
extern s32 net_messages_received;
__asm__(".extern D_L39_0024CF70, 4");
extern s32 net_messages_received_b;
extern s32 net_in_pending_list;
struct NetInMessage;
extern u8 *guber_find_unit_0066C110(s32 id);
extern struct NetInMessage *net_msg_recv_alloc(struct NetInMessage **head);
extern void unit_apply_ownership(void *p);
extern void net_msg_cancel_create(s32 id);
extern void mp_memcpy(void *, void *, s32);

/* Takes in one network message: an ownership change is applied at once, otherwise it is copied
   onto the unit's queue, or onto the global pending list for create and group messages. A
   destroy for an unknown UID cancels its pending create. Returns the message size. */
s32 net_msg_receive(s32 a0, s32 a1, s32 a2, s32 *msg) {
    s32 *q;
    u8 *unit;
    void *copy;
    s32 uid;

    q = msg + 2;
    uid = q[1];
    net_messages_received = net_messages_received_b + 1;
    unit = guber_find_unit_0066C110(uid);
    copy = 0;
    if (q[0] == 6) {
        unit_apply_ownership(msg);
        return msg[0];
    }
    if (unit != 0) {
        copy = net_msg_recv_alloc((struct NetInMessage **)(unit + 0x38));
    } else if (q[0] == 0 || q[0] == 3) {
        copy = net_msg_recv_alloc((struct NetInMessage **)&net_in_pending_list);
    }
    if (copy != 0) {
        mp_memcpy(copy, msg, msg[0]);
    } else if (q[0] == 2 && unit == 0) {
        net_msg_cancel_create(q[1]);
    }
    return msg[0];
}
/* localdecomp:end func_L39_0066C110 */

/* localdecomp:start func_L39_0066C1F0 */

extern struct NetUnits net_units[50];

/* Returns the active entry of the 50-unit table whose UID is id, or 0. */
struct NetUnits *guber_find_unit(s32 uid) {
    struct NetUnits *unit;

    unit = net_units;
    do {
        if (unit->active == 1 && unit->uid == uid) {
            return unit;
        }
        unit++;
    } while ((s32)unit < (s32)&net_units[50]);
    return 0;
}
/* localdecomp:end func_L39_0066C1F0 */

/* localdecomp:start func_L39_0066C238 */
typedef struct {
    u8 pad[28];
    s32 id;
    u8 pad2[17];
    u8 active;
    u8 pad3[18];
} Ent;


/* Returns the active entry of the unit table whose moby is the given one, or 0. */
Ent *unit_find_by_moby(s32 moby) {
    Ent *unit;

    unit = ((Ent *)&net_units);
    do {
        if (unit->active == 1 && unit->id == moby) {
            return unit;
        }
        unit++;
    } while ((s32)unit < (s32)&((Ent *)&net_units)[50]);
    return 0;
}
/* localdecomp:end func_L39_0066C238 */

/* localdecomp:start func_L39_0066C280 */
extern int net_client_index[];
/* Fills a network message header at p: this console's index, the type, UID, time and class.
   Returns the header size 0x18, or -1 when p is 0. */
int net_msg_header(int type, int uid, int time, int class_id, struct MsgRecord *msg)
{
    struct NetMsgHeaderBody *body;
    if (msg == 0) {
        return -1;
    }
    body = &msg->unk_08;
    msg->unk_04 = net_client_index[0];
    msg->unk_08 = type;
    body->second = uid;
    body->class_id = class_id;
    body->time = time;
    return 0x18;
}
/* localdecomp:end func_L39_0066C280 */

/* localdecomp:start func_L39_0066C2B8 */
typedef struct NetOutMessage {
    u8 pad[128];
    struct NetOutMessage *prev;
    struct NetOutMessage *next;
} NetOutMessage;

extern NetOutMessage *net_out_free_list;
extern NetOutMessage *net_out_pending_list;
extern NetOutMessage *net_out_pending_list_b;

/* Moves a node from the free list of outgoing messages to the pending list and returns it; 0
   when only the last free node is left. */
NetOutMessage *net_msg_alloc(void) {
    NetOutMessage *node = net_out_free_list;
    NetOutMessage *pending_head;
    if (node != 0 && node->next != 0) {
        net_out_free_list = node->next;
        pending_head = net_out_pending_list;
        node->next->prev = 0;
        node->prev = 0;
        node->next = pending_head;
        if (pending_head != 0) {
            pending_head->prev = node;
        }
        net_out_pending_list_b = node;
        return node;
    }
    return 0;
}
/* localdecomp:end func_L39_0066C2B8 */

/* localdecomp:start func_L39_0066C310 */
/* Unlinks an outgoing message node from the pending list, puts it at the head of the free list
   and returns the node that followed it. */
NetOutMessage *net_msg_free(NetOutMessage *node) {
    NetOutMessage *next = node->next;
    NetOutMessage *h;
    if (node->prev != 0) {
        node->prev->next = next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (net_out_pending_list == node) {
        net_out_pending_list_b = node->next;
    }
    h = net_out_free_list;
    h->prev = node;
    node->next = h;
    node->prev = 0;
    net_out_free_list = node;
    return next;
}
/* localdecomp:end func_L39_0066C310 */

/* localdecomp:start func_L39_0066C370 */
typedef struct NetInMessage {
    u8 pad[128];
    struct NetInMessage *prev;
    struct NetInMessage *next;
} NetInMessage;

extern NetInMessage *net_in_free_list;

/* Takes a node from the free list of received messages and puts it at the head of the given
   list; 0 when only the last free node is left. */
NetInMessage *net_msg_recv_alloc(NetInMessage **list) {
    NetInMessage *node = net_in_free_list;
    if (node != 0 && node->next != 0) {
        net_in_free_list = node->next;
        node->next->prev = 0;
        node->prev = 0;
        node->next = *list;
        if (*list != 0) {
            (*list)->prev = node;
        }
        *list = node;
        return node;
    }
    return 0;
}
/* localdecomp:end func_L39_0066C370 */

/* localdecomp:start func_L39_0066C3C8 */
/* Unlinks a received message node from its list, returns it to the free list and returns the
   node that followed it. */
NetInMessage *net_msg_recv_free(NetInMessage *node, NetInMessage **list)
{
    NetInMessage *next = node->next;

    if (node->prev != 0) {
        node->prev->next = next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (*list == node) {
        *list = node->next;
    }
    net_in_free_list->prev = node;
    node->next = net_in_free_list;
    node->prev = 0;
    net_in_free_list = node;
    return next;
}
/* localdecomp:end func_L39_0066C3C8 */

/* localdecomp:start func_L39_0066C420 */
/* Does nothing. */
void func_L39_0066C420(void) {

}
/* localdecomp:end func_L39_0066C420 */

/* localdecomp:start func_L39_0066C428 */
extern NetUnitClassRow net_unit_class_rows[];

/* Returns the row of the 10-entry class table with the given class ID, or -1. */
s32 net_class_find(s32 class_id) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (net_unit_class_rows[i].id == class_id) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0066C428 */
