/* func_L01_004BB4E0 (PAL, 2220 B, 34 places). w12e (2026-12-02): 59 diff at all 34 places (positional,
 * check.py --no-context; the 2 jump-table lui/addiu lines are masked) under the flag line of
 * L01_004BBD90.c, "-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as", with vu0.h
 * vec_add_ab for both vector adds. Needs a FILE CUT: 0x004BB4E0 is 8-aligned and the last function of
 * L01_004BB330.c; L01_004BBD90.c (line 675) would start at 0x004BB4E0, so the draft is self-contained
 * (no context from L01_004BB330.c). Fixes this round (from 521 / 304 under line 675): no volatile:
 * (&D_001D5470)[7] for the byte at 0x1D5477 (precedent src/frontbin/3A2DC8.c); D_001D4BC0 as s32[2]
 * so the [1] load stays out of a delay slot (retail lui/lw at the branch target); sel = arg before the
 * (u32)arg < 7 test (retail move in the beqz slot); a separate local for D_00143950[0xB7] - 1; the
 * global as a typed struct (D_L01_002446C0_004BB4E0); t->slots[t->cur] with no index local; store
 * orders f78/f7C/f68/.8/1.0/0x41/0x60/0x46 and f764/f0/f8/fC/f10/obj/f14/f1C (order searches).
 * Left (all the diff): retail computes srl/addu of cnt / 2 in the join block before `beqz saved`
 * (the sra stays in the f744 arm), which puts the T base in $a1 and swaps i/ptr regs in the while
 * loop. sched1 regions are single blocks here (loops), and MR PRE needs partial availability, so only
 * loop.c can do this: a test wrapping the if/else in a real loop (do { } while (t->f84 != 0))
 * hoisted exactly srl+addu (not the sra) with `cur = cnt / 2`. So the original probably has a loop
 * around the saved/else selection whose back edge is gone in retail (threaded/removed after
 * loop.c). Not found: do { } while (0), for(;;) { ...; break; } are phony for loop.c (no hoist);
 * cnt / 2 forms (half local at the join, count reload, >> 1), arm orders, cnt load placement. */
#include "common.h"

/* localdecomp:start func_L01_004BB4E0 */
#include "vu0.h"
typedef int Q_004BB4E0 __attribute__((mode(TI)));
typedef struct {
    s32 id;
    u8 b4;
    u8 pad5[15];
} Slot_004BB4E0;
typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    u8 pad20[8];
    u8 *obj;
    u8 pad2C[0x38 - 0x2C];
    s32 f38;
    u8 pad3C[8];
    s32 f44;
    u8 pad48[4];
    s32 f4C;
    s32 mode;
    u8 pad54[8];
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6C[0x78 - 0x6C];
    s32 f78;
    s32 f7C;
    s32 cur;
    s32 f84;
    u8 b88;
    u8 b89;
    u8 pad8A[0x9C - 0x8A];
    s32 f9C;
    s32 fA0;
    u8 padA4[0xB0 - 0xA4];
    s32 fB0;
    s32 fB4;
    f32 fB8;
    u8 padBC[0xD0 - 0xBC];
    vu0_v4 pos;
    vu0_v4 rot;
    u8 padF0[0x140 - 0xF0];
    Slot_004BB4E0 slots[76];
    u8 pad730[0x10];
    s32 count;
    s32 f744;
    u8 pad748[0x758 - 0x748];
    u8 b758;
    u8 pad759[7];
    s32 f760;
    s32 f764;
} T_004BB4E0;
extern T_004BB4E0 D_L01_002446C0_004BB4E0;
extern u32 D_001D54D0;
__asm__(".extern D_001D54D0, 16");
extern void func_L01_004BB330(void);
extern u8 D_00143950[];
extern s16 D_001426A0[];
extern u8 D_001D5470;
extern s32 D_001D4BC0[2];
extern s16 D_0016C690[];
extern u8 D_001426E0[];
extern u8 D_00142CA0[];
extern s32 D_001427F0[];
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[][240];
extern f32 D_L01_001E0FD0;
extern s32 D_L01_001E0FE0;
extern s32 D_L01_001E0FE4;
extern s32 D_L01_001E0FE8;
extern s32 D_L01_001E0F84;
extern s32 D_L01_001E0F90;
extern s32 D_L01_001E0F94;
extern s32 D_L01_001E0FD4;
extern s32 D_L01_001E0FD8;
extern s32 D_L01_001E0FDC;
extern s32 D_L01_001DAC50;
extern f32 D_L01_001DAC54;
extern f32 D_L01_001DAC58;
extern s32 D_L01_001DABA4;
extern s32 D_L01_001DABA8;
extern s32 D_L01_001DABD4;
extern s32 D_L01_001DABE0;
extern s32 D_L01_001D7BE0;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001DF950;
extern s32 D_L01_001DF958;
__asm__(".extern D_L01_001E0FDC, 4");
__asm__(".extern D_L01_001DAC50, 4");
__asm__(".extern D_L01_001DAC54, 4");
__asm__(".extern D_L01_001DAC58, 4");
__asm__(".extern D_L01_001DABA4, 4");
__asm__(".extern D_L01_001DABA8, 4");
__asm__(".extern D_L01_001DABD4, 4");
__asm__(".extern D_L01_001DABE0, 4");
__asm__(".extern D_L01_001DF958, 4");
extern u8 D_L01_001DAC00[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC10[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC30[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC40[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAC00, 8");
__asm__(".extern D_L01_001DAC10, 8");
__asm__(".extern D_L01_001DAC30, 8");
__asm__(".extern D_L01_001DAC40, 8");
extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001E2A40[];
extern s32 D_L01_001EA940[];
extern u8 D_L01_001F1AD0[];
extern u8 D_001A4BE0[];
extern void func_0038CB78(void *, s32, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);
extern void func_L01_004C2548(void);
extern void func_L01_004C4380(void);
extern void func_L01_004C3910(void);
extern void func_L01_004C4FE8(void);
extern void func_0013C1A0(s32);
extern void func_L01_0045F328(s32);
extern void func_0013B620(void);
extern void func_L01_004BAA20(s32);
extern void func_L01_004BAFB8(void);
extern void func_L01_004BB140(void);
extern void func_L01_0041FE30(void);
extern void func_003E54E0(s32);
extern void func_L01_0047B798(s32, s32);
extern void func_L01_0047B820(s32, s32);
extern void func_L01_0047B9B8(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0041A6E0(void);
extern void func_L01_005108C0(s32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, s32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_00384D88(void);

void func_L01_004BB4E0(s32 arg) {
    vu0_v4 sp0;
    vu0_v4 sp10;
    vu0_v4 sp20;
    vu0_v4 sp30;
    u8 *o2;
    u8 *rec;
    u8 saved;
    s32 savedId;
    s32 sel;
    s32 mode;
    s32 cnt;
    T_004BB4E0 *t;
    s32 base;
    s32 i;
    s32 id;
    s32 v;
    s32 lv;
    Q_004BB4E0 q;

    saved = D_L01_002446C0_004BB4E0.b758;
    savedId = D_L01_002446C0_004BB4E0.f760;
    func_0038CB78(&D_L01_002446C0_004BB4E0, 0, 0x790);
    if (*(s32 *)D_00143950 != 0) {
        D_L01_001E0FD0 = 1.0769230f;
    } else {
        D_L01_001E0FD0 = 1.0f;
    }
    D_L01_001DABA4 = (&D_001D5470)[7];
    D_L01_001DABD4 = D_001426A0[0];
    D_L01_002446C0_004BB4E0.f60 = 0;
    (&D_001D5470)[7] = 0;
    sel = arg;
    if ((u32)arg < 7) {
        D_L01_002446C0_004BB4E0.f60 = 1;
        if (arg == 4) {
            D_L01_002446C0_004BB4E0.f5C = 1;
            sel = 0;
        }
        arg = (s32)func_003C24B0(0xB, 0x80);
        *(s16 *)(((u8 *)arg) + 0x32) = 0x40;
        *(u16 *)(((u8 *)arg) + 0x34) |= 0x80;
        if (D_00143950[0xAD] != 0) {
            *(Q_004BB4E0 *)&sp0 = *(Q_004BB4E0 *)D_L01_001DAC10;
        } else {
            *(Q_004BB4E0 *)&sp0 = *(Q_004BB4E0 *)D_L01_001DAC00;
        }
        sp0.z = -sp0.z;
        vec_add_ab(((u8 *)arg) + 0x10, &D_L01_001E29C0, &sp0);
        qzero(((u8 *)arg) + 0xF0);
        *(f32 *)(((u8 *)arg) + 0xF8) = 3.1415927f;
        func_003C7C38(((u8 *)arg));
        D_L01_002446C0_004BB4E0.f60 = 1;
        D_L01_002446C0_004BB4E0.f744 = 0;
        ((u8 *)arg)[0x20] = 3;
        switch (sel) {
        case 0:
            D_L01_002446C0_004BB4E0.f744 = 0;
            D_L01_002446C0_004BB4E0.mode = 0;
            func_L01_004C2548();
            break;
        case 2:
            D_L01_002446C0_004BB4E0.mode = 2;
            D_L01_002446C0_004BB4E0.fB8 = -1.5707964f;
            D_L01_002446C0_004BB4E0.fB0 = 0;
            D_L01_002446C0_004BB4E0.fB4 = 0;
            D_L01_002446C0_004BB4E0.fA0 = 0;
            func_L01_004C4380();
            break;
        case 3:
            D_L01_002446C0_004BB4E0.mode = 3;
            func_L01_004C3910();
            break;
        case 5:
            D_L01_002446C0_004BB4E0.mode = 5;
            D_L01_001DABA8 = D_L01_001D7BE0;
            func_L01_004C4FE8();
            break;
        case 6:
            D_L01_002446C0_004BB4E0.f744 = 1;
            D_L01_002446C0_004BB4E0.mode = 0;
            func_L01_004C2548();
            break;
        }
    } else {
        if (*(s16 *)(((u8 *)arg) + 0xAA) == 0xB) {
            v = *(s32 *)(*(u8 **)(((u8 *)arg) + 0x68) + 0x94);
            if (v == 0) {
                D_L01_002446C0_004BB4E0.mode = 0;
                func_L01_004C2548();
            } else if (v == 4) {
                D_L01_002446C0_004BB4E0.mode = 2;
                func_L01_004C4380();
            } else if (v == 2) {
                D_L01_002446C0_004BB4E0.mode = 3;
                func_L01_004C3910();
            } else if (v == 5) {
                D_L01_002446C0_004BB4E0.mode = 5;
                func_L01_004C4FE8();
            } else if (v == 3) {
                D_L01_002446C0_004BB4E0.mode = 0;
                D_L01_002446C0_004BB4E0.f744 = 1;
                func_L01_004C2548();
            }
        } else if (*(s16 *)(((u8 *)arg) + 0xAA) == 0x1D99) {
            D_L01_002446C0_004BB4E0.obj = ((u8 *)arg);
            D_L01_002446C0_004BB4E0.mode = 2;
            func_L01_004C4380();
        }
    }
    if (D_L01_001DABE0 != -1) {
        D_L01_002446C0_004BB4E0.mode = D_L01_001DABE0;
    }
    lv = D_00143950[0xB7] - 1;
    D_L01_002446C0_004BB4E0.b88 = 0;
    D_L01_002446C0_004BB4E0.b89 = 0;
    D_L01_002446C0_004BB4E0.f38 = (D_L01_002446C0_004BB4E0.mode == 0) ? 2 : 6;
    D_L01_002446C0_004BB4E0.f44 = lv;
    if (lv < 0) {
        D_L01_002446C0_004BB4E0.f44 = 0;
    }
    D_L01_002446C0_004BB4E0.f78 = -1;
    D_L01_002446C0_004BB4E0.f7C = -1;
    D_L01_002446C0_004BB4E0.f68 = -1;
    D_L01_001DAC54 = 0.8f;
    D_L01_001DAC58 = 1.0f;
    D_L01_001E0FE0 = 0x41;
    D_L01_001E0FE4 = 0x60;
    D_L01_001E0FE8 = 0x46;
    D_L01_002446C0_004BB4E0.f64 = 0;
    D_L01_002446C0_004BB4E0.cur = 0;
    D_L01_001E0F90 = 0;
    D_L01_002446C0_004BB4E0.f84 = 0;
    D_L01_001E0F94 = 0;
    D_L01_001E0F84 = 0;
    D_L01_001DAC50 = 0;
    D_L01_001E0FD4 = 0;
    D_L01_001E0FD8 = 0;
    D_L01_001E0FDC = 0;
    func_0013C1A0(0x4D);
    func_L01_0045F328(0);
    func_0013B620();
    mode = D_L01_002446C0_004BB4E0.mode;
    if (mode == 0) {
        func_L01_004BAA20(0);
    } else if (mode == 3) {
        func_L01_004BAFB8();
        D_001426E0[0x75] |= D_001426E0[0x3E];
    } else if (mode == 2) {
        func_L01_004BB330();
    } else if (mode == 5) {
        func_L01_004BB140();
    }
    cnt = D_L01_002446C0_004BB4E0.count;
    if (saved != 0) {
        D_L01_002446C0_004BB4E0.cur = 0;
        for (i = 0; i < D_L01_002446C0_004BB4E0.count; i++) {
            if (D_L01_002446C0_004BB4E0.slots[i].id == savedId) {
                D_L01_002446C0_004BB4E0.cur = i;
                break;
            }
        }
    } else {
        mode = D_L01_002446C0_004BB4E0.mode;
        if (mode == 3 || mode == 5) {
            D_L01_002446C0_004BB4E0.cur = 0;
        } else if (D_L01_002446C0_004BB4E0.f744 == 0) {
            i = 0;
            while (i < cnt && D_L01_002446C0_004BB4E0.slots[i].b4 == 0) {
                D_L01_002446C0_004BB4E0.cur = i;
                i++;
            }
        } else {
            D_L01_002446C0_004BB4E0.cur = cnt / 2;
        }
    }
    t = &D_L01_002446C0_004BB4E0;
    func_L01_0041FE30();
    func_003E54E0(0);
    if (t->mode == 0) {
        if (t->slots[t->cur].b4 == 1) {
            id = t->slots[t->cur].id;
            rec = D_L01_002C5600[D_001425C0[id]];
            if (rec[0] != 0 && D_00142CA0[id] != 0) {
                func_L01_0047B798(*(u16 *)(rec + 0x38), 0);
                func_L01_0047B820(D_001427F0[id], *(u16 *)(D_L01_002C5600[D_001425C0[id]] + 0x8A));
                func_L01_0047B9B8(id);
            }
        }
    }
    base = D_L01_001EA940[4] + 0x60000;
    D_L01_002446C0_004BB4E0.f764 = D_L01_001E2A40[0x27D];
    D_L01_002446C0_004BB4E0.f0 = 0;
    D_L01_002446C0_004BB4E0.f8 = 0;
    D_L01_002446C0_004BB4E0.fC = 1;
    D_L01_002446C0_004BB4E0.f10 = base;
    D_L01_002446C0_004BB4E0.obj = ((u8 *)arg);
    D_L01_002446C0_004BB4E0.f14 = D_L01_001EA940[3] + 0x60000;
    D_L01_002446C0_004BB4E0.f1C = base + D_001D4BC0[0] * D_001D4BC0[1] * 4;
    func_003A52A0(3, 0x11, ((u8 *)arg));
    D_L01_002446C0_004BB4E0.f4C = D_001D54D0;
    D_L01_002446C0_004BB4E0.f9C = D_0016C690[10];
    func_L01_0041A6E0();
    D_L01_001D6694 = 5;
    D_L01_001DF950 = 0;
    D_L01_001DF958 = 0;
    if (D_L01_002446C0_004BB4E0.f5C == 0) {
        if (D_L01_002446C0_004BB4E0.f60 == 0) {
            D_001A4BE0[0x25ED] = 1;
            D_001A4BE0[0x25E5] = 1;
            func_L01_005108C0(0);
        }
    }
    if (D_L01_002446C0_004BB4E0.f60 == 0) {
        if (D_00143950[0xAD] != 0) {
            func_0038D000(&D_L01_002446C0_004BB4E0.pos, D_L01_001DAC10, D_L01_002446C0_004BB4E0.obj + 0xC0);
        } else {
            func_0038D000(&D_L01_002446C0_004BB4E0.pos, D_L01_001DAC00, D_L01_002446C0_004BB4E0.obj + 0xC0);
        }
        vec_add_ab(&D_L01_002446C0_004BB4E0.pos, &D_L01_002446C0_004BB4E0.pos, D_L01_002446C0_004BB4E0.obj + 0x10);
        D_L01_002446C0_004BB4E0.rot.z = func_0038DAB8(*(f32 *)(D_L01_002446C0_004BB4E0.obj + 0xF8), 3.1415927f);
        if (D_L01_001D673C != 0) {
            o2 = D_L01_002446C0_004BB4E0.obj;
            *(Q_004BB4E0 *)&sp10 = *(Q_004BB4E0 *)(o2 + 0xC0);
            *(Q_004BB4E0 *)&sp20 = *(Q_004BB4E0 *)(o2 + 0xD0);
            *(Q_004BB4E0 *)&sp30 = *(Q_004BB4E0 *)(o2 + 0xE0);
            func_003C5180(&D_L01_002446C0_004BB4E0.pos, &sp0, 1);
            func_L01_004515D8(&sp10, &sp0, 0);
            func_0038D890(&sp10, &sp10, &sp30, 3.1415927f);
            func_0038D890(&sp20, &sp20, &sp30, 3.1415927f);
            func_003C48A8(&sp10, &D_L01_002446C0_004BB4E0.rot);
        }
        func_L01_003EB438(0, &D_L01_002446C0_004BB4E0.pos, &D_L01_002446C0_004BB4E0.rot, 1, 0, 0);
        sp0 = D_L01_002446C0_004BB4E0.pos;
        if (D_L01_002446C0_004BB4E0.mode == 2) {
            sp0.y += 5.0f;
        }
        func_L01_003EB350(0, &sp0);
        func_L01_003EB3C0(0, &D_L01_002446C0_004BB4E0.rot);
        D_L01_001E2A40[0x27D] = 0;
        func_00384D88();
    }
    func_0038D000(D_L01_001F1AD0, D_L01_001DAC30, D_L01_002446C0_004BB4E0.obj + 0xC0);
    q = *(Q_004BB4E0 *)D_L01_001DAC40;
    qzero(D_L01_001F1AD0 + 0x10);
    qzero(D_L01_001F1AD0 + 0x20);
    *(Q_004BB4E0 *)(D_L01_001F1AD0 - 0x10) = q;
}
/* localdecomp:end func_L01_004BB4E0 */
