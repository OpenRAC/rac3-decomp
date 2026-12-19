#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00141AE0 */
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

extern u32 func_0013FF08();
extern void func_00142280();
extern void func_00142078();

void func_00141AE0(S_134460 *p)
{
    s32 tr;
    s32 flag;
    s32 prev;

    tr = func_0013FF08(p, 10);
    p->f160 = func_0013FF08(p, 3);
    func_0013FF08(p, 16);
    if (p->f160 == 2 || p->f160 == 3) {
        p->f164 = func_0013FF08(p, 1);
        p->f168 = func_0013FF08(p, 3);
    }
    if (p->f160 == 3) {
        p->f16C = func_0013FF08(p, 1);
        p->f170 = func_0013FF08(p, 3);
    }
    while (func_0013FF08(p, 1) != 0) {
        func_00142280(p, 8);
    }
    func_00142078(p);
    flag = 0;
    prev = 0;
    if (p->f160 != 3 && tr != 0) {
        if (tr < 0) {
            flag = p->f864 == 0;
        }
        p->f864 = 0;
        prev = tr;
    }
    p->f1BC = p->f85C + tr;
    if (flag && prev >= tr) {
        p->f1BC += 0x400;
    }
    p->f860 = (p->f860 < p->f1BC) ? p->f1BC : p->f860;
}
/* localdecomp:end func_00141AE0 */

/* localdecomp:start func_00141C28 */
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
extern char D_001B6630[];
extern char D_001B6658[];
int func_0013FF08_00141C28(void *s, int n);
extern s32 func_00147778();

void func_00141C28(S_1345A8 *s)
{
    u32 v;
    u32 plid;
    u32 hext;
    u32 vext;
    u32 brext;
    u32 vbvext;

    s->f858 = 1;
    *(u32 *)0x10002010 &= ~0x800000;
    v = (u32)func_0013FF08_00141C28(s, 0x1C);
    brext = (v >> 1) & 0xFFF;
    s->f150 = (v >> 17) & 3;
    vext = (v >> 13) & 3;
    hext = (v >> 15) & 3;
    if (s->f150 != 1) {
        func_00147778(s, D_001B6630);
    }
    s->f14C = (v >> 19) & 1;
    plid = v >> 20;
    vbvext = (u32)func_0013FF08_00141C28(s, 0x10) >> 8;
    if (plid != 0x48 && plid != 0x58 && plid != 0x44) {
        func_00147778(s, D_001B6658);
    }
    s->f134 = (hext << 12) | (s->f134 & 0xFFF);
    s->f138 = (vext << 12) | (s->f138 & 0xFFF);
    s->f144 += brext << 18;
    s->f148 += vbvext << 10;
}
/* localdecomp:end func_00141C28 */

/* localdecomp:start func_00141D68 */
/* libmpeg: sequence extension flags (two IPU setup commands, two checks); 2.9-ee-991111 */
typedef struct {
    u8 pad0[0x828];
    s32 x828;           /* 0x828 */
    u32 x82C;           /* 0x82C */
    u8 pad830[0x850 - 0x830];
    u32 x850;           /* 0x850 */
    u32 x854;           /* 0x854 */
} S_1346E8;

extern u32 func_0013FF08();
extern void func_00142248_00141AE0(S_1346E8 *);
extern s32 func_00147778();
extern char D_001B6678[];
extern char D_001B66A0[];

static __inline__ void cmd_1346E8(S_1346E8 *p, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    p->x82C = cmd & 0xF0000000;
    if (p->x82C == 0x20000000 || p->x82C == 0x30000000 || p->x82C == 0x40000000) {
        p->x828 = 0;
    } else {
        p->x828 = 1;
    }
}

void func_00141D68(S_1346E8 *p) {
    if ((p->x850 = func_0013FF08(p, 1)) != 0) {
        func_00142248_00141AE0(p);
        cmd_1346E8(p, 0x50000000);
        func_00142248_00141AE0(p);
    }
    if ((p->x854 = func_0013FF08(p, 1)) != 0) {
        func_00142248_00141AE0(p);
        cmd_1346E8(p, 0x58000000);
        func_00142248_00141AE0(p);
    }
    if (func_0013FF08(p, 1) != 0) {
        func_00147778(p, D_001B6678);
    }
    if (func_0013FF08(p, 1) != 0) {
        func_00147778(p, D_001B66A0);
    }
}
/* localdecomp:end func_00141D68 */
