#include "common.h"

typedef struct S_0066C4D8 {
    u8 pad0[8];
    s32 f8;
    u8 pad1[0x11C];
    s32 f128;
} S_0066C4D8;

typedef struct {
    s32 kind;
    s32 uid;
    s32 time;
    s32 owner;
} Sub_0066C650;
typedef struct {
    s32 pad0;
    s32 pad1;
    Sub_0066C650 s;
} S_0066C650;
typedef struct {
    u8 pad[0x30];
    u8 owned;
    u8 pad2[11];
    s32 owner;
    s32 owner_time;
} Ent_0066C650;

/* localdecomp:start func_L39_0066C4D8 */
extern s32 func_L39_0061CF78(s32);
extern S_0066C4D8 D_001A5CD0;

/* Decides whether this console inherits from the given client: 0 while that client is present,
   else 1 if, going round the 8 client indices after it, this console comes before any other
   present client. */
s32 func_L39_0066C4D8(s32 client) {
    s32 next;
    S_0066C4D8 *net_state;

    if (func_L39_0061CF78(client) != 0) {
        return 0;
    }
    next = client + 1;
    net_state = &D_001A5CD0;
    while (next != client) {
        if (next >= 8) {
            next = 0;
        }
        if (next == net_state->f8) {
            return 1;
        }
        if (func_L39_0061CF78(next) != 0) {
            break;
        }
        next++;
    }
    func_L39_0061CF78(next);
    return 0;
}
/* localdecomp:end func_L39_0066C4D8 */

/* localdecomp:start func_L39_0066C558 */
extern void *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, void *, s32, s32, void *);

/* Queues an ownership message (type 6) saying that this console now owns the unit with the given
   UID. */
void func_L39_0066C558(void *uid) {
    void *msg = func_L39_0066C2B8();
    if (msg != 0) {
        *(s32 *)msg = func_L39_0066C280(6, uid, D_001A5CD0.f128, D_001A5CD0.f8, msg);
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
} Ent_0066C5B0;

extern Ent_0066C5B0 D_L39_0033ABA0[];
extern s32 func_L39_0066C4D8(s32);
extern void func_L39_0066C558(void *);

/* Takes over every active unit whose owner has left and for which this console is the heir, and
   announces it. */
void func_L39_0066C5B0(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        u8 active = D_L39_0033ABA0[i].active;
        if (active == 1 && func_L39_0066C4D8(D_L39_0033ABA0[i].owner) != 0) {
            D_L39_0033ABA0[i].owned = active;
            D_L39_0033ABA0[i].owner = D_001A5CD0.f8;
            func_L39_0066C558((void *)D_L39_0033ABA0[i].f0);
        }
    }
}
/* localdecomp:end func_L39_0066C5B0 */

/* localdecomp:start func_L39_0066C650 */
extern Ent_0066C650 *func_L39_0066C1F0(s32);
extern s32 D_001A5CD8[];

/* Applies an ownership message to its unit: a newer time wins, and at equal time the lower
   client index does. Sets the unit's owned byte when the new owner is this console. */
void func_L39_0066C650(S_0066C650 *msg) {
    Ent_0066C650 *unit;
    Sub_0066C650 *s;
    s32 new_owner;

    s = &msg->s;
    if (s->kind != 6) {
        return;
    }
    new_owner = s->owner;
    unit = func_L39_0066C1F0(s->uid);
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
    if (new_owner == D_001A5CD8[0]) {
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
