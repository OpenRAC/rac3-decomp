#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0011F0A0(s32);
extern s32 func_0011F9A8(s32);
extern s32 func_0011F940(s32);
extern s32 func_0011EB50(s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 func_00124920(void);
extern void func_00124970_00133BB8(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} S_133C58;
void func_00134D68(void *s);
void func_00134D60(void *s);
int func_00132970(void *s, int n);
int func_00132888_00133C58(void *s, int n);
void func_00134C00_00133C58(void *s, int n);
int func_00132428(void *s);
void func_0013A150(void *s, char *fmt, int x);
extern s32 func_0013A0F8();
extern char D_00151DF8[];
extern char D_00151E20[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} Fb_133DF8;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    Fb_133DF8 fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} S_133DF8;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    S_133DF8 *q;
} H_133DF8;
extern void func_00136000();
extern u32 func_00136010();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} S_134460;
extern u32 func_00132888();
extern void func_00134C00();
extern void func_001349F8();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} S_1345A8;
extern char D_00151E60[];
extern char D_00151E88[];
int func_00132888_001345A8(void *s, int n);
extern s32 func_0013A0F8();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} S_1346E8;
extern u32 func_00132888();
extern void func_00134BC8(S_1346E8 *);
extern s32 func_0013A0F8();
extern char D_00151EA8[];
extern char D_00151ED0[];
typedef struct { u8 pad[0x878]; s32 x878; } S_1349F8;
typedef struct { void (*f[11])(S_1349F8 *); } T_1349F8;
extern void func_00134D68_001349F8(S_1349F8 *);
extern void func_00134D60_001349F8(S_1349F8 *);
extern void func_00134C00_001349F8(S_1349F8 *, s32);
extern s32 func_00132970_001349F8(S_1349F8 *, s32);
extern u32 func_00132888_001349F8(S_1349F8 *, s32);
extern u8 D_00151FB8[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_134C08;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134C08;
extern void func_00134D68_00134C08();
extern void func_00134C00();
extern s32 func_00132970_00134C08();
extern u32 func_00132888();
extern void func_00134110();
extern void func_001343C0();
extern void func_00134460();
extern s32 func_00135D50(s32, s32 *);
extern u32 func_00132888();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} S_134DB8;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} S_134EE0;
extern u32 func_00132888();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} G_1350A8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    G_1350A8 g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} D_1350A8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    D_1350A8 *f40;
} M_1350A8;
extern char D_00152058[];
extern char D_00152008[];
extern char D_00152030[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_0013A0F8();
extern s32 func_0013A150_001350A8(void *, char *, ...);
extern void func_00135FD8();
extern u32 func_00136010();
extern void func_00134FD8();
extern s32 func_00135C60();
extern s32 func_00135E88();
extern s32 func_00135FF0();
extern s32 func_00136080();
extern s32 func_001360A8();
typedef struct { u8 pad[0xC4]; s32 xC4; u8 pad2[0x24]; s32 xEC; s32 xF0; s32 xF4; s32 xF8; } T_135C10;
typedef struct { u8 pad[0x40]; T_135C10 *x40; } S_135C10;
extern void func_001353A8(S_135C10 *);
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 pC[0x98 - 0xC];
    s32 x98;
    u8 p9C[0xC0 - 0x9C];
    s32 xC0;
    u8 pC4[0x128 - 0xC4];
    s32 x128;
    u8 p12C[0x858 - 0x12C];
    s32 x858;
    u8 p85C[0x878 - 0x85C];
    s32 x878;
} S_135C60;
typedef struct {
    u8 p0[8];
    s32 x8;
    u8 pC[0x40 - 0xC];
    S_135C60 *x40;
} A_135C60;
extern void func_001352E0(S_135C60 *);
typedef struct { u8 pad[0x184]; s32 x184; } T_135E40;
typedef struct { u8 pad[0x40]; T_135E40 *x40; } S_135E40;
extern void func_00135818(S_135E40 *, s32, s32);
extern void func_00135988(S_135E40 *, s32, s32);
typedef struct { u8 pad[0x28]; s32 x28; } C_135E88;
typedef struct { u8 pad[0x1C8]; C_135E88 *a0; C_135E88 *b0; u8 p1[8]; C_135E88 *a1; C_135E88 *b1; u8 p2[8]; C_135E88 *a2; C_135E88 *b2; } T_135E88;
typedef struct { u8 pad[0x40]; T_135E88 *x40; } S_135E88;
typedef struct {
    u8 pad[0x28];
    s32 x28;
} Pic_135F08;
typedef struct {
    u8 pad[0x130];
    s32 x130;
    u8 pad134[0x50];
    s32 x184;
    u8 pad188[0x48];
    Pic_135F08 *x1D0;
    u8 pad1D4[0xC];
    Pic_135F08 *x1E0;
    u8 pad1E4[0xC];
    Pic_135F08 *x1F0;
} Dec_135F08;
extern char D_00152138[];
extern char D_00152158[];
extern s32 func_0013A0F8();
extern s32 func_00131398(Dec_135F08 *);
typedef struct { u32 x0; u32 x4; u32 x8; } S_136010;
extern s32 func_0013A0F8();
extern char D_00152178[];
typedef struct { u8 pad[0x40]; u8 *x40; } S_136080;
extern void func_0013A280(u8 *);
typedef struct { u8 pad[0x40]; u8 *x40; } S_1360A8;
extern void func_0013A368(u8 *);
typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} S_1360D0;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} In_1360D0;
int func_00124920(void);
int func_00124970(void);
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
} In_136620;
typedef struct {
    long a;
    long b;
    long c;
} TS_136620;
typedef struct {
    u8 pad0[0x10];
    TS_136620 ts[2];
} Out_136620;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    Out_136620 *f868;
} S_136620;
extern char D_00152198[];
int func_00121718(char *buf, int n, const char *fmt, ...);
void func_00136D50();
void func_001360D0();
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    u8 padC[0xC0 - 0xC];
    int fC0;
    u8 padC4[0x128 - 0xC4];
    int f128;
    u8 pad12C[0x130 - 0x12C];
    int f130;
    u8 pad134[0x184 - 0x134];
    int f184;
    u8 pad188[0x1CC - 0x188];
    int f1CC;
    u8 pad1D0[0x1DC - 0x1D0];
    In_136620 *f1DC;
    u8 pad1E0[0x1EC - 0x1E0];
    In_136620 *f1EC;
} S_136A40;
typedef struct {
    u8 pad0[8];
    int f8;
    u8 padC[0x40 - 0xC];
    S_136A40 *f40;
} O_136A40;
extern char D_001521C8[];
extern void func_00136360(S_136A40 *s, int a, int b);
void func_00136620(S_136620 *s, In_136620 *a1, In_136620 *a2, int n);
typedef struct {
    u8 pad0[0x108];
    s32 f108;
    u8 pad10C[0x160 - 0x10C];
    s32 f160;
    u8 pad164[0x184 - 0x164];
    s32 f184;
    u8 pad188[0x1C8 - 0x188];
    s32 f1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 f1D4;
    u8 pad1D8[0x1D8 - 0x1D8];
    s32 f1D8;
    u8 pad1DC[0x1E4 - 0x1DC];
    s32 f1E4;
    u8 pad1E8[0x1E8 - 0x1E8];
    s32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s32 f1F4;
} S_136B00;

/* localdecomp:start func_00136B90 */
typedef struct Ipu_00136B90 {
    volatile s32 done;
    s32 err;
    s32 size;
    s32 addr;
    s32 n;
} Ipu_00136B90;
typedef struct Mp_00136B90 {
    u8 pad0[0x868];
    void *f868;
} Mp_00136B90;
extern s32 func_0011EB40();
extern void func_00137228();
extern char D_001521E8[];

/* Color-converts `mb_count` macroblocks with the IPU into the buffer at `out_addr`, in runs of
   1023 macroblocks driven by the output DMA's interrupt handler, and runs callback 4 while it
   waits. */
void func_00136B90(Mp_00136B90 *mp, u32 out_addr, s32 mb_count)
{
    s32 callback_data[8];
    Ipu_00136B90 transfer;
    s32 handler_id;
    s32 interrupts_were_on;

    transfer.n = mb_count / 0x3FF + 1;
    transfer.size = mb_count;
    transfer.addr = (out_addr + 0xFFC00) & 0xFFFFFFF;
    transfer.err = 0;
    transfer.done = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    handler_id = func_0011EB40(3, func_00137228, 0, &transfer);
    *(volatile u32 *)0x1000E010 = 8;
    func_0011F9A8(3);
    interrupts_were_on = func_00124920();
    {
        volatile u32 *madr = (volatile u32 *)0x1000B010;
        volatile u32 *qwc = (volatile u32 *)0x1000B020;
        volatile u32 *chcr = (volatile u32 *)0x1000B000;
        *madr = out_addr & 0xFFFFFFF;
        *qwc = 0xFFC0;
        *chcr = 0x100;
    }
    if (interrupts_were_on) {
        func_00124970();
    }
    *(volatile u32 *)0x10002000 = 0x700003FF;
    callback_data[0] = 4;
    func_00135D50((s32)mp->f868, callback_data);
    while (transfer.done < transfer.n) {
    }
    if (transfer.err) {
        func_0013A0F8(mp, D_001521E8);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    func_0011F940(3);
    func_0011EB50(3, handler_id);
}
/* localdecomp:end func_00136B90 */

/* localdecomp:start func_00136D50 */
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_136D50;
typedef struct {
    u32 size;
    u32 addr;
} Rec_136D50;
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 w;
    s32 h;
} Src_136D50;
typedef struct {
    u8 padEC[0xEC];
    u32 fEC;
    u8 padF0[0x828 - 0xF0];
    s32 f828;
    u32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
} Ctx_136D50;

/* Writes a command to the IPU and records its command code, noting for codes 2, 3 and 4 that the
   flag at f828 is 0 and otherwise 1. */
static inline void cmd_136D50(Ctx_136D50 *ctx, u32 command)
{
    u32 command_code;

    *(volatile u32 *)0x10002000 = command;
    command_code = command & 0xF0000000;
    ctx->f82C = command_code;
    if (command_code == 0x20000000 || command_code == 0x30000000 || command_code == 0x40000000) {
        ctx->f828 = 0;
    } else {
        ctx->f828 = 1;
    }
}
/* Color-converts fewer than 1024 macroblocks in one run: starts the output DMA, issues the IPU
   conversion command and waits for both to finish, running callback 4 meanwhile. */
static inline void csc_136D50(Ctx_136D50 *ctx, u32 out_addr, s32 mb_count)
{
    s32 interrupts_were_on;
    s32 callback_data[8];
    u32 qword_count = (u32)mb_count << 6;

    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000B010 = out_addr & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = qword_count;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (interrupts_were_on) {
        func_00124970();
    }
    cmd_136D50(ctx, mb_count | 0x70000000);
    callback_data[0] = 4;
    func_00135D50(ctx->f868, callback_data);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

/* Converts a whole decoded picture to RGB with the IPU. Resets the IPU command state, feeds the
   macroblocks in by DMA (with an interrupt handler when they need more than one transfer) and
   runs callbacks 2 and 3 before and after. */
void func_00136D50(Ctx_136D50 *ctx, Src_136D50 *src)
{
    extern void func_0011F0A0(s32);
    extern s32 func_0011EB40();
    extern s32 func_0011F9A8(s32);
    extern s32 func_0011F940(s32);
    extern s32 func_0011EB50(s32, s32);
    extern void func_00136B90();
    extern void func_00137370();
    Cb_136D50 callback_data;
    Rec_136D50 input_dma;
    s32 mb_count;
    s32 single_run;
    s32 handler_id;
    s32 interrupts_were_on;
    u32 mask;
    u32 max_qwords;

    callback_data.type = 2;
    mb_count = src->w * src->h;
    func_00135D50(ctx->f868, (s32 *)&callback_data);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    single_run = mb_count < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->f828 = 1;
    ctx->f82C = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    func_0011F0A0(0);
    mask = 0xFFFFFFF;
    input_dma.addr = src->addr & mask;
    input_dma.size = mb_count * 0x18;
    max_qwords = 0xFFFF;
    if (max_qwords < input_dma.size) {
        handler_id = func_0011EB40(4, func_00137370, 0, &input_dma);
        *(volatile u32 *)0x1000E010 = 0x10;
        func_0011F9A8(4);
        interrupts_were_on = func_00124920();
        *(volatile u32 *)0x1000B410 = input_dma.addr;
        *(volatile u32 *)0x1000B420 = max_qwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts_were_on) {
            func_00124970();
        }
        input_dma.addr = (input_dma.addr + 0xFFFF0) & mask;
        input_dma.size = input_dma.size - max_qwords;
        if (single_run) {
            csc_136D50(ctx, ctx->fEC, mb_count);
        } else {
            func_00136B90(ctx, ctx->fEC, mb_count);
        }
        func_0011F940(4);
        func_0011EB50(4, handler_id);
    } else {
        interrupts_were_on = func_00124920();
        *(volatile u32 *)0x1000B410 = src->addr & mask;
        *(volatile u32 *)0x1000B420 = input_dma.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts_were_on) {
            func_00124970();
        }
        input_dma.size = 0;
        if (single_run) {
            csc_136D50(ctx, ctx->fEC, mb_count);
        } else {
            func_00136B90(ctx, ctx->fEC, mb_count);
        }
    }
    callback_data.type = 3;
    func_00135D50(ctx->f868, (s32 *)&callback_data);
}
/* localdecomp:end func_00136D50 */

ASM_FUNC("asm/boot_elf/handwritten", func_00137228);

ASM_FUNC("asm/boot_elf/handwritten", func_00137370);

LINKER_REMNANT("asm/boot_elf/remnants", func_00137444);

LINKER_REMNANT("asm/boot_elf/remnants", func_00137448);
