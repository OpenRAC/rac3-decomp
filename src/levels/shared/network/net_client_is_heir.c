#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct NetHeirState {
    u8 pad0[8];
    s32 f8;
    u8 pad1[0x11C];
    s32 f128;
} NetHeirState;

typedef struct {
    s32 kind;
    s32 uid;
    s32 time;
    s32 owner;
} UnitOwnershipBody;
typedef struct {
    s32 pad0;
    s32 pad1;
    UnitOwnershipBody s;
} UnitOwnershipMsg;
typedef struct {
    u8 pad[0x30];
    u8 owned;
    u8 pad2[11];
    s32 owner;
    s32 owner_time;
} NetOwnedUnit;

/* localdecomp:start func_L39_0066C4D8 */
extern s32 mp_client_present(s32);
extern NetHeirState mp_network_state;

/* Decides whether this console inherits from the given client: 0 while that client is present,
   else 1 if, going round the 8 client indices after it, this console comes before any other
   present client. */
s32 net_client_is_heir(s32 client) {
    s32 next;
    NetHeirState *net_state;

    if (mp_client_present(client) != 0) {
        return 0;
    }
    next = client + 1;
    net_state = &mp_network_state;
    while (next != client) {
        if (next >= 8) {
            next = 0;
        }
        if (next == net_state->f8) {
            return 1;
        }
        if (mp_client_present(next) != 0) {
            break;
        }
        next++;
    }
    mp_client_present(next);
    return 0;
}
/* localdecomp:end func_L39_0066C4D8 */

/* localdecomp:start func_L39_0066C558 */
extern void *net_msg_alloc(void);
extern s32 net_msg_header(s32, void *, s32, s32, void *);

/* Queues an ownership message (type 6) saying that this console now owns the unit with the given
   UID. */
void unit_send_ownership(void *uid) {
    void *msg = net_msg_alloc();
    if (msg != 0) {
        *(s32 *)msg = net_msg_header(6, uid, mp_network_state.f128, mp_network_state.f8, msg);
    }
}
/* localdecomp:end func_L39_0066C558 */

/* localdecomp:start func_L39_0066C5B0 */
typedef struct {
    s32 f0;
    u8 pad4[0x2C];
    u8 owned;
    u8 active;
    u8 pad32[10];
    s32 owner;
    s32 f40;
} NetHeirUnit;

extern NetHeirUnit net_units[];
extern s32 net_client_is_heir(s32);
extern void unit_send_ownership(void *);

/* Takes over every active unit whose owner has left and for which this console is the heir, and
   announces it. */
void unit_adopt_orphans(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        u8 active = net_units[i].active;
        if (active == 1 && net_client_is_heir(net_units[i].owner) != 0) {
            net_units[i].owned = active;
            net_units[i].owner = mp_network_state.f8;
            unit_send_ownership((void *)net_units[i].f0);
        }
    }
}
/* localdecomp:end func_L39_0066C5B0 */

/* localdecomp:start func_L39_0066C650 */
extern NetOwnedUnit *guber_find_unit(s32);
extern s32 net_client_index[];

/* Applies an ownership message to its unit: a newer time wins, and at equal time the lower
   client index does. Sets the unit's owned byte when the new owner is this console. */
void unit_apply_ownership(UnitOwnershipMsg *msg) {
    NetOwnedUnit *unit;
    UnitOwnershipBody *s;
    s32 new_owner;

    s = &msg->s;
    if (s->kind != 6) {
        return;
    }
    new_owner = s->owner;
    unit = guber_find_unit(s->uid);
    if (unit == 0) {
        return;
    }
    if (unit->owner_time < s->time) {
        unit->owner = new_owner;
    } else {
        if (unit->owner_time != s->time) {
            return;
        }
        if (unit->owner == new_owner) {
            return;
        }
        if (unit->owner < new_owner) {
            return;
        }
        unit->owner = new_owner;
    }
    if (new_owner == net_client_index[0]) {
        unit->owned = 1;
    }
    unit->owner_time = s->time;
}
/* localdecomp:end func_L39_0066C650 */

/* localdecomp:start func_L39_0066C6F0 */
/* Does nothing. */
void func_L39_0066C6F0(void) {

}
/* localdecomp:end func_L39_0066C6F0 */

/* localdecomp:start func_L39_0066C6F8 */
/* Does nothing. */
void func_L39_0066C6F8(void) {

}
/* localdecomp:end func_L39_0066C6F8 */

/* localdecomp:start func_L39_0066C700 */
/* Returns the word at +0x40 of the object. */
s32 func_L39_0066C700(void *obj) {
    return (*(s32 *)((u8 *)obj + 0x40));
}
/* localdecomp:end func_L39_0066C700 */
