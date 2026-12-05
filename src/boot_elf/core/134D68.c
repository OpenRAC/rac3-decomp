#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_00134D68(void *s);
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

/* localdecomp:start func_00134D68 */
void func_00134D68(void *a) {
    s32 v;
    func_00134BC8(a);
    v = (-(*(volatile s32 *)0x10002020 & 7)) & 7;
    if (v != 0) {
        func_00134C00(a, v);
        return;
    }
}
/* localdecomp:end func_00134D68 */

/* localdecomp:start func_00134DB8 */
extern u32 func_00132888();

typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} S_134DB8;

void func_00134DB8(S_134DB8 *p) {
    func_00132888(p, 3);
    if (func_00132888(p, 1)) {
        func_00132888(p, 8);
        func_00132888(p, 8);
        p->f154 = func_00132888(p, 8);
    }
    p->f158 = func_00132888(p, 14);
    func_00132888(p, 1);
    p->f15C = func_00132888(p, 14);
}
/* localdecomp:end func_00134DB8 */

/* localdecomp:start func_00134E48 */
u32 func_00134E48(void *s) {
    func_00132888(s, 1);
    func_00132888(s, 8);
    func_00132888(s, 1);
    func_00132888(s, 7);
    func_00132888(s, 1);
    func_00132888(s, 0x14);
    func_00132888(s, 1);
    func_00132888(s, 0x16);
    func_00132888(s, 1);
    return func_00132888(s, 0x16);
}
/* localdecomp:end func_00134E48 */

/* localdecomp:start func_00134EE0 */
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

void func_00134EE0(S_134EE0 *p)
{
    s32 n;
    s32 i;

    if (p->f14C != 0) {
        if (p->f194 != 0) {
            n = p->f188 ? 3 : 2;
        } else {
            n = 1;
        }
    } else {
        if (p->f184 != 3) {
            n = 1;
        } else {
            n = p->f194 ? 3 : 2;
        }
    }
    for (i = 0; i < n; i++) {
        p->hoff[i] = func_00132888(p, 16);
        func_00132888(p, 1);
        p->voff[i] = func_00132888(p, 16);
        func_00132888(p, 1);
    }
}
/* localdecomp:end func_00134EE0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00134FD4);
