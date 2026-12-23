#include "common.h"
#include "cpu.h"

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

/* localdecomp:start func_0012C9A0 */
typedef int Q_12C9A0 __attribute__((mode(TI)));
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs1 : 60;
} Tag_12C9A0;
typedef struct {
    Tag_12C9A0 tag0;
    long bitbltbuf;
    long bitbltbufaddr;
    long trxpos;
    long trxposaddr;
    long trxreg;
    long trxregaddr;
    long trxdir;
    long trxdiraddr;
    Tag_12C9A0 tag1;
} Load_12C9A0;
extern char D_001515C0[];
/* Builds the GIF packet that uploads a w by h image to GS memory at buffer dbp, position (x, y).
   Returns 6, the register count, or 0 if the image is too big for one transfer. */
int func_0012C9A0(Load_12C9A0 *load, short dbp, short dbw, short dpsm, short x, short y, short w, short h) {
    extern int func_00121760();
    int qwc;
    qwc = 0;
    switch (dpsm) {
    case 0:
    case 0x30:
        qwc = (w * h) >> 2;
        break;
    case 1:
    case 0x31:
        qwc = (w * h * 3) >> 4;
        break;
    case 2:
    case 10:
    case 0x32:
    case 0x3A:
        qwc = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        qwc = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 5;
        break;
    }
    if (qwc > 0x7FFF) {
        func_00121760(D_001515C0);
        return 0;
    }
    *(Q_12C9A0 *)&load->tag1 = 0;
    *(Q_12C9A0 *)&load->tag0 = 0;
    load->tag1.nloop = qwc;
    load->tag0.nloop = 4;
    load->tag0.nreg = 1;
    load->tag0.regs0 = 0xE;
    load->bitbltbuf = ((long)dbp << 32) | ((long)dbw << 48) | ((long)dpsm << 56);
    load->bitbltbufaddr = 0x50;
    load->trxpos = ((long)x << 32) | ((long)y << 48);
    load->trxposaddr = 0x51;
    load->trxreg = (long)w | ((long)h << 32);
    load->trxregaddr = 0x52;
    load->trxdir = 0;
    load->trxdiraddr = 0x53;
    load->tag1.eop = 1;
    load->tag1.flg = 2;
    CpuSync();
    return 6;
}
/* localdecomp:end func_0012C9A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012CB84);

/* localdecomp:start func_0012CB88 */
typedef struct {
    u32 vifcode[4];
    Tag_12C9A0 tag;
    long bitbltbuf;
    long bitbltbufaddr;
    long trxpos;
    long trxposaddr;
    long trxreg;
    long trxregaddr;
    long finish;
    long finishaddr;
    long trxdir;
    long trxdiraddr;
} Store_12CB88;

/* Builds the packet that copies a w by h rectangle of GS memory back to main memory, from buffer
   sbp at position (x, y). Returns 7, the register count. */
int func_0012CB88(Store_12CB88 *store, short sbp, short sbw, short spsm, short x, short y, short w, short h)
{
    store->vifcode[0] = 0;
    store->finish = 0;
    store->vifcode[1] = 0x06008000;
    store->vifcode[2] = 0x13000000;
    store->vifcode[3] = 0x50000006;
    *(Q_12C9A0 *)&store->tag = 0;
    store->tag.nloop = 5;
    store->tag.eop = 1;
    store->tag.nreg = 1;
    store->tag.regs0 = 0xE;
    store->bitbltbuf = (long)sbp | ((long)sbw << 16) | ((long)spsm << 24);
    store->bitbltbufaddr = 0x50;
    store->trxpos = (long)x | ((long)y << 16);
    store->trxposaddr = 0x51;
    store->trxreg = (long)w | ((long)h << 32);
    store->trxregaddr = 0x52;
    store->finishaddr = 0x61;
    store->trxdir = 1;
    store->trxdiraddr = 0x53;
    CpuSync();
    return 7;
}
/* localdecomp:end func_0012CB88 */
