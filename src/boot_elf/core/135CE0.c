#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
int func_00135DC8(int x);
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

/* localdecomp:start func_00135CE0 */
/* Returns the first word of the decoder's work area, which the decode loop sets to 1 when the
   sequence has ended. */
s32 func_00135CE0(u8 *mpeg) {
    return *(s32 *)(*(u8 **)(mpeg + 0x40));
}
/* localdecomp:end func_00135CE0 */

/* localdecomp:start func_00135CF0 */
/* Returns 1 when the work area's count of decoded pictures is zero, that is, no reference
   picture is held yet. */
s32 func_00135CF0(void *mpeg) {
    u8 *work = *(u8 **)((u8 *)mpeg + 0x40);
    return *(s32 *)(work + 4) == 0;
}
/* localdecomp:end func_00135CF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135D00);

/* localdecomp:start func_00135D08 */
#include "cpu.h"
typedef s32 (*CallbackFn_135D08)();
typedef struct {
    CallbackFn_135D08 fn;
    s32 arg;
    void *gp;
} Callback_135D08;
typedef struct {
    u8 pad[0xC];
    Callback_135D08 callbacks[1];
} Table_135D08;
typedef struct {
    u8 pad[0x40];
    Table_135D08 *table;
} Handle_135D08;

/* Installs a callback and its argument in the decoder's callback slot `index`, saving the
   current $gp to run it with. Returns the callback that was there before. */
CallbackFn_135D08 func_00135D08(Handle_135D08 *handle, s32 index, CallbackFn_135D08 callback, s32 arg) {
    Table_135D08 *table = handle->table;
    CallbackFn_135D08 old = table->callbacks[index].fn;
    table->callbacks[index].fn = callback;
    table->callbacks[index].arg = arg;
    table->callbacks[index].gp = CpuGetGp();
    return old;
}
/* localdecomp:end func_00135D08 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135D40);

LINKER_REMNANT("asm/boot_elf/remnants", func_00135D48);

/* localdecomp:start func_00135D50 */
#include "cpu.h"
typedef struct {
    s32 (*fn)();
    s32 arg;
    void *gp;
} E_135D50_00135D50;
typedef struct {
    u8 pad[0xC];
    E_135D50_00135D50 e[1];
} T_135D50_00135D50;
typedef struct {
    u8 pad[0x40];
    T_135D50_00135D50 *x40;
} S_135D50_00135D50;

/* Calls the callback registered for the event type in the first word of `callback_data`, with
   the $gp it was registered with. Returns the callback's result, or 0 if there is none. */
s32 func_00135D50(s32 mpeg, s32 *callback_data)
{
    S_135D50_00135D50 *handle = (S_135D50_00135D50 *)mpeg;
    T_135D50_00135D50 *work;
    void *saved_gp;
    s32 (*callback)();
    s32 result = 0;

    if (handle != 0) {
        work = handle->x40;
        if (work != 0) {
            callback = work->e[*callback_data].fn;
            if (callback != 0) {
                saved_gp = CpuSwapGp(work->e[*callback_data].gp);
                result = callback(mpeg, callback_data, work->e[*callback_data].arg);
                CpuSwapGp(saved_gp);
            }
        }
    }
    return result;
}
/* localdecomp:end func_00135D50 */

/* localdecomp:start func_00135DC8 */
#include "cpu.h"
typedef struct {
    u8 pad0[0x18];
    s32 (*fn)(int, s32 *, s32);
    s32 pad1C;
    s32 gp;
} T_135DC8_00135DC8;

/* Calls the callback in slot 1 with an event of type 1; the decoder does this when the IPU is
   waiting for more input. Always returns 1. */
int func_00135DC8(int mpeg) {
    s32 callback_data[8];
    callback_data[0] = 1;
    if (mpeg != 0) {
        T_135DC8_00135DC8 *work = *(T_135DC8_00135DC8 **)(mpeg + 0x40);
        if (work != 0) {
            s32 (*callback)(int, s32 *, s32) = work->fn;
            if (callback != 0) {
                void *saved_gp;
                s32 result;
                void *previous_gp;
                saved_gp = CpuSwapGp((void *)work->gp);
                result = callback(mpeg, callback_data, *(s32 *)((u8 *)work + callback_data[0] * 12 + 0x10));
                previous_gp = CpuSwapGp(saved_gp);
            }
        }
    }
    return 1;
}
/* localdecomp:end func_00135DC8 */
