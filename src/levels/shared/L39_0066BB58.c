#include "common.h"

/* localdecomp:start func_L39_0066BB58 */
typedef struct N_0066BB58 N_0066BB58;
struct N_0066BB58 {
    s32 pad0[2];
    s32 f8;
    s32 fC;
    u8 pad10[0x74];
    N_0066BB58 *f84;
};
extern N_0066BB58 *D_L39_0024CF64;
extern void *func_L39_0066C3C8(N_0066BB58 *, N_0066BB58 **);
/* Drops the pending create message (type 0) for the given UID from the received list, if there
   is one. */
void func_L39_0066BB58(s32 uid) {
    N_0066BB58 *msg = D_L39_0024CF64;
    while (msg != 0) {
        s32 *q = &msg->f8;
        if (*q == 0 && q[1] == uid) {
            func_L39_0066C3C8(msg, &D_L39_0024CF64);
            return;
        }
        msg = msg->f84;
    }
}
/* localdecomp:end func_L39_0066BB58 */

/* localdecomp:start func_L39_0066BBB8 */
typedef struct N_0066BBB8 {
    s32 w0;
    s32 w4;
    s32 type;
    s32 wC;
    s32 time;
    s32 n;
    s32 data[(0x84 - 0x18) / 4];
    struct N_0066BBB8 *next;
} N_0066BBB8;
typedef struct { s32 id; s32 a; s32 data[10]; } E_0066BBB8;
typedef struct { s32 id; s32 w4; s32 w8; s32 (*fn)(s32, s32, N_0066BBB8 *); } H_0066BBB8;
typedef struct { u8 pad[0x128]; s32 w128; } G_0066BBB8;
extern E_0066BBB8 D_L39_0033B990[];
extern H_0066BBB8 D_L39_0033B8F0[];
extern G_0066BBB8 D_001A5CD0;
extern struct N_0066BB58 *D_L39_0024CF64;
extern void *func_L39_0066C3C8(struct N_0066BB58 *, struct N_0066BB58 **);
extern s32 func_L39_0066C428(s32);
extern s32 func_L39_0066C038(void);
/* Processes the received messages that are due: a create message (type 0) goes to its class's
   create callback and a type-3 message fills a unit group with its list of UIDs; handled
   messages are freed. */
void func_L39_0066BBB8(void) {
    N_0066BBB8 *msg;
    s32 *q;
    s32 *src;
    s32 i;
    s32 j;
    s32 class_row;
    for (msg = (N_0066BBB8 *)D_L39_0024CF64; msg != 0; ) {
        q = &msg->type;
        switch (msg->type) {
        default:
            msg = msg->next;
            continue;
        case 0:
            if (q[2] > D_001A5CD0.w128) {
                msg = msg->next;
                continue;
            }
            class_row = func_L39_0066C428(q[3]);
            if (class_row < 0) {
                continue;
            }
            (*D_L39_0033B8F0[class_row].fn)(q[1], q[3], msg);
            break;
        case 3:
            if (q[2] > D_001A5CD0.w128) {
                msg = msg->next;
                continue;
            }
            for (i = 0; i < 40; i++) {
                if (D_L39_0033B990[i].id == 0) {
                    break;
                }
            }
            if (i == 40) {
                i = func_L39_0066C038();
                if (i == -1) {
                    return;
                }
            }
            src = &q[4];
            D_L39_0033B990[i].id = q[1];
            D_L39_0033B990[i].a = q[3];
            for (j = 0; j < q[3]; j++) {
                D_L39_0033B990[i].data[j] = *src++;
            }
            break;
        }
        msg = ((N_0066BBB8 *(*)(N_0066BBB8 *, void *))func_L39_0066C3C8)(msg, &D_L39_0024CF64);
    }
}
/* localdecomp:end func_L39_0066BBB8 */

/* localdecomp:start func_L39_0066BD80 */
extern u8 D_1A5CD0[];
extern s32 *D_L39_0024CF6C;
extern s32 *D_L39_0024CF6C_b;
extern s32 func_14AD08();
extern s32 func_L39_0066C110(s32, s32, s32, s32 *);
extern s32 *func_L39_0066C310(s32 *);

/* Sends up to n queued outgoing messages to the other consoles, handles each locally as well,
   and frees it. */
void func_L39_0066BD80(s32 max_count) {
    u8 *net_state;
    s32 *msg;
    s32 i;

    msg = D_L39_0024CF6C;
    i = 0;
    if (msg != 0) {
        net_state = D_1A5CD0;
        do {
            if (*(s32 *)(net_state + 0x170) == 0) {
                func_14AD08(net_state[0x7D4] | 0x50, *(s32 *)(net_state + 4), -1, *(s32 *)0x2405C4, msg[0], msg);
            }
            func_L39_0066C110(0, 0, 0, msg);
            i++;
            msg = func_L39_0066C310(msg);
            if (i >= max_count) {
                D_L39_0024CF6C_b = msg;
                break;
            }
        } while (msg != 0);
    }
}
/* localdecomp:end func_L39_0066BD80 */

/* localdecomp:start func_L39_0066BE40 */
typedef struct O_0066BE40 {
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
} O_0066BE40;
typedef struct E_0066BE40 {
    s32 w0;
    u8 p4[0x18];
    O_0066BE40 *obj;
    u8 p20[8];
    void (*f28)(O_0066BE40 *);
    void (*f2C)(void);
    u8 b30;
    u8 b31;
    u8 p32[0x12];
} E_0066BE40;
extern E_0066BE40 D_L39_0033ABA0[50];
extern s32 D_L39_0024CF70;
extern s32 D_L39_0024CF38 __attribute__((section(".sdata")));
extern s32 D_001A5DF8[];
extern s32 D_L39_0024112C;
extern void func_L39_0066C420_0066BE40(void);
extern void func_L39_0066BBB8(void);
extern void func_L39_0066C470(s32);
extern void func_003C6FE0(void *);
extern void func_003C7C38(O_0066BE40 *);

/* Per-frame update of the units: processes received messages, flushes up to five outgoing ones
   every 15 frames, runs each active unit's think (when owned) and update callbacks, and sends
   destroy for units outside 2 to 1021 on any axis. */
void func_L39_0066BE40(void) {
    s32 i;
    O_0066BE40 *moby;

    func_L39_0066C420_0066BE40();
    D_L39_0024CF70 = 0;
    D_L39_0024CF38 = D_001A5DF8[0];
    func_L39_0066BBB8();
    if (D_L39_0024112C % 15 == 0) {
        func_L39_0066BD80(5);
    }
    for (i = 0; i < 50; i++) {
        if (D_L39_0033ABA0[i].b31 == 1 && (moby = D_L39_0033ABA0[i].obj) != 0 && moby->w90 != 0 && moby->w68 != 0) {
            if (D_L39_0033ABA0[i].b30 != 0 && D_L39_0033ABA0[i].f2C != 0) {
                D_L39_0033ABA0[i].f2C();
            }
            if (D_L39_0033ABA0[i].f28 != 0) {
                D_L39_0033ABA0[i].f28(D_L39_0033ABA0[i].obj);
            }
            if ((moby = D_L39_0033ABA0[i].obj) != 0 && moby->hAA == 0x109D) {
                func_003C6FE0(moby);
                func_003C7C38(D_L39_0033ABA0[i].obj);
            }
            if (D_L39_0033ABA0[i].obj->f10 < 2.0f || D_L39_0033ABA0[i].obj->f10 > 1021.0f || D_L39_0033ABA0[i].obj->f14 < 2.0f ||
                D_L39_0033ABA0[i].obj->f14 > 1021.0f || D_L39_0033ABA0[i].obj->f18 < 2.0f || D_L39_0033ABA0[i].obj->f18 > 1021.0f) {
                func_L39_0066C470(D_L39_0033ABA0[i].w0);
            }
        }
    }
    func_L39_0066C420_0066BE40();
}
/* localdecomp:end func_L39_0066BE40 */
