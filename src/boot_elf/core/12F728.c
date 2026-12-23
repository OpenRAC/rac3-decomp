#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
typedef struct {
    Pd_12F2A0 *area;
    u8 pad4[0x1C - 4];
} St_12F2A0;
extern St_12F2A0 D_15BB90[2][4];
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern void func_0011F848(void *, void *);
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12F470;
extern St_12F470 D_15BB90_0012F470[2][4];
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12F4F0;
extern St_12F4F0 D_15BB90_12F4F0[2][4];
extern s32 func_00124920(void);
extern s32 func_00124970(void);
extern Pd_12F2A0 *func_0012F2A0(s32, s32, Pd_12F2A0 *);
extern void func_0011F698(void *, void *);
typedef struct {
    u8 pad[0x30];
    u8 act[8][4];
    u8 pad50[0x14];
    u8 x64;
    u8 pad65[5];
    u8 x6A;
    u8 pad6B[7];
    u8 x72;
    u8 pad73[0xD];
} Info_12F608;
typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad2[0x8];
} Slot_12F608;
extern Slot_12F608 D_15BB90_0012F608[][4];
extern void func_0012F2A0_0012F608(s32, s32, void *);

/* localdecomp:start func_0012F728 */
typedef struct {
    u8 pad[0x10];
    s32 open;
    u8 pad2[0x8];
} Slot_12F728;

typedef struct {
    u8 pad[0x50];
    u16 mode_table[0xA];
    u8 model;
    u8 current_id;
    u8 pad66[2];
    u8 mode_count;
    u8 current_mode_offset;
    u8 pad6A[7];
    u8 request_state;
    u8 info_ready;
    u8 pad73[0xD];
} Info_12F728;

/* Queries the controller modes of an open pad. Query 1 returns the current ID type, 2 the
   current extended ID, 3 the current mode's table offset, and 4 the number of modes (index -1)
   or the mode table entry at index. Returns 0 when not available. */
s32 func_0012F728(s32 port, s32 slot, s32 query, s32 index) {
    Info_12F728 data;
    u8 current_id;

    if (D_15BB90_0012F608[port][slot].x10 == 0) {
        return 0;
    }
    func_0012F2A0_0012F608(port, slot, &data);
    if (data.info_ready != 1) {
        return 0;
    }
    if (data.request_state == 2) {
        return 0;
    }
    switch (query) {
    case 1:
        current_id = data.current_id;
        /* ID 0xF3 is probably the pad's configuration mode, which is not reported as a
           controller type. */
        if (current_id == 0xF3) {
            return 0;
        }
        return current_id >> 4;
    case 2:
        if (data.model == 1) {
            return 0;
        }
        return data.mode_table[data.current_mode_offset];
    case 3:
        if (data.model == 1) {
            return 0;
        }
        return data.current_mode_offset;
    case 4:
        if (data.model == 1) {
            return 0;
        }
        if (index == -1) {
            return data.mode_count;
        }
        if (index < data.mode_count) {
            return data.mode_table[index];
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0012F728 */

/* localdecomp:start func_0012F860 */
typedef struct {
    int command;
    int port;
    int slot;
    int mode;
    int lock;
    int result;
    u8 pad18[0x80 - 0x18];
} PadBuf_12F860;
extern PadBuf_12F860 D_15BD80;
extern u8 D_15BB40[];
extern void func_0012F4F0_0012F860(int port, int slot, int n);

/* Sends pad RPC command 6, which sets the main mode (mode offset and lock setting) of a port and
   slot. When the reply is 1 the request state is set to 2 (busy). Returns the reply, or 0 if the
   call fails. */
int func_0012F860(int port, int slot, int mode, int lock)
{
    PadBuf_12F860 *packet;
    int result;

    packet = &D_15BD80;
    packet->mode = mode;
    packet->lock = lock;
    D_15BD80.command = 6;
    packet->port = port;
    packet->slot = slot;
    if (func_00122810(D_15BB40, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    result = packet->result;
    if (result == 1) {
        func_0012F4F0_0012F860(port, slot, 2);
        result = packet->result;
    }
    return result;
}
/* localdecomp:end func_0012F860 */

/* localdecomp:start func_0012F918 */
/* libpad: set the actuator alignment (scePadSetActAlign-style); 2.9-ee-991111 */
typedef struct { u8 pad0[4]; s32 x4; s32 length; u8 act[6]; } B_12F918;
typedef struct { u8 pad0[4]; B_12F918 *send_buffer; u8 pad8[0x1C - 8]; } P_12F918;

extern void func_0012F2A0_0012F918(s32, s32, u8 *);
extern s32 func_0012EFA0(s32, s32);
extern P_12F918 D_15BB90_0012F918[][4];

/* Sets the values of a pad's actuators (vibration motors): copies 6 bytes from data into the
   slot's send buffer and DMAs it to the IOP. Returns 1 on success, 0 if the pad data is not
   ready or the transfer fails. */
s32 func_0012F918(s32 port, s32 slot, u8 *values) {
    u8 data_block[0x80];
    B_12F918 *send_buffer;
    s32 i;

    func_0012F2A0_0012F918(port, slot, data_block);
    if (data_block[0x72] != 1) {
        return 0;
    }
    send_buffer = D_15BB90_0012F918[port][slot].send_buffer;
    for (i = 0; i < 6; i++) {
        send_buffer->act[i] = values[i];
    }
    send_buffer->x4 = 1;
    send_buffer->length = 6;
    if (func_0012EFA0(port, slot) != 1) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0012F918 */

/* localdecomp:start func_0012F9E0 */
typedef struct {
    s32 command;
    s32 port;
    s32 slot;
    u8 data[8];
    s32 result;
    u8 pad18[0x80 - 0x18];
} Rb_12F9E0;

extern Rb_12F9E0 D_15BD80_0012F9E0;
extern u8 D_15BB40[];
extern s32 func_00122810();
extern s32 func_0012F4F0_0012F9E0(s32, s32, s32);

/* Sends pad RPC command 8 with 6 bytes that map the send values to the actuators. When the reply
   is 1 the request state is set to 2 (busy). Returns the reply, or 0 if the call fails. */
s32 func_0012F9E0(s32 port, s32 slot, u8 *align)
{
    s32 i;
    Rb_12F9E0 *packet = &D_15BD80_0012F9E0;

    packet->command = 8;
    packet->port = port;
    packet->slot = slot;
    for (i = 0; i < 6; i++) {
        packet->data[i] = align[i];
    }
    if (func_00122810(D_15BB40, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (packet->result == 1) {
        func_0012F4F0_0012F9E0(port, slot, 2);
    }
    return packet->result;
}
/* localdecomp:end func_0012F9E0 */

/* localdecomp:start func_0012FAB8 */
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12FAB8;

extern St_12FAB8 D_15BB90_12FAB8[2][4];
extern Pd_12F2A0 *func_0012F2A0(s32, s32, Pd_12F2A0 *);

/* Returns the 32-bit button mask stored at bytes 0x79 to 0x7C of the newest pad block, probably
   the buttons that support pressure sensing. Returns 0 if the port is closed or the pad does not
   report it. */
s32 func_0012FAB8(s32 port, s32 slot)
{
    u8 data[0x80];

    if (D_15BB90_12FAB8[port][slot].open == 0) {
        return 0;
    }
    func_0012F2A0(port, slot, (Pd_12F2A0 *)data);
    if (data[0x72] != 1) {
        return 0;
    }
    if (data[0x64] < 2) {
        return 0;
    }
    if (data[0x66] < 2) {
        return 0;
    }
    return (u64)data[0x79] + ((u64)data[0x7A] << 8) + ((u64)data[0x7B] << 16) + ((u64)data[0x7C] << 24);
}
/* localdecomp:end func_0012FAB8 */

/* localdecomp:start func_0012FB68 */
/* libpad: pad RPC command 10 for a port/slot, then follow-up when it answers 1; 2.9-ee-991111 */
typedef struct { s32 command; s32 port; s32 slot; s32 button_mask; s32 result; } Q_12FB68;

extern s32 func_00122810();
extern void func_0012F4F0_0012FB68(s32, s32, s32);
extern Q_12FB68 D_15BD80_0012FB68;
extern u8 D_15BB40[];

/* Sends pad RPC command 10 with a button mask for a port and slot, probably choosing which
   buttons report pressure. When the reply is 1 the request state is set to 2 (busy). Returns the
   reply, or 0 if the call fails. */
s32 func_0012FB68(s32 port, s32 slot, s32 button_mask) {
    D_15BD80_0012FB68.command = 10;
    D_15BD80_0012FB68.port = port;
    D_15BD80_0012FB68.slot = slot;
    D_15BD80_0012FB68.button_mask = button_mask;
    if (func_00122810(D_15BB40, 1, 0, &D_15BD80_0012FB68, 0x80, &D_15BD80_0012FB68, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (D_15BD80_0012FB68.result == 1) {
        func_0012F4F0_0012FB68(port, slot, 2);
    }
    return D_15BD80_0012FB68.result;
}
/* localdecomp:end func_0012FB68 */

/* localdecomp:start func_0012FC18 */
/* libpad: nonzero when the slot is open and func_0012FAB8 reports 0x3FFFF; 2.9-ee-991111 */
s32 func_0012FC18(s32 port, s32 slot)
{
    if (D_15BB90_12FAB8[port][slot].open == 0) {
        return 0;
    }
    return func_0012FAB8(port, slot) == 0x3FFFF;
}
/* localdecomp:end func_0012FC18 */
