/* NTSC-U counterpart of func_L01_004443E8 (src/levels/shared/L01_00443EA0.c). */
#include "common.h"
extern u8 D_001425C0[];
extern u8 D_L01_002C5640[];
extern s32 func_L01_00417EA0(void);
extern u8 D_00142660[];
extern s32 D_L01_001D7BE0;
extern s32 D_001A2018[];

/* localdecomp:start func_L01_004412D0 */
typedef struct {
    u8 pad0[0x10];
    f32 pos[3];
    u8 pad1C[0x24 - 0x1C];
    u8 *cls;
    u8 pad28[0x7F - 0x28];
    u8 hits;
    u8 pad80[0xB0 - 0x80];
    u8 kind;
    u8 flags;
    s16 id;
    s16 b4;
    u16 b6;
} M_004443E8;
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x25C4 - 0x90];
    s32 state;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 mode;
    u8 pad25E5[0x25F3 - 0x25E5];
    u8 b25F3;
    u8 pad25F4[0x28C8 - 0x25F4];
    u8 xp_shift;
} H_004443E8;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x34 - 0xC];
    s32 w34;
    s32 w38;
    s32 w3C;
} S_004443E8;
typedef struct {
    u8 pad0[0x7B];
    u8 b7B;
    u8 pad7C[0xE4 - 0x7C];
    u8 bE4;
} T_004443E8;
typedef struct {
    u8 pad0[0x17];
    u8 b17;
} R_004443E8;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0xF0 - 2];
} Rec_004443E8;

extern H_004443E8 D_001A4BE0;
extern u8 D_001426BA[];
extern T_004443E8 D_001426E0;
extern u8 D_001BBE90[];
extern u8 D_001BBC40[];
extern s32 D_00142DE0[];
extern s32 D_001D545C;
extern u8 D_L01_001D60C8[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D8[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60E0[] __attribute__((section(".sdata")));
extern s16 D_L01_001D60E8;
extern s16 D_L01_001D60EA;
extern f32 D_L01_001DAA74;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 D_L01_001DFFC0;
extern u8 D_L01_001DFF00_004412D0[] __attribute__((section(".sdata")));
extern M_004443E8 *D_L01_001E0280_004412D0[2];
extern s32 D_L01_0021FFB8[][0x9C];
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} K_004443E8;
extern K_004443E8 D_L01_00236C10;
extern K_004443E8 D_L01_00237880;
extern f32 D_L01_002F1640[];

extern s32 func_003BF5E0(M_004443E8 *);
extern R_004443E8 *func_0037E0B8(M_004443E8 *);
extern void func_003DF7C0(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_003887C8(void *, void *);
extern void func_L01_0044A0E8(M_004443E8 *, s32, s32, s32, f32, s32, s32);
extern s32 func_0037DF98(s32);
extern void func_L01_004136F0(s32, s32, s32, s32);
extern void func_L01_00413648(s32, s32);
extern s32 func_0039BEC0_004412D0(s32, s32, s32, s32, u8 *);

/* from rac2-decomp's func_002A6C58 */
void func_L01_004412D0(M_004443E8 *moby, s32 hit, s32 killer) {
    S_004443E8 *bank_p;
    s32 mult;
    u16 b6;
    s32 f400;
    s32 f100;
    s32 f1000;
    s32 hero;
    s32 bolts;
    s32 bank;
    s32 bank_cut;
    s32 flags;
    f32 xp;
    f32 hero_mult;
    s32 i;
    R_004443E8 *rec;

    if (moby->id < 0) {
        return;
    }
    if (moby->flags & 0x80) {
        return;
    }
    moby->hits++;
    mult = 1;
    if (moby->cls != 0 && moby->cls[0x46] == 5) {
        mult = (D_001426BA[0] + 1) << D_001A4BE0.xp_shift;
        func_L01_00441170((u8 *)moby, 0);
        func_L01_004410E8();
    } else if (func_003BF5E0(moby) != 0) {
        mult = (D_001426BA[0] + 1) << D_001A4BE0.xp_shift;
    }
    b6 = moby->b6;
    f100 = hit & 0x100;
    hero_mult = mult;
    hero = 1;
    f1000 = hit & 0x1000;
    f400 = hit & 0x400;
    while (hero >= 0 && moby != D_L01_001E0280_004412D0[hero]) {
        hero--;
    }
    if (b6 != 0 || D_L01_001D7BE0 != -1) {
        if (D_001A4BE0.mode != 1 && D_001A4BE0.mode != 2) {
            bank = (((S_004443E8 *)D_00142660)->w38 + 0x31) / 0x32;
            if (D_L01_001D7BE0 != -1 && hero < 0 && func_003BF5E0(moby) == 0) {
                bolts = func_L01_00441238();
            } else {
                s32 b = D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
                if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
                    bolts = func_L01_003FE758(D_L01_001D60E0, moby->b6, moby->id);
                } else {
                    bolts = func_L01_003FE758(D_L01_001D60D8, moby->b6, moby->id);
                }
            }
            bolts <<= D_001A4BE0.xp_shift;
            if (func_L01_00417EA0() != 0) {
                f32 fb = bolts;
                s32 v;
                if (D_001D545C != 7 || D_001426E0.b7B == 0) {
                    v = fb * D_L01_002F1640[D_001D545C];
                } else {
                    v = fb * D_L01_001DAA74;
                }
                bolts = v;
            }
            rec = func_0037E0B8(moby);
            if (rec != 0 && rec->b17 != 0xFF &&
                (func_L01_00417EA0() != 0 || ((Rec_004443E8 *)D_L01_002C5640)[D_001425C0[rec->b17]].b1 != 4)) {
                if (hero >= 0) {
                    s32 sum = 0;
                    for (i = 0; i < 0x9C; i++) {
                        sum += D_L01_0021FFB8[hero][i];
                    }
                    if (sum != 0) {
                        f32 share = (f32)(bolts + bank) * (1.0f / (f32)sum);
                        s32 j;
                        for (j = 0; j < 0x9C; j++) {
                            f32 v = share * (f32)D_L01_0021FFB8[hero][j];
                            if (v > 2147483648.0f) {
                                v = 2147483648.0f;
                            }
                            D_00142DE0[j] += (s32)v;
                        }
                    }
                    D_L01_001E0280_004412D0[hero] = 0;
                } else {
                    D_00142DE0[rec->b17] += bolts + bank;
                }
            }
            bank_p = (S_004443E8 *)D_00142660;
            bank_p->w38 -= bank;
            if (func_L01_00417EA0() != 0 || bank_p->w8 < 100) {
                bank_p->w34 += bolts + bank;
            }
            func_003DF7C0(0x2D0);
        }
    }
    bank_cut = 0;
    if (f1000 == 0) {
        bank_cut = (((S_004443E8 *)D_00142660)->w3C + 0x31) / 0x32;
        ((S_004443E8 *)D_00142660)->w3C -= bank_cut;
    }
    if (D_L01_001D7BE0 != -1) {
        xp = func_0037E208(D_L01_001D60E8, D_L01_001D60EA);
        if (hero >= 0) {
            xp *= 10.0f;
        }
    } else {
        s32 b = D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
        if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
            xp = func_L01_003FE758(D_L01_001D60D0, moby->b4, moby->id);
        } else {
            xp = func_L01_003FE758(D_L01_001D60C8, moby->b4, moby->id);
        }
    }
    if (moby->id >= 0 && !(moby->flags & 0x80)) {
        s32 kind;
        if (D_L01_001D7BE0 != -1 && func_003BF5E0(moby) == 0) {
            D_001A2018[D_L01_001D7BE0]++;
        }
        if (moby->id & 1) {
            u8 *p = &D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            u8 *p = &D_001BBE90[(moby->id >> 1) + (D_001D545C << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        D_L01_00236C10.x464[moby->id] = moby->kind + 2;
        kind = moby->kind;
        if (kind == 0xFF || (!(D_L01_001DFF00_004412D0[(u8)kind] & 0x80) && (D_001BBC40[(u8)kind + D_001D545C * 16] & 0x80))) {
            D_L01_00237880.x464[moby->id] = kind + 2;
        }
    }
    xp *= hero_mult;
    xp += bank_cut;
    flags = 1;
    if (f100) {
        flags = 5;
    }
    if (D_001A4BE0.b25F3 != 0 || (hit & 0x200)) {
        flags |= 2;
    }
    if (D_001A4BE0.state == 0x10 && func_003887C8(D_001A4BE0.pos, moby->pos) < 4.0f) {
        flags |= 2;
    }
    if (f400) {
        flags |= 0x10;
    }
    flags |= 8;
    if (D_L01_001DFFC0 < 100) {
        flags |= 2;
    }
    if (xp < 0.0f) {
        xp = 0.0f;
    }
    if (xp > 0.0f) {
        s32 spread = 0;
        if (xp >= 8.0f) {
            spread = xp * 0.25f;
        } else if (xp >= 2.0f) {
            spread = 1;
        }
        func_L01_0044A0E8(moby, (s32)xp - spread, (s32)xp + spread, flags, 0.0f, -1, killer);
    }
    if (D_001426E0.bE4 == 0 && func_L01_00417EA0() != 0) {
        s32 a = func_0037DF98(0x8DE);
        func_L01_004136F0(a, 0, func_0037DF98(0x827), 1);
        func_L01_00413648(0x40, 0);
        func_0039BEC0_004412D0(4, 1, 10, 0, 0);
        D_001426E0.bE4 = 1;
    }
}
/* localdecomp:end func_L01_004412D0 */
