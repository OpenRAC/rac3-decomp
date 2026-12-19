#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00129700();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00129B68 */
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; u8 pad2[8]; s32 x24; } S_122278;
extern s32 func_00129258(s32, s32, s32, s32, s32, s32);
s32 func_00129258(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
typedef struct U_1224D0 { s32 x0; u8 pad[0x34]; struct U_1224D0 *x38; } U_1224D0;
typedef struct T_1224D0 { u8 pad[8]; U_1224D0 *x8; u8 pad2[8]; struct T_1224D0 *x14; } T_1224D0;
typedef struct { u8 pad[0x28]; T_1224D0 *x28; } S_1224D0;
/* libkernl: SIF RPC bind request handler (answers with the service found); 2.9-ee-991111 */
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; } R_122560;
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; s32 x24; s32 x28; } K_122560;

extern void func_0012E3E8_00129B68(s32, void *, void *);
extern s32 func_00129720(S_122278 *);
extern U_1224D0 *func_00129AD8(s32, S_1224D0 *);
extern s32 func_00129B28(s32, s32, s32, s32);

void func_00129B68(R_122560 *req, void *data) {
    K_122560 *k;
    U_1224D0 *srv;

    k = (K_122560 *)func_00129720((S_122278 *)data);
    {
        s32 b = req->x14;
        s32 a = req->x1C;
        k->x1C = a;
        k->x14 = b;
    }
    k->x20 = 0x80000009;
    srv = func_00129AD8(req->x20, (S_1224D0 *)data);
    if (srv == 0) {
        k->x24 = 0;
        k->x28 = 0;
    } else {
        k->x24 = (s32)srv;
        k->x28 = *(s32 *)((u8 *)srv + 8);
    }
    if (func_00129258(0x80000008, (s32)k, 0x40, 0, 0, 0) == 0) {
        func_0012E3E8_00129B68(0x800, func_00129B28, k);
    }
}
/* localdecomp:end func_00129B68 */

/* localdecomp:start func_00129C38 */
extern s32 func_00129218(s32, s32, s32, s32, s32, s32);
typedef struct { u8 pad[0x10]; u32 x10; s32 x14; s32 x18; } S_122258;
typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    s32 xC;
    s32 x10;
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} Cd_122630;

typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 rpc_id;
    void *client;
    s32 rno;
} Pkt_122630;

typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_122630;

extern u8 D_001C5280[];
extern char D_001B42B8[];
extern Pkt_122630 *func_00129658_00129C38(void *);
extern s32 func_00126260_00129C38(Sema_122630 *);
extern s32 func_00126270(s32);
extern void func_001262A0(s32);

s32 func_00129C38(Cd_122630 *cd, s32 rno, s32 mode) {
    Pkt_122630 *pkt;
    Sema_122630 sp;

    cd->x10 = 0;
    cd->server = 0;
    pkt = func_00129658_00129C38(D_001C5280);
    if (pkt == 0) {
        return -1;
    }
    cd->pkt = pkt;
    cd->rpc_id = pkt->rpc_id;
    pkt->rno = rno;
    pkt->paddr = pkt;
    pkt->client = cd;
    if (!(mode & 1)) {
        sp.option = 1;
        sp.name = D_001B42B8;
        sp.init_count = 0;
        cd->sema = func_00126260_00129C38(&sp);
        if (cd->sema < 0) {
            func_00129700((S_122258 *)pkt);
            return -3;
        }
        if (func_00129218(0x80000009, (s32)pkt, 0x40, 0, 0, 0) == 0) {
            func_00129700((S_122258 *)pkt);
            func_00126270(cd->sema);
            return -2;
        }
        func_001262A0(cd->sema);
        func_00126270(cd->sema);
        return 0;
    }
    cd->sema = -1;
    if (func_00129218(0x80000009, (s32)pkt, 0x40, 0, 0, 0) == 0) {
        func_00129700((S_122258 *)pkt);
        return -2;
    }
    return 0;
}
/* localdecomp:end func_00129C38 */
