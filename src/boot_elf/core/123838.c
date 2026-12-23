#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 11FA10.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u8 type;
    u8 id;
} Ent_11FA10;
typedef struct {
    s32 x0;
    s32 x4;
    Ent_11FA10 ent[0x200];
} Q_11FA10;
extern s32 D_152800;
extern char D_00150788[];
extern s32 func_0011EE60_0011FA10(s32);
extern void func_0011ED50(s32);
extern void func_0011ECD0(s32);
extern void func_0011ED90(s32);
extern void func_001217E0(const char *, ...);
typedef struct {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u32 attr;
    u32 option;
    u8 pad24[0x30 - 0x24];
} ThreadParam_11FAE8;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_11FAE8;
extern int D_0013DBF0;
extern int D_152800;
extern int D_152808[];
extern u8 D_152400[];
extern u8 D_1DC8B0[];
extern char D_001507B0[];
extern int func_0011EE20();
extern int func_0011EE30();
extern int func_0011EC20();
extern int func_0011FD40();
extern int func_0011ED10();
extern int func_0011ECB0();
extern void func_0011FA10();
typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    s32 pad[8];
} ThreadInfo_11FD40;
extern s32 func_0011F860(void);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 func_0011ED20(s32, ThreadInfo_11FD40 *);
extern s32 func_0011EC40(s32, s32);
extern s32 func_0011F250(s32, s32 *);
extern u8 D_152C10[];
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
extern s32 func_0011F250(s32, s32 *);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; u8 x10[0x10]; } S_120038;
extern S_120038 D_152C40;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_120060;
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } R_1200A0;
typedef struct {
    s32 fd;
    volatile s32 count;
    volatile u32 len;
    volatile s32 xC;
    u8 *ptr;
    u8 *buf;
    R_120060 *ring;
} S_1200E0;
extern char D_001507E0[];
extern char D_00150808[];
extern char D_00150820[];
extern char D_00150838[];
extern void func_00120060_001200E0();
extern void func_001217E0(const char *, ...);
typedef struct {
    s32 sock;
    volatile s32 len;
    s32 pad8;
    volatile s32 busy;
    s8 *pkt;
} St_120278;
extern volatile St_120278 D_152D50;
extern u8 D_152D80[];
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 func_0011FF30(s32, s8);
extern s32 func_0011FF60(s32);
typedef struct {
    int f0;
    volatile int f4;
    u8 *f8;
} Ring_1203F0;
typedef struct {
    u8 pad0[0x18];
    Ring_1203F0 *f18;
} Sio_1203F0;
extern Sio_1203F0 D_152D50_001203F0;
extern void func_001200A0();
extern int D_0013DBF4;
extern char D_153000[];
extern s32 func_00120010();
extern void func_001205B8(s32);
extern void func_00120668(s32);
extern s32 func_00120908_00121718(void *, void *, s32, s32, void *);
extern void func_00121620(void);
extern s32 func_00121678();
extern s32 func_00120908();
extern s32 func_00124920();
extern s32 func_00124970();
extern s32 func_001216A0();
extern s32 func_00120908();
extern s32 func_00124920();
extern s32 func_00124970();
typedef struct { u8 pad[0x10]; s32 x10; s32 x14; } A_121860;
typedef struct { u8 pad[0x1C]; s32 *x1C; } B_121860;
typedef struct { u8 pad[0x10]; s32 x10; } A_121880;
typedef struct { u8 pad[0x8]; s32 x8; } B_121880;
extern s32 D_153300[];
typedef struct {
    void *f0;
    void *f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 *f1C;
} S_1218B8;
typedef struct {
    void (*fn)(void *, void *);
    void *arg;
    s32 pad;
} H_1218B8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    void *f10;
} P_1218B8;
extern s32 D_0013DBF8[];
extern s32 D_153300[];
extern s32 D_153154[];
extern u8 D_153080[];
extern u8 D_153100[];
extern S_1218B8 D_153158;
extern H_1218B8 D_153180[];
extern P_1218B8 D_153140;
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern void func_0011F0A0(s32);
extern void func_0011F200(void);
extern s32 func_0011EB30(s32, void *, s32);
extern s32 func_0011F9A8(s32);
extern u32 func_0011F230();
extern s32 func_0011F220(s32, s32);
extern s32 func_00121D70(s32, s32, s32, s32, s32, s32);
extern void func_00121880();
extern void func_00121860();
extern void func_00121DF0();
extern s32 func_0011F940(s32);
extern s32 func_0011EB50(s32, s32);
extern s32 D_153154[];
extern s32 D_0013DBF8[];
typedef struct { s32 a; s32 b; s32 c; } E_121BE8;
extern E_121BE8 *D_153164[];
extern E_121BE8 *D_15316C[];
typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} Hdr_121C38;
typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} Dma_121C38;
extern void *D_153160;
extern void func_00121F38(void *, s32);
extern s32 func_0011F1F0(Dma_121C38 *, s32);
extern s32 func_0011F1E0(Dma_121C38 *, s32);
extern s32 func_00121C38();
extern s32 func_00121C38();
extern void func_00121B38(void);
extern s32 D_0013DBFC[];
typedef struct { u8 pad[0x10]; u32 x10; s32 x14; s32 x18; } S_122258;
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; u8 pad2[8]; s32 x24; } S_122278;
typedef struct { u8 pad[0x1C]; u8 *x1C; s32 x20; } S_1222A8;
typedef struct { u8 pad[0x24]; s32 x24; s32 x28; s32 x2C; } S_1223B8;
extern s32 func_00121DB0(s32, s32, s32, s32, s32, s32);
typedef struct {
    u8 pad0[0x10];
    u32 f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
} Req_1223F8;
typedef struct {
    u8 pad0[0x14];
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
} Pkt_1223F8;
s32 func_00122278(S_122278 *p);
s32 func_001222A8(S_1222A8 *p, s32 i);
s32 func_00121DB0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void func_00125E48_001223F8();
extern int func_001223B8();
typedef struct U_1224D0 { s32 x0; u8 pad[0x34]; struct U_1224D0 *x38; } U_1224D0;
typedef struct T_1224D0 { u8 pad[8]; U_1224D0 *x8; u8 pad2[8]; struct T_1224D0 *x14; } T_1224D0;
typedef struct { u8 pad[0x28]; T_1224D0 *x28; } S_1224D0;
extern s32 func_00121DB0(s32, s32, s32, s32, s32, s32);
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; } R_122560;
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; s32 x24; s32 x28; } K_122560;
extern void func_00125E48_00122560(s32, void *, void *);
extern s32 func_00122278(S_122278 *);
extern U_1224D0 *func_001224D0(s32, S_1224D0 *);
extern s32 func_00122520(s32, s32, s32, s32);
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
extern u8 D_154B80[];
extern char D_00150A28[];
extern Pkt_122630 *func_001221B0_00122630(void *);
extern s32 func_0011EE20_00122630(Sema_122630 *);
extern s32 func_0011EE30(s32);
extern void func_0011EE60(s32);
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
extern u8 D_154B80[];
extern char D_00150A38[];
extern Pkt_122810 *func_001221B0(void *);
extern void func_00121F38(void *, s32);
extern s32 func_0011EE20_00122810(Sema_122810 *);
extern s32 func_0011EE30(s32);
extern void func_0011EE60(s32);
typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[4]; s32 x18; } T_122A10;
typedef struct { T_122A10 *x0; s32 x4; } S_122A10;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; } S_122A68;
extern s32 D_0013DC90_00122A68[];
extern s32 D_0013DC94_00122A68[];
extern char D_00150A50_00122A68[];
extern char D_00150A60_00122A68[];
extern int func_0011EE20();
extern s32 func_0011FC78(s32);
extern void func_00122A68(void);
extern s32 func_0011EE60_00122C58(s32);
extern s32 func_0011EE40(s32);
extern s32 D_0013DC90;
extern u8 D_156100[];
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; } S_00123080;
extern s32 D_0013DC8C[];
extern u8 D_00150AD8[];
extern s32 func_0011EE20(void *);
extern void func_00123080(void);
extern void func_0011EE60(s32);
extern s32 D_0013DC8C[];
extern u8 D_156328[];
extern u8 D_0013DBE4[];
extern s32 D_0013DC98[];
extern s32 func_0011A01C();
extern s32 func_0011A264(s32, s32, s32);
extern s32 D_0013DC84[];
extern u8 D_156328[];
typedef struct {
    s32 sema;
    void *res;
    s32 x8;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 fd;
} OpenArg_123430;
typedef struct {
    s32 res;
    s32 flags;
} Fd_123430;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_123430;
extern OpenArg_123430 D_154C00;
extern u8 D_156100[];
extern u8 D_156300[];
extern u8 D_155840[];
extern char D_00150AF0[];
extern s32 D_0013DC90;
extern s32 func_001230D8(void);
extern void func_00123160(void);
extern s32 func_00123368(void);
extern void func_00123108(void);
extern Fd_123430 *func_00122AE0(void);
extern s32 func_0011EE20_00123430(Sema_123430 *);
extern s32 func_0011EE30(s32);
extern s32 func_0011EE40(s32);
extern s32 func_0011EE60_00123430(s32);
extern s32 func_00122B68(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F_1236C0;
typedef struct { s32 x0; void *x4; s32 x8; s32 xC; s32 x10; } P_1236C0;
typedef struct { s32 count; s32 max; s32 init; s32 wait; u32 attr; void *option; } Q_1236C0;
extern F_1236C0 *func_00122C58(s32);
extern s32 func_001230D8_001236C0(s32);
extern void func_00123108(void);
extern s32 func_0011EE20_001236C0(Q_1236C0 *);
extern s32 func_0011EE30(s32);
extern s32 func_00122B68();
extern F_1236C0 D_156100_001236C0[];
extern P_1236C0 D_154C00_001236C0;
extern u8 D_156300[];
extern s32 D_155840_001236C0[];
extern char D_00150B08[];

LINKER_REMNANT("asm/boot_elf/remnants", func_00123838);

/* localdecomp:start func_00123840 */
typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    s32 xC;
    void *x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} P_123840;
typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} Q_123840;
extern s32 func_0011EE20_00123840(Q_123840 *);
extern s32 func_001230D8_00123840(s32);
extern P_123840 D_154C00_00123840;
extern s32 D_0013DC00_00123840[];
extern s32 D_0013DC94_00123840[];
extern s32 D_155840_00123840[];
extern char D_00150B38[];

/* Reads up to size bytes from descriptor fd into buf through the file server. If the file was
   opened with flag 0x8000 it returns 0 without waiting; otherwise it returns the server's
   result. Returns -9 if the descriptor is not open and -11 if the request fails. */
s32 func_00123840(s32 fd, void *buf, s32 size) {
    F_1236C0 *file;
    Q_123840 sema_param;
    s32 reply;
    s32 sema;
    s32 accepted;
    s32 flags;
    s32 async;
    s32 i;
    s32 sema_id;
    s32 *slot;
    P_123840 *request = &D_154C00_00123840;

    file = func_00122C58(fd);
    func_001230D8_00123840(2);
    if (D_0013DC84[0] == 0 || file == 0 || (flags = file->x4) == 0) {
        func_00123108();
        return -9;
    }
    request->xC = file->x0;
    request->x1C = file - D_156100_001236C0;
    sema_param.max = 1;
    sema_param.option = D_00150B38;
    request->x10 = buf;
    request->x14 = size;
    sema_param.init = 0;
    sema = func_0011EE20_00123840(&sema_param);
    request->x4 = &reply;
    request->x8 = 4;
    request->x0 = sema;
    if (flags & 0x8000) {
        func_0011EE60(D_0013DC94_00123840[0]);
        /* Dead initialisation: slot is set again in the loop and flow deletes this store. Until then its
         * high(D_0013DC00) is the first one after the call, and gcse's PRE reuses it for the loop test that
         * jump.c copies above the loop, so the lui leads i = 0 as in retail. Dead initialisers kept for
         * gcse/cse: rac3 func_L01_0036B670 (#254), func_L05_0032A4D8. */
        /* FAKEMATCH: dead store of slot; gcse PRE reuses its high(D_0013DC00) so the lui leads i = 0 */
        slot = D_0013DC00_00123840;
        /* FAKEMATCH: nested do { } while (0) groups keep the async copy below the call (sched barriers) */
        do { /* nested do-while(0) groups: their loop notes keep the async copy below the call and after
              * i = 0 (sched1/sched2 barriers; reorg then fills the first bne slot with it) and weight its
              * references for global.c's priority (async in $s2, s in $s3), as in rac2
              * src/pal/game/002CD520-hud-g8.c */
            i = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (D_0013DC00_00123840[i] == -1) {
                slot = &D_0013DC00_00123840[i];
                sema_id = request->x0;
                *slot = sema_id;
                request->x0 = -sema_id;
                break;
            }
        }
        func_0011EE40(D_0013DC94_00123840[0]);
    } else {
        /* Dead store (flow deletes it): high(D_155840) computed here, before async = 0, is what gcse's PRE
         * copies for the receive buffer of func_00122B68 below. Without it PRE inserts that high part on
         * the edge into the join, after async = 0, and the schedulers' LUID tie-break keeps async = 0 first.
         * A dead store kept for a pass: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
        /* FAKEMATCH: dead store of slot; its high(D_155840) comes before async = 0 for gcse PRE */
        slot = D_155840_00123840;
        async = 0;
    }
    if (!(flags & 0x20000000)) {
        func_00121F38(buf, size);
    }
    func_00121F38(request, 0x20);
    if (func_00122B68(D_156300, 2, 0, &D_154C00_00123840, 0x20, D_155840_00123840, 4, 0, 0, async) < 0) {
        func_0011EE30(sema);
        func_00123108();
        return -11;
    }
    accepted = *(s32 *)((u32)D_155840_00123840 | 0x20000000);
    func_00123108();
    if (accepted == 0) {
        func_0011EE30(sema);
        return -11;
    }
    if (async) {
        func_0011EE30(sema);
        return 0;
    }
    func_0011EE60(sema);
    func_0011EE30(sema);
    return reply;
}
/* localdecomp:end func_00123840 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00123AB0);

LINKER_REMNANT("asm/boot_elf/remnants", func_00123B08);

/* localdecomp:start func_00123B10 */
typedef struct { u8 pad[0x24]; s32 f24; } Q_123B10;
extern Q_123B10 D_156400;
extern s32 D_0013DC9C;
/* Binds to the IOP heap server (RPC id 0x80000003), retrying until the server appears, and marks
   it bound. Returns 0, or -1 if binding fails. */
s32 func_00123B10(void) {
    extern s32 func_00122630(Q_123B10 *, s32, s32);
    s32 i;

    while (1) {
        if (func_00122630(&D_156400, 0x80000003, 0) < 0) {
            return -1;
        }
        if (D_156400.f24 != 0) {
            D_0013DC9C = 0;
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    return 0;
}
/* localdecomp:end func_00123B10 */
