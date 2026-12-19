#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct {
    u8 pad[0x30];
    s32 capacity;
} RingRpcClient;
extern s32 func_00192AA0(RingRpcClient *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);
extern s32 func_00192790();
extern void func_00192668();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00192668 */
#include "cpu.h"

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[8];
    s32 f14;
    void *gp;
    void (*fn)(void *);
    void *arg;
    s32 f24;
    s32 sema;
    s32 f2C;
} RingClient_00192668;

typedef struct {
    u8 pad0[0x1C];
    RingClient_00192668 *client;
    u32 cmd;
    s32 f24;
    s32 f28;
} RingPacket_00192668;

extern void func_00126290(s32);
extern void func_00192648(s32);

void func_00192668(RingPacket_00192668 *pkt) {
    RingClient_00192668 *c;
    RingClient_00192668 *d;

    switch (pkt->cmd) {
    case 0x8000001A:
        c = pkt->client;
        if (c->fn != 0) {
            void *gp = CpuSwapGp(c->gp);
            c->fn(c->arg);
            CpuSwapGp(gp);
        }
        func_00126290(c->sema);
        break;
    case 0x80000019:
        c = pkt->client;
        c->f24 = pkt->f24;
        c->f14 = pkt->f28;
        func_00126290(c->sema);
        break;
    case 0x8000001C:
        break;
    case 0x8000001D:
        c = pkt->client;
        c->f2C = pkt->f24;
        func_00126290(c->sema);
        break;
    }
    d = pkt->client;
    if (d->f8 >= 0) {
        func_00126290(d->f8);
    }
    func_00192648(d->f0);
    d->f0 = 0;
}
/* localdecomp:end func_00192668 */
LINKER_REMNANT("asm/mp_core/remnants", func_00192788);
/* localdecomp:start func_00192790 */
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    void *option;
} SemaParam_00192790;

typedef struct {
    u8 pad0[0x14];
    void *x14;
    s32 x18;
    void *x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
} Entry_00192790;

typedef struct {
    Entry_00192790 *volatile e;
    volatile s32 id;
    volatile s32 sema2;
    u8 padC[4];
    s32 f10;
    u8 pad14[0x10];
    volatile s32 f24;
    volatile s32 sema;
    u8 pad2C[4];
    s32 f30;
    s32 f34;
    s32 f38;
} Client_00192790;

extern char D_001C28E0[];
extern char D_001C2908[];
extern char D_001C2918[];
extern u8 D_001EA580[];
extern void func_00128BF0(const char *, ...);
extern s32 func_00126260(void *);
extern s32 func_001262A0(s32);
extern s32 func_00126270(s32);
extern Entry_00192790 *func_001925A0(void *);
extern void func_00192648(s32);
extern s32 func_00129218(s32, s32, s32, s32, s32, s32);

s32 func_00192790(Client_00192790 *c, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    SemaParam_00192790 sp;
    Entry_00192790 *e;
    s32 sema2;

    if (a2 != 0) {
        func_00128BF0(D_001C28E0);
        return -1;
    }
    sp.init_count = 1;
    sp.option = D_001C2908;
    sp.max_count = 1;
    c->sema = func_00126260(&sp);
    if (c->sema < 0) {
        return -3;
    }
    func_001262A0(c->sema);
    c->f10 = a1;
    c->f24 = 0;
    c->f30 = a3;
    c->f34 = a4;
    c->f38 = a5;
    e = func_001925A0(D_001EA580);
    if (e == 0) {
        func_00126270(c->sema);
        return -1;
    }
    c->e = e;
    c->id = e->x18;
    e->x20 = a1;
    e->x24 = a3;
    e->x28 = a4;
    e->x2C = a5;
    e->x14 = e;
    e->x1C = (void *)c;
    sp.max_count = 1;
    sp.option = D_001C2918;
    sp.init_count = 0;
    c->sema2 = func_00126260(&sp);
    sema2 = c->sema2;
    if (sema2 < 0) {
        func_00192648((s32)e);
        func_00126270(c->sema);
        return -3;
    }
    if (func_00129218(0x80000019, (s32)e, 0x40, 0, 0, 0) == 0) {
        func_00192648((s32)e);
        func_00126270(sema2);
        func_00126270(c->sema);
        return -2;
    }
    func_001262A0(sema2);
    func_00126270(sema2);
    if (c->f24 == 0) {
        func_00126270(c->sema);
    }
    return 0;
}
/* localdecomp:end func_00192790 */
/* localdecomp:start func_00192960 */
typedef struct {
    u8 pad0[0x14];
    s32 x14;
    volatile s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
} Entry_00192960;

typedef struct {
    void *e;
    s32 id;
    volatile s32 sema2;
    u8 padC[4];
    s32 f10;
    u8 pad14[0x10];
    s32 f24;
    s32 sema;
    volatile s32 result;
} Client_00192960;

typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
} SemaParam_00192960;

extern char D_001C2928[];

/* Second bind of a client opened by func_00192790: a new entry and semaphore for call 0x1D. */
s32 func_00192960(Client_00192960 *c, s32 mode) {
    SemaParam_00192960 sp;
    Entry_00192960 *e;
    s32 sema2;

    if (mode != 0) {
        func_00128BF0(D_001C28E0);
        return -1;
    }
    /* a volatile read here (the load stays out of the call's delay slot), a plain one below */
    func_001262A0(*(volatile s32 *)&c->sema);
    e = (Entry_00192960 *)func_001925A0(D_001EA580);
    if (e == 0) {
        return -1;
    }
    c->e = e;
    c->id = e->x18;
    e->x14 = (s32)e;
    e->x20 = c->f10;
    e->x1C = (s32)c;
    e->x24 = c->f24;
    sp.option = (u32)D_001C2928;
    sp.init_count = 0;
    sp.max_count = 1;
    c->sema2 = func_00126260(&sp);
    sema2 = c->sema2;
    if (sema2 < 0) {
        func_00192648((s32)e);
        return -3;
    }
    if (func_00129218(0x8000001D, (s32)e, 0x40, 0, 0, 0) == 0) {
        func_00192648((s32)e);
        func_00126270(sema2);
        return -2;
    }
    func_001262A0(sema2);
    func_00126270(sema2);
    if (c->result == 1) {
        func_00126270(c->sema);
    }
    return c->result;
}
/* localdecomp:end func_00192960 */
/* localdecomp:start func_00192AA0 */
typedef struct {
    s32 e;
    s32 id;
    s32 sema2;
    u8 padC[8];
    s32 dest;
    s32 gp;
    s32 end;
    void *end_param;
    s32 f24;
    s32 sema;
} Client_00192AA0;

typedef struct {
    u8 pad0[0x14];
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
} Call_00192AA0;

extern char D_001C2938[];
extern char D_001C2970[];
extern char D_001C2980[];
extern char D_001C29B8[];
extern void func_001293E0(void *, s32);

s32 func_00192AA0(RingRpcClient *client, s32 rpc, s32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                  void (*end)(void *), void *end_param) {
    Client_00192AA0 *c = (Client_00192AA0 *)client;
    SemaParam_00192790 sp;
    Call_00192AA0 *e;
    s32 sema;

    if (mode != 0) {
        func_00128BF0(D_001C28E0);
        return -1;
    }
    func_001262A0(c->sema);
    if ((u32)send & 0x3F) {
        func_00128BF0(D_001C2938, D_001C2970, send);
        return -1;
    }
    if ((u32)recv & 0x3F) {
        func_00128BF0(D_001C2980, D_001C2970, recv);
        return -1;
    }
    e = (Call_00192AA0 *)func_001925A0(D_001EA580);
    if (e == 0) {
        return -1;
    }
    c->end_param = end_param;
    c->id = e->x18;
    c->e = (s32)e;
    c->end = (s32)end;
    c->gp = (s32)CpuGetGp();
    e->x20 = rpc;
    e->x14 = (s32)e;
    e->x24 = ssize;
    e->x28 = (s32)recv;
    e->x2C = rsize;
    e->x1C = (s32)c;
    e->x34 = c->f24;
    if (send == recv) {
        func_001293E0(send, ssize < rsize ? rsize : ssize);
    } else {
        if (ssize > 0) {
            func_001293E0(send, ssize);
        }
        if (rsize > 0) {
            func_001293E0(recv, rsize);
        }
    }
    if (mode & 1) {
        if (end == 0) {
            e->x30 = 0;
        } else {
            e->x30 = 1;
        }
        c->sema2 = -1;
        if (func_00129218(0x8000001A, (s32)e, 0x40, (s32)send, c->dest, ssize) == 0) {
            func_00192648((s32)e);
            return -2;
        }
        return 0;
    }
    sp.init_count = 0;
    sp.option = D_001C29B8;
    sp.max_count = 1;
    sema = func_00126260(&sp);
    c->sema2 = sema;
    if (sema < 0) {
        func_00192648((s32)e);
        return -3;
    }
    e->x30 = 1;
    if (func_00129218(0x8000001A, (s32)e, 0x40, (s32)send, c->dest, ssize) == 0) {
        func_00192648((s32)e);
        func_00126270(sema);
        return -2;
    }
    func_001262A0(sema);
    func_00126270(sema);
    return 0;
}
/* localdecomp:end func_00192AA0 */
TEXT_PADDING(2);
ASM_FUNC("asm/mp_core/handwritten", func_00192D18);
