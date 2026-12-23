#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00360D80 */
typedef struct {
    char pad0[0x10];
    s32 w10;
    char pad14[0x24 - 0x14];
    f32 f24;
    char pad28[0x44 - 0x28];
    u16 h44;
} Cls_00360D80;

typedef struct Moby_00360D80 {
    char pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 b21;
    char pad22[2];
    Cls_00360D80 *cls;
    char pad28[0x2C - 0x28];
    f32 f2C;
    u8 b30;
    u8 b31;
    u16 h32;
    u16 flags;
    char pad36[0x43 - 0x36];
    u8 b43;
    char pad44[0x68 - 0x44];
    struct Vars_00360D80 *pv;
    char pad6C[0x6F - 0x6C];
    u8 b6F;
    char pad70[0x95 - 0x70];
    u8 b95;
    char pad96[2];
    s32 w98;
    char pad9C[0xAA - 0x9C];
    s16 hAA;
    char padAC[0xB2 - 0xAC];
    s16 hB2;
    char padB4[0xD0 - 0xB4];
    vu0_v4 vD0;
    vu0_v4 vE0;
    char padF0[0xF8 - 0xF0];
    f32 fF8;
    char padFC[0x100 - 0xFC];
} Moby_00360D80;

typedef struct Vars_00360D80 {
    char pad0[0x30];
    f32 health;
    s16 max_health;
    char pad36[0x38 - 0x36];
    u8 b38;
    u8 b39;
    char pad3A[0x3E - 0x3A];
    u8 b3E;
    u8 b3F;
    f32 f40;
    u8 shot_damage;
    u8 b45;
    u8 b46;
    char pad47[0x58 - 0x47];
    u8 b58;
    char pad59;
    u8 b5A;
    char pad5B[0x5E - 0x5B];
    u8 b5E;
    u8 infected;
    char pad60;
    u8 b61;
    char pad62[0x70 - 0x62];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    char pad84[0x9C - 0x84];
    f32 f9C;
    f32 fA0;
    char padA4[0xA8 - 0xA4];
    s32 wA8;
    char padAC[0xBC - 0xAC];
    void *pBC;
    char padC0[0x160 - 0xC0];
    u8 x160[0x10];
    u8 b170;
    u8 b171;
    u8 b172;
    char pad173[0x176 - 0x173];
    u8 b176;
    char pad177[0x17C - 0x177];
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
    char pad198[0x19C - 0x198];
    f32 f19C;
    f32 f1A0;
    char pad1A4[0x1A8 - 0x1A4];
    u8 b1A8;
    u8 b1A9;
    s16 h1AA;
    char pad1AC[0x1CC - 0x1AC];
    u8 b1CC;
    u8 b1CD;
    u8 b1CE;
    u8 b1CF;
    char pad1D0[0x1D7 - 0x1D0];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    s32 w1DC;
    char pad1E0[0x210 - 0x1E0];
    f32 f210;
    char pad214[0x220 - 0x214];
    vu0_v4 v220;
    void *w230;
    s16 h234;
    char pad236[0x240 - 0x236];
    struct Moby_00360D80 *w240;
    char pad244[0x250 - 0x244];
    s32 w250;
    char pad254[0x25E - 0x254];
    u8 b25E;
    u8 b25F;
    char pad260[0x2E0 - 0x260];
    s32 w2E0;
    f32 f2E4;
    s32 w2E8;
    f32 f2EC;
    s32 w2F0;
    s16 h2F4;
    char pad2F6[2];
    s32 w2F8;
    struct Moby_00360D80 *gun;
    s32 w300;
    s32 w304;
    char pad308[0x30C - 0x308];
    s32 w30C;
    long d310;
    s32 w318;
    char pad31C[0x320 - 0x31C];
    vu0_v4 v320;
    vu0_v4 v330;
    char pad340[0x360 - 0x340];
    s32 w360;
    s32 w364;
    char pad368[0x36C - 0x368];
    f32 f36C;
    char pad370[0x374 - 0x370];
    s32 w374;
    char pad378[0x380 - 0x378];
    s32 w380;
    char pad384[0x390 - 0x384];
    u8 x390[0x490 - 0x390];
    vu0_v4 v490;
    s32 w4A0;
    s32 w4A4;
    char pad4A8[0x4B0 - 0x4A8];
    struct Moby_00360D80 *attached[8];
    s32 w4D0;
    s32 w4D4;
    s32 w4D8;
    s32 w4DC;
    s32 w4E0;
    s32 w4E4;
    char pad4E8[0x4EC - 0x4E8];
    s32 w4EC;
    s32 w4F0;
    char pad4F4[0x4FC - 0x4F4];
    s32 w4FC;
    s32 w500;
    char pad504[0x50C - 0x504];
    s32 w50C;
    s32 w510;
    s32 w514;
    s32 w518;
} Vars_00360D80;

extern s32 func_L04_00361208(Moby_00360D80 *);
extern void func_L01_004AA7E8(Moby_00360D80 *, s32);
extern void func_003C7C38(Moby_00360D80 *);
extern void func_L01_00446A70(Moby_00360D80 *, Moby_00360D80 *, s32, void *, void *, f32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_00446058(Moby_00360D80 *, s32, s32);
extern s32 func_L01_0041A4F0(void);
extern s32 func_L04_00361DF8(Moby_00360D80 *);
extern void func_L04_00362490_00360D80(Moby_00360D80 *, s32);
extern s32 func_L04_004C1158(Moby_00360D80 *, void *);
extern void func_L04_003626F0(Moby_00360D80 *);
extern s32 D_L04_001D6694;
extern vu0_v4 D_L04_001D66B0 __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001E27C0;
extern u8 D_L04_001DD7D8[] __attribute__((section(".sdata")));
extern s32 D_L04_001DD7A4;
__asm__(".extern D_L04_001DD7A4, 4");
extern f32 D_L04_001DA8B0;
__asm__(".extern D_L04_001DA8B0, 4");
extern f32 D_L04_001DA8B8;
__asm__(".extern D_L04_001DA8B8, 4");
extern f32 D_L04_002F1D90[];
extern f32 D_L04_002F1F70[];
extern s32 D_001D545C;
extern u8 D_0014275C[];
extern u8 D_0014275B[];

/* Update of the Three-Eyed Tyhrranoid: runs the setup, hides it and its gun while the mode word
   D_L04_001D6694 is 2 or (level 13) the point at D_L04_001E27C0 is outside its shape group,
   swaps in a stronger or alternate model on some levels, then runs perception and the state
   table. */
void func_L04_00360D80(Moby_00360D80 *moby) {
    Vars_00360D80 *pvars = moby->pv;

    if (moby->state == 0 && func_L04_00361208(moby) == 0) {
        return;
    }
    if (D_L04_001D6694 == 2) {
        if (((u8)moby->flags ^ 1) & 1) {
            moby->w98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            pvars->gun->flags |= 0x41;
            pvars->gun->flags &= 0xEFFF;
            pvars->gun->w98 = 0;
            func_L01_004AA7E8(pvars->gun, 1);
            pvars->w514 = 1;
        }
        return;
    }
    if (pvars->w514 != 0) {
        moby->flags &= 0xFFBE;
        moby->flags |= moby->cls->h44 & 0x1000;
        moby->w98 = moby->cls->w10;
        pvars->gun->flags &= 0xFFBE;
        pvars->gun->flags |= pvars->gun->cls->h44 & 0x1000;
        pvars->gun->w98 = pvars->gun->cls->w10;
        pvars->w514 = 0;
    }
    if (moby->b95 != 5 && pvars->health <= 0.0f) {
        vu0_v4 push;

        moby->w98 = moby->cls->w10;
        func_003C7C38(moby);
        push = D_L04_001D66B0;
        func_L01_00446A70(moby, moby, 0x10000, &moby->pos, &D_L04_001D66B0, 100.0f);
    }
    if (pvars->w4EC != -1 && moby->b95 != 7 && moby->state != 0 && D_001D545C == 0xD) {
        if (func_L01_00456500(&D_L04_001E27C0, pvars->w4EC) == 0) {
            moby->w98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            return;
        }
        moby->flags &= 0xFFBE;
        moby->flags |= moby->cls->h44 & 0x1000;
        moby->w98 = moby->cls->w10;
    }
    if (moby->flags & 1) {
        if (pvars->gun != 0) {
            pvars->gun->flags |= 1;
        }
    } else {
        if (pvars->gun != 0) {
            pvars->gun->flags &= 0xFFFE;
        }
    }
    if ((D_L04_001DD7A4 != 0 || D_0014275C[0] != 0 || D_001D545C == 0x16) && pvars->w4FC == 0) {
        if (D_001D545C != 0x16) {
            func_L01_00446058(moby, 0x1BA2, 0x16E5);
            if (D_001D545C == 0x10 || D_001D545C == 4 || D_001D545C == 9) {
                pvars->max_health = 0x2D;
                pvars->shot_damage = 0x23;
                if (func_L01_0041A4F0() != 0) {
                    pvars->max_health = pvars->max_health * ((D_001D545C == 7 && D_0014275B[0] != 0) ? D_L04_001DA8B0 : D_L04_002F1D90[D_001D545C]);
                    pvars->shot_damage = pvars->shot_damage * ((D_001D545C == 7 && D_0014275B[0] != 0) ? D_L04_001DA8B8 : D_L04_002F1F70[D_001D545C]);
                }
                pvars->b45 = pvars->shot_damage;
                pvars->b46 = pvars->shot_damage;
                pvars->health = pvars->max_health;
            }
        } else {
            func_L01_00446058(moby, 0x1F05, 0x16E5);
        }
        moby->hAA = 0x16E5;
        pvars->w4FC = 1;
    } else if (D_0014275C[0] == 0 && pvars->w518 == 0 && (D_001D545C == 0xD || D_001D545C == 0x10 || D_001D545C == 0xC)) {
        pvars->w518 = 1;
        func_L01_00446058(moby, 0x1F04, 0x16E5);
        moby->hAA = 0x16E5;
    }
    if (func_L04_00361DF8(moby) != 0) {
        func_L04_00362490_00360D80(moby, 1);
        return;
    }
    if (func_L04_004C1158(moby, D_L04_001DD7D8) != 0) {
        func_L04_003626F0(moby);
    }
}
/* localdecomp:end func_L04_00360D80 */

/* localdecomp:start func_L04_00361208 */
typedef struct {
    void (*fn0)(Moby_00360D80 *);
} Iface_00361208;

typedef struct {
    char pad0[0x10];
    vu0_v4 v10;
    char pad20[0x30 - 0x20];
    vu0_v4 v30;
    char pad40[0x78 - 0x40];
    f32 f78;
    char pad7C[0x80 - 0x7C];
} Node_00361208;

extern s32 func_L01_00446058(Moby_00360D80 *, s32, s32);
extern void func_L01_004AA7E8(Moby_00360D80 *, s32);
extern s32 func_00382468(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0045BD78(Moby_00360D80 *, f32, f32, f32, f32);
extern Moby_00360D80 *func_003C24B0(s32, s32);
extern void func_L01_00456160(Moby_00360D80 *, Moby_00360D80 *);
extern Iface_00361208 *func_L01_0043B548_00361208(s32, s32);
extern void func_003C3A10(Moby_00360D80 *, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_004450F0(Moby_00360D80 *, s32, s32);
extern void func_L04_00362DF0_00361208(Moby_00360D80 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 D_L04_001DD6C8;
__asm__(".extern D_L04_001DD6C8, 4");
extern Moby_00360D80 *D_L04_001DFD9C;
extern Moby_00360D80 *D_L04_001DFDA0;
extern Node_00361208 *D_L04_001DFE80;
extern vu0_v4 D_L04_001E95A0;
extern s32 D_001D545C;

/* Sets up a Three-Eyed Tyhrranoid: collects the class 0x1BAF mobys as attachments, sets its
   tunables, spawns its gun and picks the starting state. Returns 0 when it instead hands the
   moby to the class 0x19E1 routine, so the update must stop. */
s32 func_L04_00361208(Moby_00360D80 *moby) {
    Vars_00360D80 *pvars = moby->pv;
    Moby_00360D80 **slots;
    void *bc;
    s32 part_count = 0;
    s32 i;
    Moby_00360D80 *other;
    Node_00361208 *cuboid;
    Iface_00361208 *iface;
    vu0_v4 from;
    vu0_v4 to;

    D_L04_001DD6C8 = 0;
    pvars->w50C = 0;
    if (pvars->w4E4 != 0) {
        pvars->w4A4 = 1;
    }
    pvars->w4D8 = 0;
    slots = pvars->attached;
    pvars->b3F = 0;
    bc = pvars->x390;
    for (i = 7; i >= 0; i--) {
        pvars->attached[i] = 0;
    }
    if (moby->hAA == 0x1BA2) {
        pvars->w364 = moby->hAA;
        func_L01_00446058(moby, 0x1BA2, 0x16E5);
    } else {
        pvars->w364 = 0x16E5;
    }
    for (other = D_L04_001DFD9C; other < D_L04_001DFDA0; other++) {
        if (other->hAA == 0x1BAF) {
            slots[part_count] = other;
            other->w98 = 0;
            other->flags = (other->flags | 0x41) & 0xEFFF;
            func_L01_004AA7E8(other, 1);
            part_count++;
            if (part_count >= 8) {
                break;
            }
        }
    }
    if ((func_00382468(2) != 0 || pvars->w4F0 != 0) && pvars->w4F0 != -1) {
        moby->flags |= 0x8000;
    }
    moby->f2C = moby->cls->f24;
    pvars->v490 = moby->pos;
    if (pvars->w304 != -1) {
        cuboid = &D_L04_001DFE80[pvars->w304];
        pvars->v320 = cuboid->v30;
        func_0038CF68(&pvars->v330, &cuboid->v10, 1.0f);
        pvars->f36C = cuboid->f78;
    } else {
        pvars->v320 = moby->pos;
        pvars->v330 = moby->vD0;
        pvars->f36C = moby->fF8;
    }
    if (pvars->w30C != -1) {
        pvars->w318 = 1;
    }
    if (pvars->w4E4 != 0) {
        pvars->w318 = 1;
    }
    pvars->b170 = 0x19;
    pvars->b1A8 = 5;
    pvars->b171 = 0xF;
    pvars->b1D8 = 0;
    pvars->b1DB = 0x14;
    pvars->b172 = 0x11;
    pvars->b1CE = 6;
    pvars->b1CF = 0xC;
    pvars->b176 = 0x12;
    pvars->b1CC = 0;
    pvars->b1CD = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->b1D7 = 1;
    pvars->b1A9 = 1;
    pvars->f17C = 0.3f;
    pvars->f180 = 0.020000001f;
    pvars->f184 = 0.010000001f;
    pvars->f188 = 0.014f;
    pvars->f18C = 0.00080000004f;
    pvars->f190 = 2.5f;
    pvars->f194 = 0.75f;
    pvars->f19C = 0.35f;
    if (D_001D545C == 0xC) {
        pvars->h1AA = 0x280B;
    }
    pvars->f1A0 = moby->pos.z - 10.0f;
    if (pvars->w250 != 0) {
        pvars->f210 = 1.0f;
    }
    if (D_001D545C == 0xC) {
        pvars->f210 = 0.5f;
    }
    pvars->w1DC = pvars->w4DC;
    if (D_001D545C == 0xD) {
        pvars->f1A0 = moby->pos.z - 30.0f;
    }
    pvars->pBC = bc;
    pvars->f70 = 0.7f;
    pvars->f74 = 0.3f;
    pvars->f78 = 1.0f;
    pvars->f7C = 2.0f;
    pvars->f80 = 1.4835298f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.008f;
    func_L01_0045BD78(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->w4E4 != 0) {
        pvars->f78 = 0.7f;
        pvars->f7C = 0.7f;
        pvars->wA8 |= 4;
        moby->flags |= 0x100;
        pvars->f80 = 12.566371f;
        pvars->w318 = 1;
        pvars->wA8 |= 1;
    }
    if (pvars->max_health == 0) {
        pvars->max_health = 0x14;
        pvars->health = 20.0f;
    }
    pvars->f40 = 1.2f;
    pvars->b38 = 1;
    pvars->b39 = 1;
    if (pvars->w4E0 == 0) {
        pvars->gun = func_003C24B0(0x194E, 0x80);
        if (pvars->gun != 0) {
            func_L01_00456160(pvars->gun, moby);
            pvars->gun->h32 = moby->h32;
            pvars->w240 = pvars->gun;
        }
    }
    pvars->b3E = 1;
    pvars->b5E = 0;
    pvars->infected = 0;
    pvars->w2F0 = 0;
    pvars->h2F4 = 0;
    pvars->w2F8 = 0;
    pvars->w360 = 0;
    if (pvars->w250 > 0) {
        iface = func_L01_0043B548_00361208(0x19E1, 0x6C);
        pvars->w250 = -1;
        if (moby->b43 != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        pvars->b25E = 0x1C;
        pvars->b25F = 9;
        iface->fn0(moby);
        if (pvars->gun != 0) {
            func_003C2880(pvars->gun);
            pvars->gun = 0;
            pvars->w240 = 0;
        }
        return 0;
    }
    if (pvars->w374 != 0) {
        if (pvars->w380 != 0) {
            pvars->v320 = moby->pos;
        }
        func_L01_004450F0(moby, 0x1A, 7);
        moby->w98 = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        if (pvars->gun != 0) {
            pvars->gun->flags |= 0x41;
            pvars->gun->flags &= 0xEFFF;
            pvars->gun->w98 = 0;
            func_L01_004AA7E8(pvars->gun, 1);
        }
    } else if (pvars->w4E0 != 0) {
        func_L04_00362DF0_00361208(moby);
    } else {
        func_L01_004450F0(moby, 1, 1);
        if (moby->b43 != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        if (pvars->w4A0 != 0 && moby->b43 != 4) {
            func_003C3A10(moby, 4, 0, 0);
        }
        if (pvars->d310 != -1) {
            func_L01_004450F0(moby, 5, 6);
        }
        if (pvars->w300 != -1) {
            func_L01_004450F0(moby, 2, -1);
        } else if (pvars->w318 == 0) {
            func_L01_004450F0(moby, 4, -1);
        }
    }
    if (D_001D545C == 0x10 && pvars->w4E4 != 0) {
        func_0038CF68(&from, &moby->vE0, 2.0f);
        func_0038CF68(&from, &moby->vE0, -1.0f);
        if (func_003D3CB0(&from, &to, 0, moby, 0) != 0) {
            moby->pos = D_L04_001E95A0;
        }
    }
    return 1;
}
/* localdecomp:end func_L04_00361208 */

/* localdecomp:start func_L04_00361948 */
extern void func_003C2EC0(void *, s32, void *);
extern void func_003A52A0();
extern u8 *func_L01_003A8CF0(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_003AEA58(void *, void *, void *, s32, f32);
extern s32 D_001D545C;
extern f32 D_L04_001DD6E4;
__asm__(".extern D_L04_001DD6E4, 4");

/* Fires one shot of the volley: muzzle flash, then a projectile whose direction blends from the
   aim point towards the gun's forward by n / dd, if nothing blocks the barrel. Infected ones
   fire with the extra damage flag 0x10000. */
void func_L04_00361948(u8 *moby, u8 *pvars, s32 shot, s32 shot_count) {
    vu0_v4 to_aim;
    vu0_v4 forward;
    vu0_v4 velocity;
    vu0_v4 muzzle[4];
    vu0_v4 a;
    vu0_v4 b;

    func_003C2EC0(*(void **)(pvars + 0x2FC), 0, muzzle);
    func_003A52A0(0, 0, moby);
    a = muzzle[3];
    b = muzzle[0];
    func_L01_003A8CF0(moby, &a, &b, 0.649999976f);
    vec_sub_ba(&to_aim, pvars + 0x220, &muzzle[3]);
    func_0038CF68(&to_aim, &to_aim, D_L04_001DD6E4 * 0.0200000014f);
    if (*(s32 *)(pvars + 0x4E4) == 0) {
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) > 1.04719758f) {
            func_0038CF68(&to_aim, &muzzle[0], D_L04_001DD6E4 * 0.0200000014f);
        }
    }
    func_0038CF68(&forward, &muzzle[0], D_L04_001DD6E4 * 0.0200000014f);
    func_0038CDF8(&velocity, &to_aim, &forward, (f32)shot / (f32)shot_count);
    if (D_001D545C == 0xD) {
        if (velocity.z < -0.17453292f) {
            velocity.z = -0.17453292f;
        }
    }
    func_003C2F58(*(void **)(pvars + 0x2FC), 0, &b);
    func_003C2F58(moby, 0, &a);
    if (func_003D3CB0(&a, &b, 0x10, moby, 0) == 0) {
        if (pvars[0x5F] != 0) {
            func_L01_003AEA58(moby, &velocity, &muzzle[3], 0x10001, pvars[0x44]);
        } else {
            func_L01_003AEA58(moby, &velocity, &muzzle[3], 1, pvars[0x44]);
        }
    }
}
/* localdecomp:end func_L04_00361948 */

/* localdecomp:start func_L04_00361BD0 */
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L02_00431568(void *, void *, s32, f32, f32, f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 D_L04_001DD6E0;
__asm__(".extern D_L04_001DD6E0, 4");
extern f32 D_L04_001DD6CC;
__asm__(".extern D_L04_001DD6CC, 4");

/* Moves the Tyhrranoid towards the point t along its post direction and turns its yaw towards a
   heading swung from the post yaw by the angle to the aim point, clamped to D_L04_001DD6E0
   degrees. */
void func_L04_00361BD0(u8 *moby, u8 *pvars, f32 distance) {
    vu0_v4 point;
    vu0_v4 to_aim;
    f32 swing;
    f32 max_swing;

    func_0038CF68(&point, pvars + 0x330, D_L04_001DD6CC * distance);
    vec_add_ab(&point, &point, pvars + 0x320);
    vec_sub_ab(&to_aim, pvars + 0x220, &point);
    swing = 3.1415927f - func_0038DBA0(*(f32 *)(pvars + 0x36C), func_0038D160(to_aim.x, to_aim.y));
    max_swing = D_L04_001DD6E0 * 0.017453292f;
    if (max_swing < swing) {
        swing = max_swing;
    }
    if (0.0f < func_0038CE68(pvars + 0x330, &to_aim)) {
        swing = func_0038DB00(*(f32 *)(pvars + 0x36C), swing);
    } else {
        swing = func_0038DAB8(*(f32 *)(pvars + 0x36C), swing);
    }
    func_L02_00431568(moby, &point, 0x10, func_0038D160(point.x - *(f32 *)(moby + 0x10), point.y - *(f32 *)(moby + 0x14)), -1.0f, -1.0f, -1.0f);
    func_L01_0045BD10(moby, swing);
}
/* localdecomp:end func_L04_00361BD0 */

/* localdecomp:start func_L04_00361D20 */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 D_L04_001DD6E0;
__asm__(".extern D_L04_001DD6E0, 4");

/* Returns 1 when pvar +0x308 is set, the Tyhrranoid is not infected, and the aim point lies
   within D_L04_001DD6E0 degrees of directly behind the post yaw. */
s32 func_L04_00361D20(void *moby, u8 *pvars) {
    vu0_v4 to_aim;
    if (*(s32 *)(pvars + 0x308) == 0) {
        return 0;
    }
    if (pvars[0x5F] != 0) {
        return 0;
    }
    vec_sub_ba(&to_aim, pvars + 0x220, pvars + 0x320);
    if (3.1415927f - func_0038DBA0(*(f32 *)(pvars + 0x36C), func_0038D160(to_aim.x, to_aim.y)) < D_L04_001DD6E0 * 0.017453292f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00361D20 */

/* localdecomp:start func_L04_00361DB8 */
/* Always returns 0; it tests the state (+0x20) and animation (+0x95) but both paths give 0. */
s32 func_L04_00361DB8(u8 *moby) {
    u8 sequence;
    if ((u32)(moby[0x20] - 0x12) >= 7) {
        sequence = moby[0x95];
        if (sequence != 5 && sequence != 8 && sequence != 7) {
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00361DB8 */

/* localdecomp:start func_L04_00361DF8 */
typedef struct {
    char pad0[0x80];
    vu0_v4 pos;
    char pad90[0xD0 - 0x90];
    vu0_v4 vD0;
    char padE0[0x25C0 - 0xE0];
    void *moby;
} Hero_00361DF8;

typedef struct {
    char pad0[0x6C];
    f32 f6C;
    char pad70[0xF0 - 0x70];
} Row_00361DF8;

extern void func_003C7C38(Moby_00360D80 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(Moby_00360D80 *);
extern s32 func_L04_00361DB8_00361DF8(Moby_00360D80 *, Vars_00360D80 *);
extern void func_L01_004450F0(Moby_00360D80 *, s32, s32);
extern void func_003C3A10(Moby_00360D80 *, s32, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0044FD88(Moby_00360D80 *, Moby_00360D80 *, s32, s32);
extern s32 func_L01_00452FB0(Moby_00360D80 *, void *, s32, s32, s32);
extern void func_003A52A0(s32, s32, Moby_00360D80 *);
extern void func_L01_00445BE0(s32, s32);
extern void func_L04_003627C8(Moby_00360D80 *);
extern s32 func_L01_00452860(Moby_00360D80 *, void *, s32);
extern void func_L01_00459C50(s32);
extern void func_L04_00362568(Moby_00360D80 *);
extern void func_L01_00456BD0(Moby_00360D80 *, s32);
extern void func_L01_00456C98(Moby_00360D80 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_00456500(void *, s32);
extern vu0_v4 D_L04_001E2840;
extern Moby_00360D80 *D_L04_001E0E78;
extern Row_00361DF8 D_L04_002C5F40[];
extern u8 D_00142637[];
extern s32 D_L04_001D67C4;
extern s32 D_L04_001DF940;
extern s32 D_001D545C;
extern Hero_00361DF8 D_001A4BE0;

/* Perception and damage for the Three-Eyed Tyhrranoid: handles hits, infection and death, keeps
   the gun on its joint and looks for targets every 8th frame. Returns 1 when it has died and
   must be removed. */
s32 func_L04_00361DF8(Moby_00360D80 *moby) {
    Vars_00360D80 *pvars = moby->pv;
    s32 i;
    s32 old_health;
    s32 reaction;
    u8 t;

    if (0.0f < pvars->health) {
        for (i = 0; i < 8; i++) {
            if (pvars->attached[i] != 0) {
                pvars->attached[i]->w98 = pvars->attached[i]->cls->w10;
                func_003C7C38(pvars->attached[i]);
            }
        }
    }
    if (moby->b31 != 0 && func_L01_0040E548(&D_L04_001E2840, &moby->pos) < 576.0f) {
        func_L01_004472C0(moby);
        moby->b6F = 0x16;
    }
    if (pvars->b3E == 2) {
        func_L04_00362568(moby);
        return 1;
    }
    if (pvars->b61 == 0x3F && func_L04_00361DB8_00361DF8(moby, pvars) != 0) {
        func_L01_004450F0(moby, 0x1D, -1);
        if (moby->b43 != 0x14) {
            func_003C3A10(moby, 0x14, 1, 2);
        }
    }
    if (D_L04_001E0E78 != 0 && func_L04_00361DB8_00361DF8(moby, pvars) != 0 &&
        func_0038CF38(&moby->pos, &D_L04_001E0E78->pos) < 6.0f &&
        pvars->health <= (D_L04_002C5F40 + D_00142637[0])->f6C) {
        func_L01_004450F0(moby, 0x1D, -1);
        if (moby->b43 != 0x14) {
            func_003C3A10(moby, 0x14, 1, 2);
        }
    }
    if (pvars->gun != 0) {
        func_L01_0044FD88(moby, pvars->gun, 0, 0);
    }
    old_health = pvars->health;
    if (pvars->w4E4 != 0) {
        reaction = func_L01_00452FB0(moby, pvars->x160, 0, 0, 1);
        if (reaction != 0) {
            if (reaction >= 2) {
                func_003A52A0(5, 0, moby);
            }
            for (i = 0; i < 8; i++) {
                if (pvars->attached[i] != 0) {
                    pvars->attached[i]->w98 = 0;
                    func_003C7C38(pvars->attached[i]);
                }
            }
            if (moby->b21 != 0xFF) {
                func_L01_00445BE0(moby->b21, 0);
            }
            func_L04_003627C8(moby);
        }
    } else if (func_L01_00452FB0(moby, pvars->x160, 0, 0, 0) != 0) {
        func_003A52A0(5, 0, moby);
        for (i = 0; i < 8; i++) {
            if (pvars->attached[i] != 0) {
                pvars->attached[i]->w98 = 0;
                func_003C7C38(pvars->attached[i]);
            }
        }
        if (moby->b21 != 0xFF) {
            func_L01_00445BE0(moby->b21, 0);
        }
        func_L04_003627C8(moby);
    }
    if (pvars->health < (f32)old_health) {
        pvars->w2F8 = 1;
        func_L04_003627C8(moby);
    }
    func_L01_00452860(moby, &pvars->health, 0);
    if (pvars->infected != 0 && D_001D545C == 0x16 && pvars->w50C == 0) {
        pvars->w50C = 1;
        if (++D_L04_001D67C4 >= 15) {
            func_L01_00459C50(0x17);
        }
    }
    if (pvars->b5E != 0) {
        func_L04_00362568(moby);
        return 1;
    }
    if (((*(unsigned long *)&moby->b30 & 0x104100000000L) != 0x4100000000L || moby->w98 != 0) && 0.0f < pvars->health) {
        if (pvars->infected != 0) {
            func_L01_00456BD0(moby, 5);
        } else if (D_001D545C != 9 || moby->hB2 == 0xCA || moby->b95 == 3 || moby->b95 == 5) {
            func_L01_00456BD0(moby, 3);
        }
    }
    if ((moby->hB2 + 8) % 8 == D_L04_001DF940 % 8) {
        if (pvars->infected != 0) {
            if (moby->b95 == 1) {
                func_L01_00456C98(moby, pvars->w2E0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2E4, 10.0f, 1.0f);
            } else {
                func_L01_00456C98(moby, pvars->w2E8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2EC, 10.0f, 1.0f);
            }
        } else if (moby->b95 == 1 || moby->b95 == 8) {
            func_L01_00456C98(moby, pvars->w2E0, 0, 0, 0, 0, 1, pvars->w500 != 0, 0, pvars->w510 != 0, pvars->f2E4, 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, pvars->w2E8, 0, 0, 0, 0, 1, pvars->w500 != 0, 0, pvars->w510 != 0, pvars->f2EC, 10.0f, 1.0f);
        }
    }
    if (pvars->w4D0 != -1 && pvars->w4D4 != -1 && (pvars->h234 != 1 || D_001D545C == 0x1D)) {
        t = moby->b95;
        if (t == 1 || t == 4 || t == 2 || (D_001D545C == 0x1D && t == 3)) {
            if (func_L01_00456500(&D_001A4BE0.pos, pvars->w4D0) != 0) {
                pvars->w4D8 = 1;
                pvars->w230 = D_001A4BE0.moby;
                pvars->v220 = D_001A4BE0.vD0;
            } else {
                pvars->w4D8 = 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00361DF8 */

/* localdecomp:start func_L04_00362490 */
typedef struct {
    void (*fn0)(void *);
    void (*fn4)(void *);
} Iface;

typedef struct {
    char pad0[0x240];
    s32 unk240;
    char pad244[0x250 - 0x244];
    s32 unk250;
    char pad254[0x2FC - 0x254];
    void *unk2FC;
    char pad300[0x4E0 - 0x300];
    s32 unk4E0;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;

extern void func_003C2880(void *);
extern Iface *func_L01_0043B548(s32, s32);
extern void func_L04_00362DF0(Moby *);

/* Removes a dead Tyhrranoid and its gun. Depending on its pvars it instead goes through the
   class 0x19E1 routine (with a second call when arg1 is set) or through func_L04_00362DF0. */
void func_L04_00362490(Moby *moby, s32 extra) {
    Vars *pvars = moby->vars;
    Iface *iface;

    if (pvars->unk2FC != 0) {
        func_003C2880(pvars->unk2FC);
        pvars->unk2FC = 0;
        pvars->unk240 = 0;
    }
    if (pvars->unk250 != 0) {
        iface = func_L01_0043B548(6625, 108);
        iface->fn0(moby);
        if (extra != 0) {
            iface->fn4(moby);
        }
    } else if (pvars->unk4E0 != 0) {
        func_L04_00362DF0(moby);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_00362490 */
