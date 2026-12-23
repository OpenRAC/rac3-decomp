#include "common.h"

/* localdecomp:start func_L39_0066C038 */
typedef struct {
    s32 a;
    s32 b;
    s32 c[10];
} S_0066C038;

extern S_0066C038 D_L39_0033B990[40];
extern void *func_L39_0066C1F0_0066C038(s32 id);

/* Returns the index of a free unit group: an empty one, or one whose first member is no longer
   an active unit (which is then cleared). -1 when all 40 are in use. */
s32 func_L39_0066C038(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 40; i++) {
        if (D_L39_0033B990[i].a == 0) {
            return i;
        }
        j = -1;
        while (++j < D_L39_0033B990[i].b && func_L39_0066C1F0_0066C038(D_L39_0033B990[i].c[j]) == 0) {
            D_L39_0033B990[i].a = 0;
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0066C038 */

/* localdecomp:start func_L39_0066C110 */
extern s32 D_L39_0024CF70;
__asm__(".extern D_L39_0024CF70, 4");
extern s32 D_L39_0024CF70_b;
extern s32 D_L39_0024CF64;
struct Node00669A68;
extern u8 *func_L39_0066C1F0_0066C110(s32 id);
extern struct Node00669A68 *func_L39_0066C370(struct Node00669A68 **head);
extern void func_L39_0066C650(void *p);
extern void func_L39_0066BB58(s32 id);
extern void func_11D380(void *, void *, s32);

/* Takes in one network message: an ownership change is applied at once, otherwise it is copied
   onto the unit's queue, or onto the global pending list for create and group messages. A
   destroy for an unknown UID cancels its pending create. Returns the message size. */
s32 func_L39_0066C110(s32 a0, s32 a1, s32 a2, s32 *msg) {
    s32 *q;
    u8 *unit;
    void *copy;
    s32 uid;

    q = msg + 2;
    uid = q[1];
    D_L39_0024CF70 = D_L39_0024CF70_b + 1;
    unit = func_L39_0066C1F0_0066C110(uid);
    copy = 0;
    if (q[0] == 6) {
        func_L39_0066C650(msg);
        return msg[0];
    }
    if (unit != 0) {
        copy = func_L39_0066C370((struct Node00669A68 **)(unit + 0x38));
    } else if (q[0] == 0 || q[0] == 3) {
        copy = func_L39_0066C370((struct Node00669A68 **)&D_L39_0024CF64);
    }
    if (copy != 0) {
        func_11D380(copy, msg, msg[0]);
    } else if (q[0] == 2 && unit == 0) {
        func_L39_0066BB58(q[1]);
    }
    return msg[0];
}
/* localdecomp:end func_L39_0066C110 */

/* localdecomp:start func_L39_0066C1F0 */
typedef struct {
    u8 pad[0];
    s32 id;
    u8 pad2[45];
    u8 active;
    u8 pad3[18];
} Ent_006698E8;

extern Ent_006698E8 D_L39_0033ABA0[50];

/* Returns the active entry of the 50-unit table whose UID is id, or 0. */
Ent_006698E8 *func_L39_0066C1F0(s32 uid) {
    Ent_006698E8 *unit;

    unit = D_L39_0033ABA0;
    do {
        if (unit->active == 1 && unit->id == uid) {
            return unit;
        }
        unit++;
    } while ((s32)unit < (s32)&D_L39_0033ABA0[50]);
    return 0;
}
/* localdecomp:end func_L39_0066C1F0 */

/* localdecomp:start func_L39_0066C238 */
extern Ent_006698E8 D_L39_0033ABA0[50];
typedef struct {
    u8 pad[28];
    s32 id;
    u8 pad2[17];
    u8 active;
    u8 pad3[18];
} Ent_00669930;


/* Returns the active entry of the unit table whose moby is the given one, or 0. */
Ent_00669930 *func_L39_0066C238(s32 moby) {
    Ent_00669930 *unit;

    unit = ((Ent_00669930 *)&D_L39_0033ABA0);
    do {
        if (unit->active == 1 && unit->id == moby) {
            return unit;
        }
        unit++;
    } while ((s32)unit < (s32)&((Ent_00669930 *)&D_L39_0033ABA0)[50]);
    return 0;
}
/* localdecomp:end func_L39_0066C238 */

/* localdecomp:start func_L39_0066C280 */
extern int D_001A5CD8[];
/* Fills a network message header at p: this console's index, the type, UID, time and class.
   Returns the header size 0x18, or -1 when p is 0. */
int func_L39_0066C280(int type, int uid, int time, int class_id, int *msg)
{
    int *body;
    if (msg == 0) {
        return -1;
    }
    body = msg + 2;
    msg[1] = D_001A5CD8[0];
    msg[2] = type;
    body[1] = uid;
    body[3] = class_id;
    body[2] = time;
    return 0x18;
}
/* localdecomp:end func_L39_0066C280 */

/* localdecomp:start func_L39_0066C2B8 */
typedef struct Node006699B0 {
    u8 pad[128];
    struct Node006699B0 *prev;
    struct Node006699B0 *next;
} Node006699B0;

extern Node006699B0 *D_L39_0024CF68;
extern Node006699B0 *D_L39_0024CF6C;
extern Node006699B0 *D_L39_0024CF6C_b;

/* Moves a node from the free list of outgoing messages to the pending list and returns it; 0
   when only the last free node is left. */
Node006699B0 *func_L39_0066C2B8(void) {
    Node006699B0 *node = D_L39_0024CF68;
    Node006699B0 *pending_head;
    if (node != 0 && node->next != 0) {
        D_L39_0024CF68 = node->next;
        pending_head = D_L39_0024CF6C;
        node->next->prev = 0;
        node->prev = 0;
        node->next = pending_head;
        if (pending_head != 0) {
            pending_head->prev = node;
        }
        D_L39_0024CF6C_b = node;
        return node;
    }
    return 0;
}
/* localdecomp:end func_L39_0066C2B8 */

/* localdecomp:start func_L39_0066C310 */
/* Unlinks an outgoing message node from the pending list, puts it at the head of the free list
   and returns the node that followed it. */
Node006699B0 *func_L39_0066C310(Node006699B0 *node) {
    Node006699B0 *next = node->next;
    Node006699B0 *h;
    if (node->prev != 0) {
        node->prev->next = next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (D_L39_0024CF6C == node) {
        D_L39_0024CF6C_b = node->next;
    }
    h = D_L39_0024CF68;
    h->prev = node;
    node->next = h;
    node->prev = 0;
    D_L39_0024CF68 = node;
    return next;
}
/* localdecomp:end func_L39_0066C310 */

/* localdecomp:start func_L39_0066C370 */
typedef struct Node00669A68 {
    u8 pad[128];
    struct Node00669A68 *prev;
    struct Node00669A68 *next;
} Node00669A68;

extern Node00669A68 *D_L39_0024CF60;

/* Takes a node from the free list of received messages and puts it at the head of the given
   list; 0 when only the last free node is left. */
Node00669A68 *func_L39_0066C370(Node00669A68 **list) {
    Node00669A68 *node = D_L39_0024CF60;
    if (node != 0 && node->next != 0) {
        D_L39_0024CF60 = node->next;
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
Node00669A68 *func_L39_0066C3C8(Node00669A68 *node, Node00669A68 **list)
{
    Node00669A68 *next = node->next;

    if (node->prev != 0) {
        node->prev->next = next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (*list == node) {
        *list = node->next;
    }
    D_L39_0024CF60->prev = node;
    node->next = D_L39_0024CF60;
    node->prev = 0;
    D_L39_0024CF60 = node;
    return next;
}
/* localdecomp:end func_L39_0066C3C8 */

/* localdecomp:start func_L39_0066C420 */
/* Does nothing. */
void func_L39_0066C420(void) {

}
/* localdecomp:end func_L39_0066C420 */

/* localdecomp:start func_L39_0066C428 */
typedef struct { s32 id; u8 pad[12]; } S_00669B20;
extern S_00669B20 D_L39_0033B8F0[];

/* Returns the row of the 10-entry class table with the given class ID, or -1. */
s32 func_L39_0066C428(s32 class_id) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (D_L39_0033B8F0[i].id == class_id) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0066C428 */
