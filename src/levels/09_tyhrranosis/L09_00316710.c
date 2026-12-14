#include "common.h"

/* localdecomp:start func_L09_00316710 */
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
/* D_142BA0 and D_143D70 are spelled as retail's assembly of this function names them (lui %hi(D_142BA0),
 * addiu %lo(D_143D70)); 32 matched files spell D_142BA0 so, among them level 09's L09_004B6B18.c. gcse needs
 * this spelling: hash_expr_1 hashes a SYMBOL_REF by its name ("Different hash values may cause expressions to
 * be recorded in different orders and thus different registers to be used"), pre_delete creates the reaching
 * registers of the four hoisted high halves in bucket order, and global_alloc, for which all four have
 * priority 0 (update_equiv_regs doubles the live length per REG_EQUIV set: 18-20 sets), takes them in regno
 * order: s5, s6, s7, fp. Buckets (of 453): D_142BA0 222, D_L09_001F2EC0 266, D_143D70 426, D_001BBC40 429,
 * retail's order; D_00142BA0 292 and D_00143D70 43 put 142BA0 in s7 and 143D70 in s5. A spelling of an
 * address chosen for what gcse does with it: L31_003480E0.c (D_001A4C60_x). */
/* FAKEMATCH: D_142BA0 (not D_00142BA0) and D_143D70 (not D_00143D70) are spelled for gcse's name hash, which
 * orders the four hoisted highs into retail's registers (see above). */
extern u32 D_142BA0[];
extern s32 D_143D70[]; /* FAKEMATCH: spelling chosen for gcse's name hash (see D_142BA0) */
extern s16 D_001426A0[];
extern X_316710 D_001CCFD0;
extern s32 D_L09_001F2EC0[4];
extern u8 *D_L09_001E009C;
extern u8 *D_L09_001E0180;
extern f32 D_L09_001DF9D0;
extern s32 D_L09_001DFBC0;
extern u8 *D_L09_0016C580[];
extern u8 *D_001DC710;
__asm__(".extern D_001DC710, 4");
__asm__(".extern D_001D98E0, 4");
extern f32 D_001D98E0;
typedef struct { s32 a; s32 b; } S_DFC10;
extern S_DFC10 D_001DFC10;
extern s32 D_001A71A4[];
extern s32 D_001D4C38;
extern s32 D_001A7DD0[];
extern u32 D_001A8090[];
extern u32 D_001A8420[];
extern u32 D_001A8AE0[];
extern u32 D_001A7F28[];
extern u32 D_001A8D08[];
extern s32 D_L09_00236780[4];
extern u8 D_L09_00239C40[];
extern u8 D_001D9870[8];
extern u8 D_001D9880[8];
extern u8 D_001D9890[8];
extern u8 D_001D98A0[8];
extern u8 D_001D98B0[8];
extern u8 D_001D98C0[8];
extern u8 D_001D98D0[8];

extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00445130(u8 *, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_00445188(u8 *, u8);
extern void func_L01_004B0EE0(void);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00456230(void *, s32);
extern VT_316710 *func_L01_0043B568(s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L03_003B1DD0(u8 *);
extern void func_L01_003EC9E0(s32);
extern s32 func_L01_003ECA10(s32);
extern s32 func_L01_004AADE8(s32, s32, void *, s32);
extern s32 func_0039EF28(void);
extern f32 func_L01_0040E548(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_003C6680(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(void *, void *);
extern s32 func_L01_004BA800(void);
extern void func_L01_0042B068(s32, s32);
extern s32 func_L01_00513EF0(void);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_0045F1E8(s32, s32);
extern void func_L09_004C6668(u8 *, f32, s32, s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L09_003175C8(void);
extern void func_L09_00317798(void);
extern void func_L09_003177B8(void *, void *);

static __inline__ s32 game_bit(s32 n) {
    u32 w = D_142BA0[(u32)n >> 2];
    return (w & (1 << (n & 0x1F))) != 0;
}
void func_L09_00316710(u8 *obj) {
    Z_316710 *z = *(Z_316710 **)(obj + 0x68);
    VT_316710 *vt;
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

    if (z->f24 != -1 && func_00382380(D_001A4C60, z->f24, 0) != 0) {
        z->f2 = 2;
        func_L01_00445130(obj, 5, -1);
    }
    switch (obj[0x20]) {
    case 0:
        obj[0x30] = 0xFF;
        D_001DC710 = obj;
        z->f3 = 0;
        z->f64 = 0;
        if (z->f50 != -1 && (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) == 0)
            func_L01_004B0EE0();
        func_L01_004450F0(obj, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(obj) != 0) {
            if (z->f50 != -1 && (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) == 0)
                func_L01_004B0EE0();
            if (D_001426E0.f18 != 0) {
                func_L01_004450F0(obj, 2, -1);
                break;
            }
            z->f30 = 0x53;
        }
        vt = func_L01_0043B568(0x1ADD, 0, 0x68);
        if (vt->f4C(D_L09_001E009C + (z->f60 << 8)) != 0 && (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) != 0 &&
            ((M_316710 *)D_L09_001E009C)[z->f60].vars->f6BC == 3)
            vt->f2C(D_L09_001E009C + (z->f60 << 8));
        func_L01_00456230(obj, z->f0);
        if (z->f0 == 2) {
            if (D_001426E0.f18 == 0) {
                if (func_0038CAD0(&z->f30) == 0)
                    break;
                if (z->f18 != -1) {
                    func_L03_003B1DD0(D_L09_001E009C + (z->f18 << 8));
                    func_L01_003EC9E0(z->fC);
                    func_L01_004AADE8(0x11, 4, 0, 8);
                    D_001DFC10.b = 0;
                }
                D_001426E0.f18 = 1;
                func_0039EF28();
            } else {
                if (func_L01_003ECA10(z->fC) == 0)
                    break;
                z->f0 = 0;
                vt = (VT_316710 *)(D_L09_001E0180 + (z->f34 << 7));
                D_001DFC10.b = 2;
                if (10000.0f < func_L01_0040E548(D_L09_0016C580[0] + 0x10, (u8 *)vt + 0x30)) {
                    *(u128_t *)(D_L09_0016C580[0] + 0x10) = *(u128_t *)((u8 *)vt + 0x30);
                    *(u128_t *)(D_L09_0016C580[0] + 0xF0) = *(u128_t *)((u8 *)vt + 0x70);
                    func_0038D308(D_L09_0016C580[0] + 0xC0, D_L09_0016C580[0] + 0xF0);
                    D_001D98E0 = *(f32 *)(D_L09_0016C580[0] + 0x18) + 0.4f;
                    func_003C6680(D_L09_0016C580[0], D_L09_00239C40, 0, 0, D_001D98A0, D_001D98B0, D_001D9870, D_001D98D0, D_001D98C0, D_001D9880, D_001D9890);
                }
                func_L01_004450F0(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(obj) != 0) {
            if (D_001426E0.f19 != 0) {
                for (i = 0; i < 2; i++)
                    ((F18_316710 *)(D_L09_001E009C + (z->f10[i] << 8)))->f18 = ((F18_316710 *)(D_L09_001E009C + (z->f10[i] << 8)))->f18 - 20.0f;
                func_L01_004450F0(obj, 4, -1);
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
        if (z->f8 != -1 && ((M_316710 *)D_L09_001E009C)[z->f8].pad[0x20] == 3) {
            if (z->f64 == 0) {
                vt = func_L01_0043B568(0x1ADD, 0, 0x68);
                vt->f28(D_L09_001E009C + (z->f60 << 8), 0, 0);
                z->f64 = 1;
            }
        } else if (z->f64 != 0) {
            vt = func_L01_0043B568(0x1ADD, 0, 0x68);
            vt->f2C(D_L09_001E009C + (z->f60 << 8));
            z->f64 = 0;
        }
        func_L01_00456230(obj, z->f0 + 2);
        if (z->f0 == 4 && z->f1 != 0 && D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x6A && D_001A4BE0.f25C4 != 0x7D) {
            s32 on = game_bit(0x97);
            if (on == 0) {
                if (z->f1C != -1)
                    func_L01_00456230(D_L09_001E009C + (z->f1C << 8), 1);
            } else {
                /* A named lower bound, as in func_L20_003372C8 (LESSONS: "the lower bound is not a
                 * literal at expand time"). Retail tests `on` again here (beql $v0, $zero). With a
                 * literal (`on`, `on != 0`, `on == 1`, unsigned `on > 0`), cse1 folds the retest
                 * through the jump equivalence of the first test, or (== 1) keeps a bne against 1.
                 * With the bound in a register, cse1/cse2 cannot fold the set-on-less-than (cse.c
                 * find_comparison_args looks through EQ/NE only), and combine, whose LOG_LINK reaches
                 * the bound's set in this block, makes it a copy of `on` (nonzero_bits 1). */
                s32 lo = 0;
                if (on > lo && func_L01_004BA800() == 0) {
                    for (i = 0; i < 2; i++)
                        ((F18_316710 *)(D_L09_001E009C + (z->f10[i] << 8)))->f18 = ((F18_316710 *)(D_L09_001E009C + (z->f10[i] << 8)))->f18 - 20.0f;
                    if (z->f6C != -1)
                        func_L01_0043B510(z->f6C);
                    if (*(u8 *)((u8 *)&D_001426E0 + z->f74) == 0) {
                        *(u8 *)((u8 *)&D_001426E0 + z->f74) = 1;
                        func_0039EF28();
                    }
                    z->f6C = -1;
                    z->f70 = -1;
                    z->f74 = -1;
                    z->f1 = 0;
                    z->f0 = 0;
                    D_001426E0.f19 = 1;
                    func_0039EF28();
                    func_L01_004A3610(D_001A4C60, D_001A4C60 + 0x10);
                    func_L01_004450F0(obj, 4, -1);
                }
            }
        } else if (z->f1 != 0 && D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x6A && D_001A4BE0.f25C4 != 0x7D) {
            if (z->f6C != -1)
                func_L01_0043B510(z->f6C);
            {
            u8 *b = (u8 *)&D_001426E0;
            fl = b + z->f74;
            }
            if (*fl == 0) {
                *fl = 1;
                func_0039EF28();
            }
            if (z->f70 != -1) {
                u8 *q2 = D_L09_001E0180 + (z->f70 << 7);
                func_L01_004A3610(q2 + 0x30, q2 + 0x70);
            } else {
                func_L01_004A3610(D_001A4BE0.f80, D_001A4BE0.f90);
            }
            z->f1 = 0;
            z->f6C = -1;
            z->f70 = -1;
        }
        break;
    case 3:
        break;
    case 4:
        s0 = D_L09_001F2EC0[0];
        if (s0 == 1) {
            if (func_L01_004561B8(obj) != 0) {
                vt = func_L01_0043B568(0x1ADD, 0, 0x68);
                vt->f28(D_L09_001E009C + (z->f60 << 8), 2, 0);
                break;
            }
            if (D_L09_001F2EC0[0] == s0)
                break;
        }
        func_L01_004450F0(obj, 4, -1);
        break;
    case 5:
        if (func_L01_004561B8(obj) != 0)
            obj[0xBC] = 0;
        if (obj[0xBC] == 0) {
            if (1.0f <= D_L09_001DF9D0) {
                D_L09_001DF9D0 = 1.5f;
                obj[0xBC] = obj[0xBC] + 1;
                if (z->f2 == 0) {
                    r = D_L09_001E0180 + (z->f28 << 7);
                    *(u128_t *)sv20 = *(u128_t *)(r + 0x30);
                    *(u128_t *)sv30 = *(u128_t *)(r + 0x70);
                } else {
                    r = D_L09_001E0180 + (z->f2C << 7);
                    *(u128_t *)sv20 = *(u128_t *)(r + 0x30);
                    *(u128_t *)sv30 = *(u128_t *)(r + 0x70);
                }
                func_L01_0042B068(z->f2, 0);
                vt = func_L01_0043B568(0x1A5B, 0, 4);
                if (vt != 0) {
                    func_L01_0043B510(z->f38);
                    P = D_L09_001E0180 + (z->f2C << 7);
                    func_L01_004A3610(P + 0x30, P + 0x70);
                    vt->f0();
                }
            } else {
                D_L09_001DF9D0 = D_L09_001DF9D0 + 0.060000002f;
            }
        } else {
            D_L09_001DF9D0 = D_L09_001DF9D0 - 0.060000002f;
            if (D_L09_001DF9D0 <= 0.0f) {
                D_L09_001DF9D0 = 0.0f;
                func_L01_004450F0(obj, obj[0x94], -1);
            }
        }
        break;
    }
    switch (obj[0xBC]) {
    case 0:
        if (D_L09_001F2EC0[0] == 1)
            func_L01_00445188(obj, 2);
        else if (D_L09_001F2EC0[0] == 2)
            func_L01_00445188(obj, 1);
        break;
    case 1:
        if ((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != z->f54)
            func_L01_0045F1E8(z->f54, -1);
        if (D_L09_001F2EC0[0] == 1)
            func_L01_00445188(obj, 2);
        break;
    case 2:
        if (((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != z->f58) && D_001426E0.f3D == 0) {
            func_L01_0045F1E8(z->f58, -1);
        } else if (((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != z->f54) && D_001426E0.f3D != 0) {
            func_L01_0045F1E8(z->f54, -1);
        }
        if (D_L09_001F2EC0[0] == 2)
            func_L01_00445188(obj, 1);
        break;
    }
    if (D_001BBC40[z->f50 + D_001D545C * 16] & 0x80) {
        if (D_L09_001DFBC0 < 5) {
            D_001426E0.fD2 = D_001426E0.fD2 | 1;
            func_0039EF28();
        }
    }
    if (D_001BBC40[z->f38 + D_001D545C * 16] & 0x80) {
        D_001426E0.fD2 = D_001426E0.fD2 | 2;
        func_0039EF28();
    }
act = 1; if (D_L09_001F2EC0[0] != 2 || D_001426E0.f3D != 0 || D_001A71A4[0] == 0x74 || (D_142BA0[0x25] & 0x400000) == 0 || func_L01_004BA800() != 0) act = 0;
    if (act) {
        if (z->f3 == 0) {
            func_L09_003175C8();
            z->f3 = 1;
        }
        func_L09_003177B8(obj, z);
        if ((D_001A8090[0] & (1 << D_001D545C)) == 0)
            func_L01_0041A5B0(0xB91, 0x34);
    } else if (z->f3 != 0) {
        func_L09_00317798();
        z->f3 = 0;
    }
    if (D_143D70[D_001D545C] == 3 && func_L01_00513EF0() == 0 && (u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7DD0[0]) > 0x2BF20 &&
        (D_001A8420[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0xCD7, 0x80);
    if (D_143D70[D_001D545C] == 5 && D_001426A0[0] < 2 && (D_001A8AE0[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0x140E, 0x110);
    if (z->f5C != -1 && func_L01_00456500(D_001A4C60, z->f5C) != 0 && (D_001A7F28[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0xB42, 0x16);
    if ((D_142BA0[0x26] & 0x1000000) != 0 && func_L01_004BA800() == 0 && (D_001A8D08[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0x169B, 0x13E);
    if (z->f38 != -1 && (D_001BBC40[z->f38 + D_001D545C * 16] & 0x80) != 0) {
        vt = (VT_316710 *)(D_L09_001E0180 + (z->f3C << 7));
        pt = D_L09_001E0180 + (z->f40 << 7);
        func_L09_004C6668(pt + 0x30, *(f32 *)(pt + 0x78), z->f44, z->f48, z->f4C);
        if (D_L09_001DFBC0 < 5) {
            if (D_L09_00236780[0] == 0) {
                if (D_L09_001F2EC0[0] != 2)
                    func_L01_0042B068(2, 0);
                func_L01_004F50C8((u8 *)vt + 0x30, (u8 *)vt + 0x70, 0, 1);
            }
        }
        z->f38 = -1;
    }
}
/* localdecomp:end func_L09_00316710 */

/* localdecomp:start func_L09_00317588 */
void func_L09_00317588(void *arg0) {
    u8 *temp_v1;

    temp_v1 = *(u8 **)((u8 *)arg0 + 0x68);
    *temp_v1 += 1;
}
/* localdecomp:end func_L09_00317588 */

/* localdecomp:start func_L09_003175A0 */
s32 func_L09_003175A0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x68);
    *(s8 *)((u8 *)temp_v1 + 1) = 1;
    *(s32 *)((u8 *)temp_v1 + 0x70) = arg1;
    *(s32 *)((u8 *)temp_v1 + 0x6C) = arg2;
    *(s32 *)((u8 *)temp_v1 + 0x74) = arg3;
    return 4 - (*(u8 *)temp_v1);
}
/* localdecomp:end func_L09_003175A0 */
