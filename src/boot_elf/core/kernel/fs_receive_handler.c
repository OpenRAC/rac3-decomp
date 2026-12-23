#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011EE50(s32);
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
    s32 count;
    u32 len;
    s32 xC;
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
    s32 len;
    s32 pad8;
    s32 busy;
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
    int f4;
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
extern s32 func_00121620(void);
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
extern s32 func_00125E48_001223F8();
extern int func_001223B8();
typedef struct U_1224D0 { s32 x0; u8 pad[0x34]; struct U_1224D0 *x38; } U_1224D0;
typedef struct T_1224D0 { u8 pad[8]; U_1224D0 *x8; u8 pad2[8]; struct T_1224D0 *x14; } T_1224D0;
typedef struct { u8 pad[0x28]; T_1224D0 *x28; } S_1224D0;
extern s32 func_00121DB0(s32, s32, s32, s32, s32, s32);
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; } R_122560;
typedef struct { u8 pad[0x14]; s32 x14; u8 pad18[4]; s32 x1C; s32 x20; s32 x24; s32 x28; } K_122560;
extern s32 func_00125E48_00122560(s32, void *, void *);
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

/* localdecomp:start func_00122CC8 */
typedef struct {
    s32 v;
} __attribute__((packed)) Word_122CC8;
typedef struct {
    Word_122CC8 ret;
    Word_122CC8 func;
    Word_122CC8 dest;
    Word_122CC8 size;
} RcvHead_122CC8;
typedef struct {
    void *dest;
} __attribute__((packed)) RcvPtr_122CC8;
typedef struct {
    Word_122CC8 dest;
    Word_122CC8 size;
} RcvBuf_122CC8;
typedef struct {
    s32 n1;
    s32 n2;
    u8 *d1;
    u8 *d2;
    u8 buf1[0x40];
    u8 buf2[0x40];
} RcvRead_122CC8;
typedef struct {
    u8 b[0x144];
} __attribute__((packed)) Dirent_122CC8;
typedef struct {
    u8 b[0x40];
} __attribute__((packed)) Stat_122CC8;
extern volatile s32 D_0013DC00[];
extern u32 D_0013DC80[];
extern s32 D_0013DC88[];
extern u8 D_155880[];

/* Command handler for file I/O replies from the other processor. It copies the result out, then
   handles what the particular call returns (the unaligned ends of a read, a directory entry,
   file status or a buffer), and signals the waiting semaphore. A negative id marks an entry of
   D_0013DC00 to release instead. */
void func_00122CC8(s32 *packet)
{
    extern void func_0011A0B0(void *, void *, s32);
    extern void func_0011EE50(s32);
    RcvHead_122CC8 header;
    RcvHead_122CC8 *src;
    RcvBuf_122CC8 *bs;
    union {
        RcvPtr_122CC8 p;
        RcvBuf_122CC8 b;
    } u;
    RcvRead_122CC8 *read_reply;
    u8 *reply;
    u8 *base;
    u8 *dest;
    u8 *uncached_dest;
    u32 *last_bank = D_0013DC80;
    s32 bank_index;
    s32 i;
    s64 ret;
    u32 copy_size;
    u32 addr;

    bank_index = D_0013DC88[0] != 0 ? packet[3] : 0;
    *last_bank = bank_index;
    base = D_155880;
    addr = (u32)base;
    addr += (u32)bank_index * 0x440;
    reply = (u8 *)(addr | 0x20000000);
    src = (RcvHead_122CC8 *)reply;
    header.ret = src->ret;
    header.func = src->func;
    header.dest = src->dest;
    header.size = src->size;
    if (header.ret.v >= 0) {
        func_0011A0B0((void *)header.dest.v, reply + 0x10, header.size.v);
    }
    switch (header.func.v) {
    case 2:
        read_reply = (RcvRead_122CC8 *)(reply + 0x14);
        if (read_reply->n1 > 0) {
            dest = read_reply->d1;
            uncached_dest = (u8 *)((u32)dest | 0x20000000);
            for (i = 0; i < read_reply->n1; i++) {
                u8 c = read_reply->buf1[i];
                uncached_dest[i] = c;
                dest[i] = c;
            }
        }
        if (read_reply->n2 > 0) {
            dest = read_reply->d2;
            uncached_dest = (u8 *)((u32)dest | 0x20000000);
            for (i = 0; i < read_reply->n2; i++) {
                u8 c = read_reply->buf2[i];
                uncached_dest[i] = c;
                dest[i] = c;
            }
        }
        break;
    case 11:
        if (*(s32 *)header.dest.v > 0) {
            u.p = *(RcvPtr_122CC8 *)(reply + 0x14);
            *(Dirent_122CC8 *)u.p.dest = *(Dirent_122CC8 *)(reply + 0x18);
        }
        break;
    case 12:
        u.p = *(RcvPtr_122CC8 *)(reply + 0x14);
        *(Stat_122CC8 *)u.p.dest = *(Stat_122CC8 *)(reply + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        bs = (RcvBuf_122CC8 *)(reply + 0x14);
        u.b.dest = bs->dest;
        u.b.size = bs->size;
        copy_size = u.b.size.v;
        if (copy_size > 0x400) {
            u.b.size.v = 0x400;
            copy_size = 0x400;
        }
        func_0011A0B0((void *)u.b.dest.v, reply + 0x1C, copy_size);
        break;
    }
    if (header.ret.v < 0) {
        u32 sema_id = 0u - (u32)header.ret.v;
        ret = (s32)sema_id;
        header.ret.v = (s32)sema_id;
        for (i = 0; i < 32; i++) {
            if (((s32 *)D_0013DC00)[i] == ret) {
                D_0013DC00[i] = -1;
                break;
            }
        }
        return;
    }
    func_0011EE50(header.ret.v);
}
/* localdecomp:end func_00122CC8 */
