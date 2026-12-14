#include "common.h"

/* NTSC-U counterpart of func_L09_00316710 (src/levels/09_tyhrranosis/L09_00316710.c): 0x53 -> 0x64, the
   0x11 sound's last argument 8 -> 10, 0.06 -> 0.05, and the timer test reads D_001D4C38 as it is (PAL scales it
   by 5/6 first) against 216000 (PAL 180000) */

/* localdecomp:start func_L09_00316408 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct VT_316710 {
    void (*f0)(void);
    u8 pad4[0x24];
    void (*f28)(u8 *, s32, s32);
    void (*f2C)(u8 *);
    u8 pad30[0x1C];
    s32 (*f4C)(u8 *);
} VT_316710;
typedef struct Z_316710 {
    u8 f0, f1, f2, f3;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10[2];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 f64;
    u8 pad65[7];
    s32 f6C;
    s32 f70;
    s32 f74;
} Z_316710;
typedef struct { u8 pad[0x18]; f32 f18; } F18_316710;
typedef struct { u8 pad[0x6BC]; s32 f6BC; } V_316710;
typedef struct { u8 pad[0x68]; V_316710 *vars; u8 pad6C[0x94]; } M_316710;
typedef struct X_316710 { u8 pad[0x3C]; s16 h3C; u8 pad3E[0xA]; s16 h48; } X_316710;
typedef struct K_316710 { u8 pad[0x18]; u8 f18; u8 f19; u8 pad1A[2]; u8 f1C[4]; u8 pad20[0x1D]; u8 f3D; u8 pad3E[0x94]; u8 fD2; } K_316710;

extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_001A4C60[];
typedef struct { u8 p0[0x80]; u8 f80[0x10]; u8 f90[0x10]; u8 p_a0[0x25C4 - 0xA0]; s32 f25C4; u8 p25C8[0x2850 - 0x25C8]; s32 f2850; } H_316710;
extern H_316710 D_001A4BE0;
extern K_316710 D_001426E0;
/* gcse's hash_expr_1 hashes a SYMBOL_REF by its name, pre_delete makes the reaching registers of the four
 * hoisted high halves in bucket order and global_alloc takes them in regno order: s5, s6, s7, fp. Retail has
 * D_142BA0 in s5, D_143D70 in s6, D_L09_001F2F40 in s7, D_001BBC40 in fp (the PAL file, L09_00316710.c, explains
 * it in full). */
/* FAKEMATCH: D_00142BA0_x (an alias of D_00142BA0) and D_143D70 (not D_00143D70) are spelled for gcse's name hash,
 * which orders the four hoisted highs into retail's registers. */
extern u32 D_00142BA0_x[];
extern s32 D_143D70[]; /* FAKEMATCH: spelling chosen for gcse's name hash (see above) */
extern s16 D_001426A0[];
extern X_316710 D_001CCFD0;
extern s32 D_L09_001F2F40[4];
extern u8 *D_L09_001E011C;
extern u8 *D_L09_001E0200;
extern f32 D_L09_001DFA50;
extern s32 D_L09_001DFC40;
extern u8 *D_L09_0016C580[];
extern u8 *D_U_001DC750;
__asm__(".extern D_U_001DC750, 4");
__asm__(".extern D_U_001D9910, 4");
extern f32 D_U_001D9910;
typedef struct { s32 a; s32 b; } S_DFC10;
extern S_DFC10 D_U_001DFC90;
extern s32 D_001A71A4[];
extern s32 D_001D4C38;
extern s32 D_001A7DD0[];
extern u32 D_001A8090[];
extern u32 D_001A8420[];
extern u32 D_001A8AE0[];
extern u32 D_001A7F28[];
extern u32 D_001A8D08[];
extern s32 D_L09_00236800[4];
extern u8 D_L09_00239CC0[];
extern u8 D_U_001D98A0[8];
extern u8 D_U_001D98B0[8];
extern u8 D_U_001D98C0[8];
extern u8 D_U_001D98D0[8];
extern u8 D_U_001D98E0[8];
extern u8 D_U_001D98F0[8];
extern u8 D_U_001D9900[8];

extern s32 func_0037E0F0(void *, s32, s32);
extern void func_L01_00441FF8(u8 *, s32, s32);
extern void func_L01_00441FB8(u8 *, s32, s32);
extern void func_L01_00442050(u8 *, u8);
extern void func_L01_004AD4A0(void);
extern s32 func_L01_00452EC8(u8 *);
extern void func_L01_00452F40(void *, s32);
extern VT_316710 *func_L01_00438488(s32, s32, s32);
extern s32 func_00388398(void *);
extern void func_L03_003B0340(u8 *);
extern void func_L01_003EAB30(s32);
extern s32 func_L01_003EAB60(s32);
extern s32 func_L01_004A73F8(s32, s32, void *, s32);
extern s32 func_00399F90(void);
extern f32 func_L01_0040C018(void *, void *);
extern void func_00388BD0(void *, void *);
extern void func_003C1130(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
extern void func_L01_00438430(s32);
extern void func_L01_0049FDB0(void *, void *);
extern s32 func_L01_004B6C68(void);
extern void func_L01_004282C0(s32, s32);
extern s32 func_L01_0050FF18(void);
extern void func_L01_00417F60(s32, s32);
extern s32 func_L01_00453210(void *, s32);
extern void func_L01_0045BE58(s32, s32);
extern void func_L09_004C2A38(u8 *, f32, s32, s32, s32);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_L09_003172A8(void);
extern void func_L09_00317478(void);
extern void func_L09_00317498(void *, void *);

static __inline__ s32 game_bit(s32 n) {
    u32 w = D_00142BA0_x[(u32)n >> 2];
    return (w & (1 << (n & 0x1F))) != 0;
}
void func_L09_00316408(u8 *obj) {
    /* FAKEMATCH: vt declared before z, so global_alloc gives z $s1 and vt $s0 as retail */
    VT_316710 *vt;
    Z_316710 *z = *(Z_316710 **)(obj + 0x68);
    u8 *P;
    u8 *pt;
    u8 *q;
    u8 *r;
    s32 s0;
    s32 i;
    s32 act;
    u8 *fl;
    u8 sv20[16] __attribute__((aligned(16)));
    u8 sv30[16] __attribute__((aligned(16)));

    if (z->f24 != -1 && func_0037E0F0(D_001A4C60, z->f24, 0) != 0) {
        z->f2 = 2;
        func_L01_00441FF8(obj, 5, -1);
    }
    switch (obj[0x20]) {
    case 0:
        obj[0x30] = 0xFF;
        D_U_001DC750 = obj;
        z->f3 = 0;
        z->f64 = 0;
        if (z->f50 != -1 && (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) == 0)
            func_L01_004AD4A0();
        func_L01_00441FB8(obj, 1, -1);
        break;
    case 1:
        if (func_L01_00452EC8(obj) != 0) {
            if (z->f50 != -1 && (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) == 0)
                func_L01_004AD4A0();
            if (D_001426E0.f18 != 0) {
                func_L01_00441FB8(obj, 2, -1);
                break;
            }
            z->f30 = 0x64;
        }
        vt = func_L01_00438488(0x1ADD, 0, 0x68);
        if (vt->f4C(D_L09_001E011C + (z->f60 << 8)) != 0 && (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) != 0 &&
            ((M_316710 *)D_L09_001E011C)[z->f60].vars->f6BC == 3)
            vt->f2C(D_L09_001E011C + (z->f60 << 8));
        func_L01_00452F40(obj, z->f0);
        if (z->f0 == 2) {
            if (D_001426E0.f18 == 0) {
                if (func_00388398(&z->f30) == 0)
                    break;
                if (z->f18 != -1) {
                    func_L03_003B0340(D_L09_001E011C + (z->f18 << 8));
                    func_L01_003EAB30(z->fC);
                    func_L01_004A73F8(0x11, 4, 0, 10);
                    D_U_001DFC90.b = 0;
                }
                D_001426E0.f18 = 1;
                func_00399F90();
            } else {
                if (func_L01_003EAB60(z->fC) == 0)
                    break;
                z->f0 = 0;
                vt = (VT_316710 *)(D_L09_001E0200 + (z->f34 << 7));
                D_U_001DFC90.b = 2;
                if (10000.0f < func_L01_0040C018(D_L09_0016C580[0] + 0x10, (u8 *)vt + 0x30)) {
                    *(u128_t *)(D_L09_0016C580[0] + 0x10) = *(u128_t *)((u8 *)vt + 0x30);
                    *(u128_t *)(D_L09_0016C580[0] + 0xF0) = *(u128_t *)((u8 *)vt + 0x70);
                    func_00388BD0(D_L09_0016C580[0] + 0xC0, D_L09_0016C580[0] + 0xF0);
                    D_U_001D9910 = *(f32 *)(D_L09_0016C580[0] + 0x18) + 0.4f;
                    func_003C1130(D_L09_0016C580[0], D_L09_00239CC0, 0, 0, D_U_001D98D0, D_U_001D98E0, D_U_001D98A0, D_U_001D9900, D_U_001D98F0, D_U_001D98B0, D_U_001D98C0);
                }
                func_L01_00441FB8(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (func_L01_00452EC8(obj) != 0) {
            if (D_001426E0.f19 != 0) {
                for (i = 0; i < 2; i++)
                    ((F18_316710 *)(D_L09_001E011C + (z->f10[i] << 8)))->f18 = ((F18_316710 *)(D_L09_001E011C + (z->f10[i] << 8)))->f18 - 20.0f;
                func_L01_00441FB8(obj, 4, -1);
                break;
            }
            {
            s32 j;
            fl = D_001426E0.f1C;
            for (j = 0; j < 4; j++) {
                if (*fl != 0)
                    z->f0++;
                fl++;
            }
            }
        }
        if (z->f8 != -1 && ((M_316710 *)D_L09_001E011C)[z->f8].pad[0x20] == 3) {
            if (z->f64 == 0) {
                vt = func_L01_00438488(0x1ADD, 0, 0x68);
                vt->f28(D_L09_001E011C + (z->f60 << 8), 0, 0);
                z->f64 = 1;
            }
        } else if (z->f64 != 0) {
            vt = func_L01_00438488(0x1ADD, 0, 0x68);
            vt->f2C(D_L09_001E011C + (z->f60 << 8));
            z->f64 = 0;
        }
        func_L01_00452F40(obj, z->f0 + 2);
        if (z->f0 == 4 && z->f1 != 0 && D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x6A && D_001A4BE0.f25C4 != 0x7D) {
            s32 on = game_bit(0x97);
            if (on == 0) {
                if (z->f1C != -1)
                    func_L01_00452F40(D_L09_001E011C + (z->f1C << 8), 1);
            } else {
                /* A named lower bound, as in func_L20_003372C8 (LESSONS: "the lower bound is not a
                 * literal at expand time"). Retail tests `on` again here (beql $v0, $zero). With a
                 * literal (`on`, `on != 0`, `on == 1`, unsigned `on > 0`), cse1 folds the retest
                 * through the jump equivalence of the first test, or (== 1) keeps a bne against 1.
                 * With the bound in a register, cse1/cse2 cannot fold the set-on-less-than (cse.c
                 * find_comparison_args looks through EQ/NE only), and combine, whose LOG_LINK reaches
                 * the bound's set in this block, makes it a copy of `on` (nonzero_bits 1). */
                s32 lo = 0;
                if (on > lo && func_L01_004B6C68() == 0) {
                    for (i = 0; i < 2; i++)
                        ((F18_316710 *)(D_L09_001E011C + (z->f10[i] << 8)))->f18 = ((F18_316710 *)(D_L09_001E011C + (z->f10[i] << 8)))->f18 - 20.0f;
                    if (z->f6C != -1)
                        func_L01_00438430(z->f6C);
                    if (*(u8 *)((u8 *)&D_001426E0 + z->f74) == 0) {
                        *(u8 *)((u8 *)&D_001426E0 + z->f74) = 1;
                        func_00399F90();
                    }
                    z->f6C = -1;
                    z->f70 = -1;
                    z->f74 = -1;
                    z->f1 = 0;
                    z->f0 = 0;
                    D_001426E0.f19 = 1;
                    func_00399F90();
                    func_L01_0049FDB0(D_001A4C60, D_001A4C60 + 0x10);
                    func_L01_00441FB8(obj, 4, -1);
                }
            }
        } else if (z->f1 != 0 && D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x6A && D_001A4BE0.f25C4 != 0x7D) {
            if (z->f6C != -1)
                func_L01_00438430(z->f6C);
            {
            u8 *b = (u8 *)&D_001426E0;
            fl = b + z->f74;
            }
            if (*fl == 0) {
                *fl = 1;
                func_00399F90();
            }
            if (z->f70 != -1) {
                u8 *q2 = D_L09_001E0200 + (z->f70 << 7);
                func_L01_0049FDB0(q2 + 0x30, q2 + 0x70);
            } else {
                func_L01_0049FDB0(D_001A4BE0.f80, D_001A4BE0.f90);
            }
            z->f1 = 0;
            z->f6C = -1;
            z->f70 = -1;
        }
        break;
    case 3:
        break;
    case 4:
        s0 = D_L09_001F2F40[0];
        if (s0 == 1) {
            if (func_L01_00452EC8(obj) != 0) {
                vt = func_L01_00438488(0x1ADD, 0, 0x68);
                vt->f28(D_L09_001E011C + (z->f60 << 8), 2, 0);
                break;
            }
            if (D_L09_001F2F40[0] == s0)
                break;
        }
        func_L01_00441FB8(obj, 4, -1);
        break;
    case 5:
        if (func_L01_00452EC8(obj) != 0)
            obj[0xBC] = 0;
        if (obj[0xBC] == 0) {
            if (1.0f <= D_L09_001DFA50) {
                D_L09_001DFA50 = 1.5f;
                obj[0xBC] = obj[0xBC] + 1;
                if (z->f2 == 0) {
                    r = D_L09_001E0200 + (z->f28 << 7);
                    *(u128_t *)sv20 = *(u128_t *)(r + 0x30);
                    *(u128_t *)sv30 = *(u128_t *)(r + 0x70);
                } else {
                    r = D_L09_001E0200 + (z->f2C << 7);
                    *(u128_t *)sv20 = *(u128_t *)(r + 0x30);
                    *(u128_t *)sv30 = *(u128_t *)(r + 0x70);
                }
                func_L01_004282C0(z->f2, 0);
                vt = func_L01_00438488(0x1A5B, 0, 4);
                if (vt != 0) {
                    func_L01_00438430(z->f38);
                    P = D_L09_001E0200 + (z->f2C << 7);
                    func_L01_0049FDB0(P + 0x30, P + 0x70);
                    vt->f0();
                }
            } else {
                D_L09_001DFA50 = D_L09_001DFA50 + 0.05f;
            }
        } else {
            D_L09_001DFA50 = D_L09_001DFA50 - 0.05f;
            if (D_L09_001DFA50 <= 0.0f) {
                D_L09_001DFA50 = 0.0f;
                func_L01_00441FB8(obj, obj[0x94], -1);
            }
        }
        break;
    }
    switch (obj[0xBC]) {
    case 0:
        if (D_L09_001F2F40[0] == 1)
            func_L01_00442050(obj, 2);
        else if (D_L09_001F2F40[0] == 2)
            func_L01_00442050(obj, 1);
        break;
    case 1:
        if ((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != z->f54)
            func_L01_0045BE58(z->f54, -1);
        if (D_L09_001F2F40[0] == 1)
            func_L01_00442050(obj, 2);
        break;
    case 2:
        if (((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != z->f58) && D_001426E0.f3D == 0) {
            func_L01_0045BE58(z->f58, -1);
        } else if (((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != z->f54) && D_001426E0.f3D != 0) {
            func_L01_0045BE58(z->f54, -1);
        }
        if (D_L09_001F2F40[0] == 2)
            func_L01_00442050(obj, 1);
        break;
    }
    if (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) {
        if (D_L09_001DFC40 < 5) {
            D_001426E0.fD2 = D_001426E0.fD2 | 1;
            func_00399F90();
        }
    }
    if (D_001BBC40[z->f38 + D_001D545C * 16] & 0x80) {
        D_001426E0.fD2 = D_001426E0.fD2 | 2;
        func_00399F90();
    }
act = 1; if (D_L09_001F2F40[0] != 2 || D_001426E0.f3D != 0 || D_001A71A4[0] == 0x74 || (D_00142BA0_x[0x25] & 0x400000) == 0 || func_L01_004B6C68() != 0) act = 0;
    if (act) {
        if (z->f3 == 0) {
            func_L09_003172A8();
            z->f3 = 1;
        }
        func_L09_00317498(obj, z);
        if ((D_001A8090[0] & (1 << D_001D545C)) == 0)
            func_L01_00417F60(0xB91, 0x34);
    } else if (z->f3 != 0) {
        func_L09_00317478();
        z->f3 = 0;
    }
    if (D_143D70[D_001D545C] == 3 && func_L01_0050FF18() == 0 && (u32)(D_001D4C38 - D_001A7DD0[0]) > 0x34BC0 &&
        (D_001A8420[0] & (1 << D_001D545C)) == 0)
        func_L01_00417F60(0xCD7, 0x80);
    if (D_143D70[D_001D545C] == 5 && D_001426A0[0] < 2 && (D_001A8AE0[0] & (1 << D_001D545C)) == 0)
        func_L01_00417F60(0x140E, 0x110);
    if (z->f5C != -1 && func_L01_00453210(D_001A4C60, z->f5C) != 0 && (D_001A7F28[0] & (1 << D_001D545C)) == 0)
        func_L01_00417F60(0xB42, 0x16);
    if ((D_00142BA0_x[0x26] & 0x1000000) != 0 && func_L01_004B6C68() == 0 && (D_001A8D08[0] & (1 << D_001D545C)) == 0)
        func_L01_00417F60(0x169B, 0x13E);
    if (z->f38 != -1 && (D_001BBC40[z->f38 + D_001D545C * 16] & 0x80) != 0) {
        vt = (VT_316710 *)(D_L09_001E0200 + (z->f3C << 7));
        pt = D_L09_001E0200 + (z->f40 << 7);
        func_L09_004C2A38(pt + 0x30, *(f32 *)(pt + 0x78), z->f44, z->f48, z->f4C);
        if (D_L09_001DFC40 < 5) {
            if (D_L09_00236800[0] == 0) {
                if (D_L09_001F2F40[0] != 2)
                    func_L01_004282C0(2, 0);
                func_L01_004F12C0((u8 *)vt + 0x30, (u8 *)vt + 0x70, 0, 1);
            }
        }
        z->f38 = -1;
    }
}
/* localdecomp:end func_L09_00316408 */
