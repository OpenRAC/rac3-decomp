#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00129700();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00129E18 */
extern s32 func_00129218(s32, s32, s32, s32, s32, s32);
typedef struct { u8 pad[0x10]; u32 x10; s32 x14; s32 x18; } S_122258;
typedef struct {
    void *pkt;
    s32 rpc_id;
    s32 sema;
    u8 pad[0x8];
    s32 buff;
    s32 gp;
    void *end_func;
    void *end_param;
    s32 server;
} Cd_122810;

typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 rpc_id;
    void *client;
    s32 fno;
    s32 ssize;
    s32 recv;
    s32 rsize;
    s32 rmode;
    s32 server;
} Pkt_122810;

typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_122810;

extern u8 D_001C5280[];
extern char D_001B42C8[];
extern Pkt_122810 *func_00129658(void *);
extern void func_001293E0(void *, s32);
extern s32 func_00126260_00129E18(Sema_122810 *);
extern s32 func_00126270(s32);
extern void func_001262A0(s32);

s32 func_00129E18(Cd_122810 *cd, s32 fno, s32 mode, void *send, s32 ssize, void *recv, s32 rsize,
                  void *end_func, void *end_param) {
    Pkt_122810 *pkt;
    Sema_122810 sp;

    pkt = func_00129658(D_001C5280);
    if (pkt == 0) {
        return -1;
    }
    cd->end_param = end_param;
    cd->rpc_id = pkt->rpc_id;
    cd->pkt = pkt;
    cd->end_func = end_func;
    cd->gp = (s32)CpuGetGp();
    pkt->fno = fno;
    pkt->ssize = ssize;
    pkt->recv = (s32)recv;
    pkt->rsize = rsize;
    pkt->paddr = pkt;
    pkt->client = cd;
    pkt->server = cd->server;
    if (!(mode & 2)) {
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
    }
    if (mode & 1) {
        if (end_func == 0) {
            pkt->rmode = 0;
        } else {
            pkt->rmode = 1;
        }
        cd->sema = -1;
        if (func_00129218(0x8000000A, (s32)pkt, 0x40, (s32)send, cd->buff, ssize) != 0) {
            return 0;
        }
        func_00129700((S_122258 *)pkt);
        return -2;
    }
    sp.init_count = 0;
    sp.option = 1;
    sp.name = D_001B42C8;
    cd->sema = func_00126260_00129E18(&sp);
    if (cd->sema < 0) {
        func_00129700((S_122258 *)pkt);
        return -3;
    }
    pkt->rmode = 1;
    if (func_00129218(0x8000000A, (s32)pkt, 0x40, (s32)send, cd->buff, ssize) == 0) {
        func_00126270(cd->sema);
        func_00129700((S_122258 *)pkt);
        return -2;
    }
    func_001262A0(cd->sema);
    func_00126270(cd->sema);
    return 0;
}
/* localdecomp:end func_00129E18 */
