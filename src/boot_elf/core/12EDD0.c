#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct {
    u32 src;
    u32 dest;
    s32 size;
    s32 attr;
} Dma_121C38;
extern s32 func_0011F1E0(Dma_121C38 *, s32);
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 func_0012B098(s32);
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern s32 D_15A140;
extern void *D_15A144;
extern volatile int D_0013F914;
extern volatile int D_0013F920;
extern volatile int D_0013F928;
extern volatile int D_0013F934;
extern volatile int D_0013F960;
extern volatile int D_0013F964;
extern int D_15A140;
extern void func_0011EE50(s32);
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_12AC40;
extern volatile int D_0013F920;
extern volatile int D_0013F928;
extern volatile int D_0013F92C;
extern volatile int D_0013F930;
extern volatile int D_0013F934;
extern char D_00151300[];
extern char D_00151310[];
extern char D_00151320[];
extern char D_00151330[];
extern int func_0011EE20();
extern s32 D_0013F924_0012AE20[];
extern s32 D_0013F948_0012AE20[];
extern void func_0012ADC8(void);
extern void func_00121B70();
extern s32 func_00124920(void);
extern s32 func_00124970(void);
typedef struct { u8 pad[0x24]; s32 x24; } S_12AEA8;
extern void func_0012AC40_0012AEA8(void);
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_00121760_0012AEA8();
extern s32 func_0012B098(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern volatile s32 D_0013F928;
extern s32 D_0013F910;
extern s32 D_0013F91C;
extern s32 D_0013F93C;
extern S_12AEA8 D_00140AD0;
extern char D_001513B8[];
extern char D_001513E0[];
extern u8 D_0013F980[];
extern s32 D_0013F910_0012B138[];
extern u8 D_00141480_0012B138[];
extern char D_00151408_0012B138[];
extern s32 func_00122A10(void *);
extern s32 func_0011FC78(s32);
extern void func_00121760_0012B1A8(const char *, ...);
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12B1A8;
extern volatile s32 D_0013F92C;
extern s32 D_0013F910;
extern s32 D_0013F918;
extern s32 D_0013F954;
extern Cd_12B1A8 D_00141480_0012B1A8;
extern char D_00151418[];
extern char D_00151440[];
extern void func_0012AC40_0012B1A8(void);
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_00121760_0012B1A8(const char *, ...);
extern s32 func_0012B138(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630_0012B1A8(Cd_12B1A8 *, u32, s32);
typedef struct { u8 pad[0x24]; s32 x24; } S_12B5E8;
extern s32 func_0012B138(s32);
extern void func_00121FE8(s32);
extern s32 func_00122630(void *, s32, s32);
extern void func_00121760_0012B5E8();
extern void func_00121F38();
extern s32 func_00122810();
extern s32 func_00124920(void);
extern void func_00124970_0012B5E8(void);
extern void func_0012AC40_0012B5E8(void);
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern s32 D_0013F910;
extern volatile s32 D_0013F92C;
extern s32 D_0013F940;
extern s32 D_0013F950;
extern S_12B5E8 D_15A390;
extern s32 D_15A3D0;
extern s32 D_00140B00_0012B5E8[];
extern char D_00151488[];
extern char D_001514A0[];
extern char D_001514C0[];
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x40 - 0x28];
} Cd_12B800;
extern int D_0013F910;
extern volatile int D_0013F930;
extern int D_0013F940;
extern int D_0013F950;
extern char D_001514A0[];
extern char D_001514C0[];
extern char D_001514D8[];
extern Cd_12B800 D_15A390_0012B800;
extern int D_15A3D0;
extern int D_00141380[];
extern int func_00121760();
extern int func_0011EE40();
extern int func_0011EE70();
extern int func_00121FE8_0012B800();
extern void func_00121F38();
extern int func_0012AC40();
extern int func_0012B5E8();
extern int func_00124920();
extern int func_00124970_0012B800();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();
extern s32 D_00140B00_0012BC00[];
extern u8 D_00141480_0012BC00[];
extern s32 D_0013F92C_0012BC00[];
extern volatile int D_0013F960;
extern u8 D_00141480[];
extern int D_00140B00_0012BC98[];
extern int func_0012B1A8(int n);
extern s32 D_00140F40;
extern s32 D_001414A8;
extern s32 D_001414AC;
extern s32 D_001414B0;
extern u8 D_00140B00[];
extern u8 D_00141480[];
extern s32 D_0013F92C_0012BD50;
extern s32 func_0012B1A8(s32);
extern void func_00121F38(void *, s32);
extern s32 func_00122810();
extern s32 func_0011EE40(s32);
typedef struct {
    u8 b[8];
} Clock_12BE28;
extern u8 D_00140B00[];
extern s32 D_0013F92C_0012BE28;
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
    u16 version;
    int vsc;
    int vscid;
} GParam_12BEE8;
GParam_12BEE8 *func_0012C078_0012BEE8(void);
u64 func_0011F160(u64 imr);
void func_0011F870(int n);
void func_0011EB20(int n, int id);
void func_0011EA20(int inter, int omode, int ffmode);
extern u8 D_001414D0[];
extern s32 func_00123430(void *, s32);
extern s32 func_00123840(s32, void *, s32);
extern void func_001236C0(s32);
extern s32 func_00117070(void *);
extern u8 D_00151540[];
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} Disp_12C4B0;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} Gs_12C4B0;
extern void *func_0012C078(void);
extern void *func_0012C078(void);
typedef struct {
    u64 ATE : 1;
    u64 pad : 63;
} Bit_12C638;
typedef struct {
    u64 frame1;
    u64 frame1addr;
    u64 zbuf1;
    u64 zbuf1addr;
    u64 xyoffset1;
    u64 xyoffset1addr;
    u64 scissor1;
    u64 scissor1addr;
    Bit_12C638 prmodecont;
    u64 prmodecontaddr;
    Bit_12C638 colclamp;
    u64 colclampaddr;
    Bit_12C638 dthe;
    u64 dtheaddr;
    u64 test1;
    u64 test1addr;
} DrawEnv_12C638;
short func_0012C570(short psm, short w, short h);
extern char D_00151588[];
extern s32 func_00121760_0012C820(char *, ...);
extern long func_0011F340();
extern void func_0011F2B0();
extern int func_00121760();
extern char D_001516E0[];
extern void *func_0012C078(void);
extern void func_0011F870(int n);
extern void func_0011EB20(int n, int id);
extern s32 func_0011EB00();
extern void func_0011F8D8();
extern s32 D_00141500[];
typedef struct { u8 b[0x14]; } E_12D678;
extern void func_0012D618(void *, s32);
extern s32 func_0012D758_0012D678(void *);
extern s32 D_00151908[];
typedef struct {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcyc;
    u16 express;
    u16 notify;
    u16 sqwc;
    u16 tqwc;
    void *rbadr;
    u32 rbmsk;
} Env_12D758;
extern u8 D_00151930[];
extern u8 D_00151940[];
extern u8 D_00151950[];
extern Env_12D758 D_15A3D8;
typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    u32 attr;
    u32 option;
} SemaParam_12DA60;
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x80 - 0x28];
} Cd_12DA60;
extern int D_0014153C;
extern int D_00141540;
extern char D_00151960[];
extern char D_00151970[];
extern char D_00151988[];
extern char D_001519A0[];
extern char D_001519C8[];
extern Cd_12DA60 D_15A400;
extern u8 D_15A480[];
extern int D_15B9C0_0012DA60[];
extern int func_0011EE20();
extern int func_0011EE30();
extern int func_0011EE40();
extern int func_0011EE60();
extern int func_0012E2E0();
extern int func_00121FE8_0012DA60();
extern s32 func_00122630(void *, s32, s32);
extern s32 func_00122810();
extern int func_00121760();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12DCA0;
typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} Rpc_12DCA0;
extern Cd_12DCA0 D_15A400_12DCA0;
extern Rpc_12DCA0 D_15A4B0;
extern u8 D_15B9C0[];
extern s32 D_0014153C;
extern s32 D_00141538[];
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern char *func_0011BB58(char *, char *, s32);
extern s32 func_00122810();
extern void func_0012DC88();
extern s32 func_0012DCA0();
extern s32 D_00141538[];
extern void func_0012DC88();
typedef struct {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x18];
} McCmd_12DEC0;
extern Cd_12B1A8 D_15A400_0012DEC0;
extern McCmd_12DEC0 D_15A480_0012DEC0;
extern s32 D_0014153C;
extern u8 D_15B9C0[];
extern void func_0012DC88(void);
extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct { u8 pad[0x24]; s32 x24; } C_12E050;
typedef struct {
    s32 x0;
    u8 pad4[0xC - 4];
    s32 xC;
    u8 pad10[0x18 - 0x10];
    void *x18;
    void *x1C;
} A_12E050;
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_00121F38();
extern s32 func_00122810();
extern void func_0012DFA0();
extern C_12E050 D_15A400_0012E050;
extern A_12E050 D_15A480_0012E050;
extern u8 D_15A900[];
extern u8 D_15B9C0[];
extern s32 D_0014153C;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E168;
typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 rest;
    u8 pad10[0x14 - 0x10];
    u32 head;
    u8 *tail;
    u8 pad1C[0x20 - 0x1C];
    u8 data[16];
} Rpc_12E168;
extern Cd_12E168 D_15A400_12E168;
extern Rpc_12E168 D_15A480_12E168;
extern u8 D_15B9C0[];
extern s32 D_0014153C;
extern s32 D_00141538[];
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_0011F0A0(s32);
extern s32 func_00122810();
extern void func_0012DC88();
extern void func_0011EE60_0012E2E0(s32);
extern s32 D_00141540;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E400;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    void *f1C;
} Rpc_12E400;
extern Cd_12E400 D_15A400_0012E400;
extern Rpc_12E400 D_15A480_0012E400;
extern u8 D_15A900[];
extern u8 D_15B9C0[];
extern s32 *D_15A428;
extern s32 *D_15A42C;
extern s32 *D_15A430;
extern s32 D_0014153C;
extern s32 D_00141538[];
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern void func_00121F38(void *, s32);
extern s32 func_00122810();
extern void func_0012E3A8();
typedef struct {
    int port;
    int slot;
    int mode;
    int maxent;
    void *table;
    char name[0x400];
} McDir_12E580;
extern McDir_12E580 D_15A4B0_0012E580;
extern int func_0011EE70();
extern int func_0011BB58_0012E580();
extern void func_00121F38();
extern void func_0012DC88();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E6D8;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} Rpc_12E6D8;
extern Cd_12E6D8 D_15A400_12E6D8;
extern Rpc_12E6D8 D_15A480_12E6D8;
extern u8 D_15B9C0[];
extern s32 D_0014153C;
extern s32 D_00141538[];
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern s32 func_00122810();
extern void func_0012DC88();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E7A8;
typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} Rpc_12E7A8;
extern Cd_12E7A8 D_15A400_12E7A8;
extern Rpc_12E7A8 D_15A4B0_12E7A8;
extern u8 D_15B9C0[];
extern s32 D_0014153C;
extern s32 D_00141538[];
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern char *func_0011BB58(char *, char *, s32);
extern s32 func_00122810();
extern void func_0012DC88();
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E8D8;
typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} Rpc_12E8D8;
extern Cd_12E8D8 D_15A400_12E8D8;
extern Rpc_12E8D8 D_15A480_12E8D8;
extern u8 D_15B9C0[];
extern s32 D_0014153C;
extern s32 D_00141538[];
extern s32 func_0011EE70(s32);
extern s32 func_0011EE40(s32);
extern s32 func_00122810();
extern void func_0012DC88();
extern s32 func_00122810();
extern s32 D_0015BA00[];
extern s32 D_0015BA40[];
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x28 - 0x28];
} Cd_12EA38;
extern Cd_12EA38 D_15BA00;
extern u8 D_15BAC0[];
extern char D_00151A10[];
extern char D_00151A28[];
extern char D_00151A50[];
extern int func_0012EC28(void);
extern void func_0012E9B0();
extern s32 func_0012E9D8();
extern s32 func_0011A264();
extern u8 D_15BA40[];
extern u8 D_00151A80[];
extern s32 D_15BA40_0012EBB8[];
extern u8 D_15BA00_0012EBB8[];
extern u8 D_00151AC0_0012EBB8[];
extern s32 func_00122810();
extern s32 D_0015BA00[];
extern s32 D_0015BA40[];
extern u8 D_00151B10[];
extern void func_0012E9B0();
typedef struct {
    u8 pad[0x24];
    s32 serve;
} Cd_12EC90;
extern s32 D_00141558;
extern s32 D_0014155C;
extern Cd_12EC90 D_15BB40_0012EC90[];
extern char D_00151B60[];
extern char D_00151B88[];
extern s32 func_0012FCE8(void);
extern s32 func_0012EE18(s32);

/* localdecomp:start func_0012EDD0 */
typedef struct Req_0012EDD0 {
    u8 pad0[0xC];
    s32 arg;
} Req_0012EDD0;
extern s32 D_00141560;
extern void *D_15BE00;

/* Handler for the pad library's SIF command: calls the registered callback, if any, with the
   packet's argument, with the global pointer switched for the call. */
void func_0012EDD0(Req_0012EDD0 *packet) {
    void (*callback)(s32) = (void (*)(s32))D_00141560;

    if (callback != 0) {
        void *saved_gp = CpuLoadGp(&D_15BE00);
        callback(packet->arg);
        CpuSetGp(saved_gp);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end func_0012EDD0 */

/* localdecomp:start func_0012EE18 */
typedef struct { u8 pad[0x10]; s32 a, b, c; } Slot_0012EE18;
extern Slot_0012EE18 D_0015BB90_0012EE18[2][4];
typedef struct { s32 command, a, b, result; void *start; s32 mode; s32 pad[26]; } Packet_0012EE18;
extern s32 D_15BD80_0012EF10[];
extern u8 D_15BB40_0012EF10[];
extern s32 D_00141564;
extern s32 D_00141560;
/* Clears the pad slot table, initializes the IOP pad module (RPC command 16) and registers
   func_0012EDD0 as the SIF command handler. Returns the module's result, or 0 if the RPC call
   fails. */
s32 func_0012EE18(s32 unused) {
    extern s32 func_00122810(void *, s32, s32, void *, s32, void *, s32, void *, void *);
    extern s32 func_00124920(void);
    extern s32 func_00124970(void);
    extern void func_00121B70();
    extern void func_0012EDD0();
    s32 i, interrupts_were_on;
    for (i = 0; i < 4; i++) {
        D_0015BB90_0012EE18[0][i].a = 0;
        D_0015BB90_0012EE18[0][i].c = 0;
        D_0015BB90_0012EE18[0][i].b = 0;
        D_0015BB90_0012EE18[1][i].a = 0;
        D_0015BB90_0012EE18[1][i].c = 0;
        D_0015BB90_0012EE18[1][i].b = 0;
    }
    ((Packet_0012EE18 *)D_15BD80_0012EF10)->start = 0;
    ((Packet_0012EE18 *)D_15BD80_0012EF10)->command = 16;
    ((Packet_0012EE18 *)D_15BD80_0012EF10)->mode = D_00141564;
    if (func_00122810(D_15BB40_0012EF10, 1, 0, (void *)D_15BD80_0012EF10, 128, (void *)D_15BD80_0012EF10, 128, 0, 0) < 0) return 0;
    D_00141560 = 0;
    interrupts_were_on = func_00124920();
    func_00121B70(0x80000019, func_0012EDD0, 0);
    if (interrupts_were_on == 1) func_00124970();
    return ((Packet_0012EE18 *)D_15BD80_0012EF10)->result;
}
/* localdecomp:end func_0012EE18 */

/* localdecomp:start func_0012EF10 */
extern s32 D_15BD80_0012EF10[];
extern u8 D_15BB40_0012EF10[];
extern s32 D_00141558;
extern s32 func_0012FD50(s32);
extern void func_00121BE8(u32);
/* Shuts the pad library down: sends RPC command 0xF, removes the SIF command handler and, if the
   module reports 1, clears the library's active flag. Returns the module's result, or 0 if the
   RPC call fails. */
s32 func_0012EF10(void) {
    s32 status;
    func_0012FD50(0);
    D_15BD80_0012EF10[0] = 0xF;
    if (func_00122810(D_15BB40_0012EF10, 1, 0, D_15BD80_0012EF10, 0x80, D_15BD80_0012EF10, 0x80, 0, 0) < 0) {
        return 0;
    }
    func_00121BE8(0x80000019);
    status = D_15BD80_0012EF10[3];
    if (status == 1) {
        D_00141558 = 0;
    }
    return status;
}
/* localdecomp:end func_0012EF10 */

/* localdecomp:start func_0012EFA0 */
typedef struct { u32 f0; s32 *request; u8 *iop_buffer; s32 dma_id; u8 pad10[0xC]; } Slot_12EFA0;
typedef struct { Slot_12EFA0 s[4]; } Chan_12EFA0;
typedef struct { u32 src; u32 dest; s32 size; s32 attr; } Dma_12EFA0;
extern Chan_12EFA0 D_15BB90_0012EFA0[];
extern s32 D_0014155C;
extern char D_00151BB0[];

/* Sends a pad slot's 32-byte request block to the IOP by DMA, bumping its sequence number and
   alternating between two IOP buffers. Returns 1 if queued, 0 if the previous transfer is still
   pending or the DMA cannot be started. */
s32 func_0012EFA0(s32 port, s32 slot) {
    extern s32 func_0011F1C0(s32);
    extern void func_0011F698(void *, void *);
    extern s32 func_0011F1E0();
    Dma_12EFA0 transfers[16];
    s32 *request;
    s32 sequence;
    s32 transfer_id;
    u8 *iop_dest;
    request = D_15BB90_0012EFA0[port].s[slot].request;
    if (D_15BB90_0012EFA0[port].s[slot].dma_id != 0) {
        if (func_0011F1C0(D_15BB90_0012EFA0[port].s[slot].dma_id) >= 0) {
            if (D_0014155C != 0) {
                func_00121760(D_00151BB0);
            }
            return 0;
        }
    }
    sequence = *request + 1;
    iop_dest = D_15BB90_0012EFA0[port].s[slot].iop_buffer;
    *request = sequence;
    iop_dest += (sequence & 1) << 5;
    func_0011F698(request, (u8 *)request + 0x1F);
    transfers[0].dest = (u32)iop_dest;
    transfers[0].src = (u32)request;
    transfers[0].size = 0x20;
    transfers[0].attr = 0;
    transfer_id = func_0011F1E0(transfers, 1);
    if (transfer_id == 0) {
        if (D_0014155C != 0) {
            func_00121760(D_00151BB0);
        }
        return 0;
    }
    D_15BB90_0012EFA0[port].s[slot].dma_id = transfer_id;
    return 1;
}
/* localdecomp:end func_0012EFA0 */

/* localdecomp:start func_0012F0B8 */
typedef struct {
    u8 pad0[0x58];
    s32 x58;
    u8 pad5C[4];
    s32 x60;
    u8 pad64[3];
    u8 b67;
    u8 pad68[8];
    u8 b70;
    u8 b71;
    u8 pad72[0xE];
} Cmd_12F0B8;
typedef struct {
    Cmd_12F0B8 *pad_area;       /* 0x00 the pad area (64-byte aligned, two Cmd_12F0B8) */
    void *request;              /* 0x04 this slot's entry in D_15BC80 */
    void *iop_buffer;           /* 0x08 the IOP's buffer, from the RPC reply */
    s32 dma_id;
    s32 is_open;                    /* 0x10 open */
    u8 pad14[8];
} Slot_12F0B8;
typedef struct { Slot_12F0B8 s[4]; } Chan_12F0B8;
extern Chan_12F0B8 D_15BB90[];
extern u8 D_15BB40[];
extern s32 D_15BC80[][4][8];
extern s32 D_15BD80[];
extern s32 D_0014155C;
extern char D_00151BD0[];
extern char D_00151C00[];
/* libpad's port open, like ps2sdk's padPortOpen; the RPC reply's buffer is read as a pointer
   (*(void **)&req[5]), and the slot's fields are pointers: their alias sets order the tail's stores. */
s32 func_0012F0B8(s32 port, s32 slot, Cmd_12F0B8 *pad_area) {
    s32 i;
    Cmd_12F0B8 *data;
    s32 *packet;
    s32 *request;
    if ((u32)pad_area & 0x3F) {
        if (D_0014155C != 0) {
            func_00121760(D_00151BD0, pad_area);
        }
        return 0;
    }
    if (D_15BB90[port].s[slot].is_open == 1) {
        if (D_0014155C != 0) {
            func_00121760(D_00151C00, port, slot);
        }
        return 0;
    }
    data = pad_area;
    for (i = 0; i < 2; i++) {
        data->x58 = 0;
        data->b70 = 5;
        data->b71 = 2;
        data->b67 = 0;
        func_0011A264(data, 0xFF, 0x20);
        data->x60 = 0;
        data++;
    }
    packet = D_15BD80;
    packet[0] = 1;
    packet[1] = port;
    packet[2] = slot;
    packet[4] = (s32)pad_area;
    if (func_00122810(D_15BB40, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    request = D_15BC80[port][slot];
    D_15BB90[port].s[slot].is_open = 1;
    D_15BB90[port].s[slot].pad_area = pad_area;
    D_15BB90[port].s[slot].iop_buffer = *(void **)&packet[5];
    D_15BB90[port].s[slot].request = request;
    *request = 0;
    D_15BB90[port].s[slot].dma_id = 0;
    return packet[3];
}
/* localdecomp:end func_0012F0B8 */
