#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_0034C9F0 */
typedef struct { vu0_v4 a; vu0_v4 b; } G_34C9F0;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C3D30(void *, s32, f32, void *);
extern s32 func_003D5630(void);

/* Looks for a drop just ahead of the moby: returns 0 when the ground 1 unit along its yaw is not
   lower than it by more than the pvar limit at +0x7C. Otherwise returns 1 if there is ground to
   land on 3.5 units ahead (storing its height at +0xA18), and 2 if there is not. */
s32 func_L02_0034C9F0(u8 *moby) {
    u8 *pvars;
    vu0_v4 probe, ahead;
    G_34C9F0 ground_segment;
    f32 ground_z;

    probe = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    ahead.x = func_0038D098(*(f32 *)(moby + 0xF8));
    ahead.y = func_0038D0B0(*(f32 *)(moby + 0xF8));
    ahead.z = 0.0f;
    vec_add_ab(&probe, &probe, &ahead);
    ground_z = func_003C3D30(&probe, 0x20, 2.0f, 0);
    if (!(ground_z < *(f32 *)(moby + 0x18))) return 0;
    if (!(*(f32 *)(pvars + 0x7C) < __builtin_fabsf(ground_z - *(f32 *)(moby + 0x18)))) return 0;
    ahead.x = func_0038D098(*(f32 *)(moby + 0xF8)) * 3.5f;
    ahead.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * 3.5f;
    ahead.z = 0.0f;
    vec_add_ab(&probe, moby + 0x10, &ahead);
    ground_z = func_003C3D30(&probe, 0, 1.0f, 0);
    if (*(f32 *)(moby + 0x18) - 5.0f < ground_z) {
        ground_segment.a = probe;
        ground_segment.b = probe;
        ground_segment.b.z = ground_z - 2.0f;
        if (func_003D5630() != 0) goto hit;
    }
    return 2;
hit:
    *(f32 *)(pvars + 0xA18) = ground_z;
    return 1;
}
/* localdecomp:end func_L02_0034C9F0 */

/* localdecomp:start func_L02_0034CB58 */
typedef struct Vec_34CB58 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_34CB58;

typedef struct Moby_34CB58 Moby_34CB58;

struct Moby_34CB58 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec_34CB58 pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ u8 *p024;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ u16 mode_flags;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 sequence;
    /* 0x043 */ u8 target_sequence;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ f32 f048;
    /* 0x04C */ u8 pad4C[0x60 - 0x4C];
    /* 0x060 */ u8 b060;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ u8 *pv;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 previous_state;
    /* 0x095 */ u8 sub_state;
    /* 0x096 */ u16 state_frames;
    /* 0x098 */ s32 collision;
    /* 0x09C */ u8 pad9C[0xB0 - 0x9C];
    /* 0x0B0 */ u8 bB0;
    /* 0x0B1 */ u8 padB1;
    /* 0x0B2 */ u16 hB2;
    /* 0x0B4 */ u8 padB4[0xBC - 0xB4];
    /* 0x0BC */ u8 bBC;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ Vec_34CB58 vC0;
    /* 0x0D0 */ Vec_34CB58 vD0;
    /* 0x0E0 */ u8 padE0[0xF8 - 0xE0];
    /* 0x0F8 */ f32 yaw;
};

typedef struct Pv_34CB58 {
    u8 pad0[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 max_health;
    u8 pad36[0xE];
    /* 0x044 */ u8 b044;
    u8 pad45[0x5F];
    /* 0x0A4 */ f32 f0A4;
    u8 padA8[0x68];
    /* 0x110 */ Vec_34CB58 v110;
    /* 0x120 */ s32 i120;
    u8 pad124[0x3C];
    /* 0x160 */ u8 x160[0xC0];
    /* 0x220 */ Vec_34CB58 target_pos;
    /* 0x230 */ s32 i230;
    /* 0x234 */ s16 h234;
    u8 pad236[0x6E];
    /* 0x2A4 */ f32 f2A4;
    /* 0x2A8 */ f32 f2A8;
    u8 pad2AC[0x20];
    /* 0x2CC */ f32 f2CC;
    /* 0x2D0 */ s32 i2D0;
    u8 pad2D4[0x2];
    /* 0x2D6 */ s16 h2D6;
    /* 0x2D8 */ s32 i2D8;
    u8 pad2DC[0xC];
    /* 0x2E8 */ s32 i2E8;
    /* 0x2EC */ Moby_34CB58* projectile;
    /* 0x2F0 */ Vec_34CB58 v2F0;
    /* 0x300 */ Vec_34CB58 v300;
    u8 pad310[0x60C];
    /* 0x91C */ s32 i91C;
    /* 0x920 */ s32 phase;
    u8 pad924[0x4];
    /* 0x928 */ s32 i928;
    /* 0x92C */ s32 i92C;
    u8 pad930[0x4];
    /* 0x934 */ s32 i934;
    u8 pad938[0x4];
    /* 0x93C */ s32 i93C;
    /* 0x940 */ u8 x940[0x68];
    /* 0x9A8 */ f32 f9A8;
    u8 pad9AC[0x14];
    /* 0x9C0 */ Vec_34CB58 v9C0;
    u8 pad9D0[0x4];
    /* 0x9D4 */ s32 i9D4;
    /* 0x9D8 */ s32 i9D8;
    u8 pad9DC[0x60];
    /* 0xA3C */ s32 iA3C;
} Pv_34CB58;

typedef struct Hero_34CB58 {
    /* 0x0000 */ u8 pad0[0x80];
    /* 0x0080 */ Vec_34CB58 v80;
    /* 0x0090 */ u8 pad90[0xE0 - 0x90];
    /* 0x00E0 */ f32 fE0;
    /* 0x00E4 */ f32 fE4;
    /* 0x00E8 */ u8 padE8[0x1B8 - 0xE8];
    /* 0x01B8 */ s32 i1B8;
    /* 0x01BC */ u8 pad1BC[0x1DC - 0x1BC];
    /* 0x01DC */ s16 h1DC;
    /* 0x01DE */ u8 pad1DE[0xBDC - 0x1DE];
    /* 0x0BDC */ s16 hBDC;
    /* 0x0BDE */ u8 padBDE[0xC18 - 0xBDE];
    /* 0x0C18 */ f32 fC18;
    /* 0x0C1C */ u8 padC1C[0x1228 - 0xC1C];
    /* 0x1228 */ s32 held;
    /* 0x122C */ u8 pad122C[0x25C0 - 0x122C];
    /* 0x25C0 */ Moby_34CB58 *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 pad25C8[0x2808 - 0x25C8];
    /* 0x2808 */ Moby_34CB58 *m2808;
    /* 0x280C */ u8 pad280C[0x2824 - 0x280C];
    /* 0x2824 */ f32 pickup;
    /* 0x2828 */ u8 pad2828[0x2850 - 0x2828];
    /* 0x2850 */ s32 health;
} Hero_34CB58;

typedef struct Ent_34CB58 {
    u8 pad0[4];
    s32 i4;
    u8 pad8[0x2C - 8];
} Ent_34CB58;

typedef struct Rec80_34CB58 {
    u8 pad0[0x30];
    Vec_34CB58 v30;
    u8 pad40[0x30];
    Vec_34CB58 v70;
} Rec80_34CB58;

typedef struct Child_34CB58 {
    Vec_34CB58 v00;
    u8 pad10[4];
    f32 f14;
    u8 pad18[8];
    s32 i20;
    u8 pad24[0x30 - 0x24];
    Vec_34CB58 v30;
} Child_34CB58;

typedef struct Cell_34CB58 {
    u8 pad0[0x144];
    Moby_34CB58 *m144;
    Moby_34CB58 *m148;
} Cell_34CB58;

typedef struct Flags_34CB58 {
    u8 pad0[0x24];
    s32 i24;
    u8 pad28[0x6C - 0x28];
    s32 i6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 i94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} Flags_34CB58;

extern Hero_34CB58 D_001A4BE0;
extern u8 D_001A4C60[];
extern Vec_34CB58 D_001A4CC0;
extern Ent_34CB58 D_002F3D10[];
extern u8 D_00142BA0[];
extern s32 D_00142668[];
extern u8 D_001426E5[];
extern u8 D_001426E6[];
extern u8 D_001426E7[];
extern u8 D_001BBE90[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D6690;
extern s32 D_001D6694;
extern s32 D_001D67A0;
extern s32 D_001D67A4;
extern Flags_34CB58 D_001CCFD0;
extern s32 D_L02_001DE4C0[];
extern s32 D_L02_001DE4C0_m;
__asm__(".extern D_L02_001DE4C0_m, 16");
extern s32 D_001DE4C0_sda;
__asm__(".extern D_001DE4C0_sda, 4");
extern s32 D_L02_001DE5C4;
__asm__(".extern D_L02_001DE5C4, 16");
extern s32 D_001DE5C4_sda;
__asm__(".extern D_001DE5C4_sda, 4");
extern s32 D_L02_001DCF78;
__asm__(".extern D_L02_001DCF78, 4");
extern f32 D_L02_001DE2D0;
extern f32 D_001DE2D0_sda;
__asm__(".extern D_001DE2D0_sda, 4");
extern Rec80_34CB58 *D_L02_001DEA80;
extern u8 D_L02_001DE364;
__asm__(".extern D_L02_001DE364, 16");
extern u8 D_L02_001DE365;
__asm__(".extern D_L02_001DE365, 16");
extern u8 D_L02_001DE366;
__asm__(".extern D_L02_001DE366, 16");
extern u8 D_001DE366_sda;
__asm__(".extern D_001DE366_sda, 1");
extern u8 D_L02_001E7E00[];
extern u8 D_L02_001E1300[];

extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_003C2EC0(void *, s32, void *);
extern s32 func_L01_00446780(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern s32 func_0039EF28();
extern s32 func_0039EC28(s32, s32);
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void func_003C2880(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L01_0041A5B0(s32, s32);
extern void func_L01_0043B510(s32);
extern void func_L01_0044CCC8(s32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00451F60(s32, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_004561E0(void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004BA800(void);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern s32 func_L01_00513EF0(void);
extern void func_L02_003F4BE8(s32, s32);
extern s32 func_L02_0034F710(u8 *);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CED8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_003C3D30(void *, s32, f32, void *);
extern void func_L01_004443E8(s32, s32, s32);
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L02_0034FC40(void *);
extern void func_L02_0034FC88(u8 *);
extern void func_L02_00351838(void);
extern void func_L02_00351950(void *);
extern void func_L02_003519F0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L01_0044FD88(void *, s32, s32, s32);
extern void func_L02_00350030(void *, s32);
extern s32 func_L01_0045AA30(void *, void *);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_003C41A0(f32 *, f32, void *, f32, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00445AD0(s32, s32, s32);

/* Update of the armed enemy that throws a returning projectile, probably Florana's boss. It runs
   the script states in the sub-state byte (intro, popups, defeat rewards and the exit cutscene)
   and then the combat states: moving, blocking and countering the hero's attacks, throwing and
   catching the projectile, and changing phase at two thirds and one third health. */
void func_L02_0034CB58(Moby_34CB58 *moby) {
    s32 dead;
    Pv_34CB58 *pvars;
    Vec_34CB58 a;
    Vec_34CB58 b;
    u8 *p;
    u8 *global_flags;
    u8 r, g, bl;
    Vec_34CB58 c;
    Vec_34CB58 d;
    Vec_34CB58 e;
    Vec_34CB58 f;

    pvars = (Pv_34CB58 *)moby->pv;
    if (func_L02_0034F710((u8 *)moby)) {
        func_003C2880(pvars->projectile);
        pvars->projectile = 0;
        func_003C2880(moby);
        return;
    }
    if (pvars->health <= 0.0f) {
        D_001A4BE0.h1DC = 2;
    }
    global_flags = D_00142BA0;
    if ((*(s32 *)(global_flags + 0x6C) & 0x2000) && D_001DE4C0_sda < 5) {
        func_003C2880(pvars->projectile);
        pvars->projectile = 0;
        func_003C2880(moby);
        return;
    }
    if (D_001A4BE0.held == 9) {
        D_L02_001DE5C4++;
    } else {
        D_001DE5C4_sda = 0;
    }
    if (moby->sub_state == 2 && D_L02_001DE5C4 >= 0x5DD) {
        func_L01_0041A5B0(0x13D7, 0x104);
        D_L02_001DE5C4 = 0;
    }
    switch (moby->sub_state) {
    case 0:
        if (func_L01_004561E0(moby)) {
            pvars->h2D6 = (func_00382498(0, 30) * 5 + 2) / 6;
        }
        if (pvars->f2CC == 0.0f) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            pvars->projectile->mode_flags |= 0x41;
            pvars->projectile->mode_flags &= 0xEFFF;
            pvars->projectile->collision = 0;
            func_L01_004AA7E8(pvars->projectile, 1);
            if (!(func_0038CF38(&moby->pos, &D_001A4BE0.moby->pos) < 10.0f) && !func_L01_00456500(&D_001A4BE0.v80, pvars->i93C)) {
            } else if (func_00392B20(D_L02_001E7E00, 0x6B)) {
                func_00392C78(D_L02_001E7E00);
                func_L01_004450F0(moby, 3, 5);
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
                pvars->projectile->mode_flags |= 0x41;
                pvars->projectile->mode_flags &= 0xEFFF;
                pvars->projectile->collision = 0;
                func_L01_004AA7E8(pvars->projectile, 1);
            }
        }
        if (pvars->h234 == 1 && func_0038CB00(&pvars->h2D6)) {
            func_L01_004450F0(moby, 0x11, 2);
            if (moby->target_sequence != 0x10) {
                func_003C3A10(moby, 0x10, 0, 8);
            }
            break;
        }
        if (pvars->i2D8 != 0) {
            if (func_0038CB00(&pvars->h2D6)) {
                func_L01_004450F0(moby, 4, 1);
                pvars->i2D8 = 0;
                if (pvars->i2D0 < 250) {
                    pvars->i2D0 = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 4:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        if (!func_L01_004BA800()) {
            a.z = 315.0f;
            a.x = 423.0f;
            a.y = 571.366f;
            b.z = 2.5307274f;
            b.x = 0.0f;
            b.y = 0.0f;
            func_L01_004F50C8(&a, &b, 0, 1);
            if (pvars->projectile) {
                func_003C2880(pvars->projectile);
                pvars->projectile = 0;
            }
            D_001426E7[0] = 1;
            func_0039EF28();
            func_L01_0044CCC8(3);
            func_0039EF28();
            D_001A4BE0.pickup = 2.125f;
            if (moby->hB2 & 1) {
                if (((D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] >> 4) & 7) != 7) {
                    D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] += 0x10;
                }
            } else {
                if ((D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] & 7) != 7) {
                    D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] += 1;
                }
            }
            func_L01_0043B510(moby->bB0);
            D_001D6694 = 3;
            D_001D6690 = -2;
            func_003A0EC0(6, 2, 1, 3, 0);
            func_003C2880(moby);
            return;
        }
        break;
    case 5:
        if (!func_L01_004BA800()) {
            Rec80_34CB58 *rec = (Rec80_34CB58 *)((u8 *)D_L02_001DEA80 + (pvars->i934 << 7));
            r = D_L02_001DE364;
            g = D_L02_001DE365;
            bl = D_L02_001DE366;
            func_L01_004F50C8(&rec->v30, &rec->v70, 0, 1);
            D_001426E5[0] = 1;
            D_L02_001DE364 = r;
            D_L02_001DE365 = g;
            D_001DE366_sda = bl;
            func_0039EF28();
            func_L01_00451F60(0xC7A, -1, 0);
            if (pvars->projectile) {
                func_003C2880(pvars->projectile);
                pvars->projectile = 0;
            }
            if (moby->hB2 & 1) {
                if (((D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] >> 4) & 7) != 7) {
                    D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] += 0x10;
                }
            } else {
                if ((D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] & 7) != 7) {
                    D_001BBE90[((s16)moby->hB2 >> 1) + (D_001D545C_sda << 10)] += 1;
                }
            }
            func_L01_0043B510(moby->bB0);
            func_003C2880(moby);
            return;
        }
        break;
    case 1:
        if (pvars->h234 == 1) {
            func_L01_004450F0(moby, 0xD, 2);
        } else if (pvars->i2D0 == 0) {
            func_L01_004450F0(moby, 3, 0);
        }
        break;
    case 2:
        func_L01_0044E850(moby, pvars->x940, 3, 0.0432f, 0.43200004f);
        func_003C4138(&D_L02_001DE2D0, 0.0f, 0.060000002f);
        if (D_L02_001DCF78 == D_001D67A0 && D_001A4BE0.health <= 0) {
            D_001D67A0 = D_L02_001DCF78 + 1;
        }
        if (pvars->iA3C != 0 && D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
            pvars->iA3C = 0;
        }
        if (((Cell_34CB58 *)D_L02_001E1300)->m144 == 0) {
            ((Cell_34CB58 *)D_L02_001E1300)->m144 = moby;
            ((Cell_34CB58 *)D_L02_001E1300)->m148 = 0;
        }
        if (pvars->phase == 0) {
            if (pvars->health < (f32)pvars->max_health * 0.6666f) {
                if (moby->state != 15) {
                    if (moby->state != 16 && moby->state != 8 && moby->state != 5 && moby->state != 6 && moby->state != 9 && moby->state != 7) {
                        pvars->phase = 1;
                        func_L01_004450F0(moby, 5, -1);
                        if (moby->target_sequence != 8) {
                            func_003C3A10(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        if (pvars->phase == 1) {
            if (pvars->health < (f32)pvars->max_health * 0.3333f) {
                if (moby->state != 15) {
                    if (moby->state != 16 && moby->state != 8 && moby->state != 5 && moby->state != 6 && moby->state != 9 && moby->state != 7) {
                        pvars->phase = 2;
                        func_L01_004450F0(moby, 5, -1);
                        if (moby->target_sequence != 8) {
                            func_003C3A10(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        break;
    case 7:
        if (D_L02_001DE4C0_m >= 11) {
            D_L02_001DCF78 = D_001D67A0;
            if (D_001D67A0 == 1 && D_001D67A4 == 0) {
                if (!func_L01_00513EF0()) {
                    func_L02_003F4BE8(0xB76, 0xBB8);
                    D_001D67A4 = D_001D67A0;
                }
            } else if (D_001D67A0 - D_001D67A4 >= 2) {
                if (!func_L01_00513EF0()) {
                    func_L02_003F4BE8(0xB76, 0xBB8);
                    D_001D67A4 = D_001D67A0;
                }
            }
        }
        if (pvars->h234 == 1) {
            u8 *fl2 = D_00142BA0;
            if (!(*(s32 *)(fl2 + 0x6C) & 0x1000) && func_00392B20(D_L02_001E7E00, 0x6C)) {
                func_00392C78(D_L02_001E7E00);
                D_001A4BE0.health = D_00142668[0];
                func_L01_004450F0(moby, 3, 8);
                func_0039EC28(0, -1);
            } else {
                func_L01_004450F0(moby, 3, 6);
            }
        }
        break;
    case 8:
        if (!func_L01_004BA800()) {
            {
                Rec80_34CB58 *rec = (Rec80_34CB58 *)((u8 *)D_L02_001DEA80 + (pvars->i934 << 7));
                func_L01_004F50C8(&rec->v30, &rec->v70, 0, 1);
            }
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= *(u16 *)(moby->p024 + 0x44) & 0x1000;
            moby->collision = *(s32 *)(moby->p024 + 0x10);
            D_001426E6[0] = 1;
            func_0039EF28();
            func_L01_004450F0(moby, 0x11, 2);
            if (moby->target_sequence != 0x10) {
                func_003C3A10(moby, 0x10, 0, 8);
            }
        }
        break;
    case 6: {
        f32 one = 1.0f;
        func_003C4138(&D_L02_001DE2D0, one, 0.040000003f);
        if (D_L02_001DE2D0 == one) {
            D_L02_001DE2D0 = 1.5f;
        }
        if (one <= D_L02_001DE2D0) {
            {
                Rec80_34CB58 *rec = (Rec80_34CB58 *)((u8 *)D_L02_001DEA80 + (pvars->i934 << 7));
                func_L01_004F50C8(&rec->v30, &rec->v70, 0, 1);
            }
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= *(u16 *)(moby->p024 + 0x44) & 0x1000;
            moby->collision = *(s32 *)(moby->p024 + 0x10);
            D_001426E6[0] = 1;
            func_0039EF28();
            func_L01_004450F0(moby, 0x11, 2);
            if (moby->target_sequence != 0x10) {
                func_003C3A10(moby, 0x10, 0, 8);
            }
        }
        break;
    }
    case 3: {
        s32 flags;
        f32 h;
        if (pvars->health <= 0.0f) {
            func_L01_004561E0(moby);
            if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
            pvars->iA3C = 0;
        }
        flags = func_L01_00454370(moby, pvars->x160);
        h = func_003C3D30(&moby->pos, 2, 0.5f, 0);
        if (moby->pos.z != h) {
            moby->pos.z = moby->pos.z - 0.19600002f;
            if (moby->pos.z < h) {
                moby->pos.z = h;
            }
        }
        if (pvars->health <= 0.0f) {
            D_001A4BE0.pickup = 50.0f;
        }
        if (pvars->health <= 0.0f && (moby->b060 & 2) && D_001A4BE0.health > 0 && D_001A4BE0.state != 0x6A && D_001A4BE0.state != 0x7D && D_001A4BE0.state != 0x7E) {
            if (func_00392B20(D_L02_001E7E00, 0x6D)) {
                func_00392B20(D_L02_001E7E00, 0x6E);
                func_00392C78(D_L02_001E7E00);
                func_L01_004443E8((s32)moby, 0, 3);
                func_L01_004450F0(moby, 3, 4);
                moby->f048 = 0.0f;
            }
            func_L02_0034FC40(moby);
            return;
        }
        if (flags & 2) {
            if (0.0f < pvars->health) {
                func_L01_004450F0(moby, 0x11, 2);
                if (moby->target_sequence != 0x10) {
                    func_003C3A10(moby, 0x10, 0, 8);
                }
            }
        }
        break;
    }
    }
    /* Second switch: the per-frame behavior of each combat state. */
    switch (moby->state) {
    case 2:
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.07000001f, 0.07000001f, 0.010053097f, 0.25132743f);
        }
        {
            f32 f = func_L01_004395E0(moby);
            if (18.0f < f) {
                if (f < 28.0f) {
                    a = moby->vC0;
                    func_0038CF68(&a, &a, 3.0f);
                    vec_add_ab(&a, &a, &moby->pos);
                    func_L01_0045A748(moby, &a);
                }
            }
        }
        if (moby->b060 & 2) {
            moby->pos = pvars->v300;
        }
        break;
    case 3: {
        f32 k1 = 0.02f;
        f32 k2 = 0.3f;
        f32 ang, pit;
        u8 *hp;
        s32 on = 0;
        if (moby->target_sequence == 12) {
            on = 1;
            hp = D_001A4C60;
            if (func_0038CF38(&moby->pos, hp) < 8.0f) {
                Hero_34CB58 *hr = (Hero_34CB58 *)(hp - 0x80);
                ang = func_0038DBA0(moby->yaw, func_0038D160(hr->fE0 - moby->pos.x, hr->fE4 - moby->pos.y));
                if (ang < 1.5707964f) {
                    if (0.01f < func_0038CEA8(hp + 0x90)) {
                        pvars->i9D4 = 100;
                    } else {
                        func_0038CAD0(&pvars->i9D4);
                    }
                } else if (pvars->i9D4 != 0) {
                    pvars->i9D4 = 0;
                    pvars->v9C0 = D_001A4CC0;
                }
            } else if (pvars->i9D4 != 0) {
                pvars->i9D4 = 0;
                pvars->v9C0 = D_001A4CC0;
            }
            if (func_0038CAD0(&pvars->i9D8)) {
                pvars->i9D8 = (s32)((func_003824E0(90.0f, 120.0f) * 5.0f + 2.0f) / 6.0f);
                ang = func_0038DAB8(moby->yaw, func_003824E0(-90.0f, 90.0f) * 0.017453292f);
                pit = func_003824E0(0.0f, 30.0f) * 0.017453292f;
                func_00382760(&pvars->v9C0, 6.0f, ang, pit);
                vec_add_ab(&pvars->v9C0, &pvars->v9C0, &moby->pos);
            }
            if (pvars->i9D4 != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                a = D_001A4CC0;
            } else {
                a = pvars->v9C0;
            }
        }
        if (on) {
            b = moby->pos;
            b.z += 2.0f;
            vec_sub_ab(&c, &a, &b);
            ang = func_0038DB00(func_0038D160(c.x, c.y), moby->yaw);
            pit = -func_0038D160(func_0038CED8(&c), c.z);
            if (1.5707964f < ang) {
                ang = 1.5707964f;
            } else if (ang < -1.5707964f) {
                ang = -1.5707964f;
            }
            if (0.5235988f < pit) {
                pit = 0.5235988f;
            } else if (pit < -0.5235988f) {
                pit = -0.5235988f;
            }
            pvars->f2A4 = pit;
            pvars->f2A8 = ang * 0.6f;
            pvars->f9A8 = ang * 0.4f;
            func_L01_0044E850(moby, pvars->x940, 3, k1 * 1.44f, k2 * 1.44f);
        }
        break;
    }
    case 5: {
        Rec80_34CB58 *rec;
        if (func_L01_004561B8(moby)) {
            pvars->f0A4 = 0.1f;
            func_L01_0045BD78(moby, 0.0064000003f, 0.12000000476837158f, 0.010053097f, 0.25132743f);
        }
        rec = (Rec80_34CB58 *)((u8 *)D_L02_001DEA80 + (pvars->i91C << 7));
        func_L01_0045A748(moby, &rec->v30);
        if (func_0038CF38(&moby->pos, &rec->v30) <= pvars->f0A4) {
            pvars->f0A4 = 0.5f;
            func_L02_00350030(moby, pvars->phase);
            func_L01_004450F0(moby, 6, -1);
            if (moby->target_sequence != 2) {
                func_003C3A10(moby, 2, 0, 8);
            }
            func_L01_0045BD78(moby, 0.0064000003f, 0.12000000476837158f, 0.030997047f, 0.94945914f);
        }
        break;
    }
    case 6:
        if (func_L01_004561B8(moby)) {
            pvars->v2F0 = moby->pos;
        }
        if (moby->sequence == 2) {
            f32 d = func_L01_004395E0(moby);
            a = moby->pos;
            if (6.0f < d && d < 15.0f) {
                func_003C41A0(&a.z, pvars->v2F0.z + 2.5f, &pvars->i2E8, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&b, &a, &moby->pos);
                func_L01_0045AA30(moby, &b);
                func_L01_0045BD10(moby, ((Rec80_34CB58 *)((u8 *)D_L02_001DEA80 + (pvars->i91C << 7)))->v70.z);
            }
            if (func_L01_0044E1B8(moby, 22.0f)) {
                pvars->i2E8 = 0;
                if (moby->target_sequence != 4) {
                    func_003C3A10(moby, 4, 5, 5);
                }
                func_L01_004450F0(moby, 7, -1);
            }
        }
        break;
    case 7:
        if (moby->b060 & 2) {
            func_L01_004450F0(moby, 8, -1);
            if (moby->target_sequence != 3) {
                func_003C3A10(moby, 3, 0, 2);
            }
        }
        break;
    case 8:
        if (!func_L01_00445AD0(pvars->i92C, -1, 0) || moby->state_frames >= 0x12D) {
            func_L01_004450F0(moby, 9, -1);
            if (moby->target_sequence != 5) {
                func_003C3A10(moby, 5, 0, 2);
            }
        }
        break;
    case 9:
        if (moby->sequence == 5) {
            f32 d = func_L01_004395E0(moby);
            f32 t;
            Vec_34CB58 *pp = &moby->pos;
            a = *pp;
            if (0.0f < d && d < 5.0f) {
                f32 *pz = &a.z;
                t = func_003C3D30(pp, 0, 0.5f, 0);
                func_003C41A0(pz, t, &pvars->i2E8, 0.125f, 0.25f, 0.5f);
                vec_sub_ab(&b, &a, &moby->pos);
                func_L01_0045AA30(moby, &b);
            }
            if (moby->b060 & 2) {
                func_L01_004450F0(moby, 0xD, -1);
                if (moby->target_sequence != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
            }
        }
        break;
    case 10:
        if (moby->sequence == 10) {
            f32 dist = func_L01_004395E0(moby);
            a = moby->pos;
            if (5.0f < dist && dist < 14.0f) {
                b = D_001A4BE0.moby->vD0;
                func_0038CF68(&b, &b, 0.19444445f);
                vec_add_ba(&a, &a, &b);
                func_0038CF68(&c, &D_001A4BE0.moby->vC0, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->pos);
                func_L01_0045AA30(moby, &d);
            }
            if (func_L01_0044E1B8(moby, 16.0f)) {
                if (moby->target_sequence != 9) {
                    func_003C3A10(moby, 9, 0, 8);
                }
                func_L01_004450F0(moby, 0xE, -1);
            }
        }
        break;
    case 11:
        if (moby->sequence == 11) {
            f32 dist = func_L01_004395E0(moby);
            a = moby->pos;
            if (5.0f < dist && dist < 14.0f) {
                b = D_001A4BE0.moby->vD0;
                func_0038CF68(&b, &b, -0.16666667f);
                vec_add_ba(&a, &a, &b);
                func_0038CF68(&c, &D_001A4BE0.moby->vC0, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->pos);
                func_L01_0045AA30(moby, &d);
            }
            if (func_L01_0044E1B8(moby, 15.0f)) {
                if (moby->target_sequence != 9) {
                    func_003C3A10(moby, 9, 0, 8);
                }
                func_L01_004450F0(moby, 0xE, -1);
            }
        }
        break;
    case 12:
        if (moby->sequence == 11) {
            f32 dist = func_L01_004395E0(moby);
            a = moby->pos;
            if (5.0f < dist && dist < 14.0f) {
                b = D_001A4BE0.moby->vD0;
                func_0038CF68(&b, &b, -0.16666667f);
                vec_add_ba(&a, &a, &b);
                func_0038CF68(&c, &D_001A4BE0.moby->vC0, 0.13888889f);
                vec_add_ba(&a, &a, &c);
                vec_sub_ba(&d, &a, &moby->pos);
                func_L01_0045AA30(moby, &d);
                func_L01_0045BD10(moby, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y));
            }
            if (func_L01_0044E1B8(moby, 15.0f)) {
                if (moby->target_sequence != 9) {
                    func_003C3A10(moby, 9, 0, 8);
                }
                func_L01_004450F0(moby, 0xE, -1);
            }
        }
        break;
    case 20:
        if (func_L01_004561B8(moby)) {
            pvars->v2F0 = moby->pos;
        }
        if (moby->sequence == 2) {
            f32 d = func_L01_004395E0(moby);
            a = moby->pos;
            if (6.0f < d && d < 15.0f) {
                func_003C41A0(&a.z, pvars->v2F0.z + 2.5f, &pvars->i2E8, 0.8333334f, 0.8333334f, 1.1111112f);
                vec_sub_ab(&b, &a, &moby->pos);
                func_L01_0045AA30(moby, &b);
            }
            if (func_L01_0044E1B8(moby, 15.0f)) {
                pvars->i2E8 = 0;
                if (moby->target_sequence != 5) {
                    func_003C3A10(moby, 5, 0, 0);
                }
                func_L01_004450F0(moby, 9, -1);
            }
        }
        break;
    case 13:
        if (func_L01_004561B8(moby)) {
            pvars->i120 = 0;
            qzero(&pvars->v110);
            func_L01_0045BD78(moby, 0.0064000003f, 0.12000000476837158f, 0.010053097f, 0.25132743f);
        }
        func_L01_0045A748(moby, &pvars->target_pos);
        if (func_0038CF38(&moby->pos, &pvars->target_pos) < 4.0f) {
            if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.17453292f) {
                func_L01_004450F0(moby, 0xF, -1);
                if (moby->target_sequence != 0xE) {
                    func_003C3A10(moby, 0xE, 3, 5);
                }
            }
        }
        if (fabs_asm((f32)pvars->i928 - pvars->health) > 6.0f && pvars->phase != 0) {
            if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                func_L01_004450F0(moby, 0x11, -1);
                if (moby->target_sequence != 0x10) {
                    func_003C3A10(moby, 0x10, 0, 5);
                }
            }
        }
        if (pvars->phase == 2) {
            if (func_0038CF38(&moby->pos, &pvars->target_pos) < 13.0f) {
                if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.43633232f) {
                    func_L01_004450F0(moby, 0x11, -1);
                    if (moby->target_sequence != 0x10) {
                        func_003C3A10(moby, 0x10, 0, 5);
                    }
                }
            }
        }
        break;
    case 14:
        if (func_L01_004561B8(moby)) {
            qzero(&pvars->v110);
            pvars->i120 = 0;
            pvars->i928 = (s32)pvars->health;
            func_L01_0045BD78(moby, 0.0032000002f, 0.060000002f, 0.010053097f, 0.25132743f);
        }
        if (4.25f <= func_0038CF38(&moby->pos, &pvars->target_pos)) {
            func_L01_0045A748(moby, &pvars->target_pos);
        } else {
            func_L01_0045BD10(moby, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y));
        }
        if (func_0038CF38(&moby->pos, &pvars->target_pos) < 4.25f) {
            if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_pos.x - moby->pos.x, pvars->target_pos.y - moby->pos.y)) < 0.17453292f) {
                func_L01_004450F0(moby, 0xF, -1);
                if (moby->target_sequence != 0xE) {
                    func_003C3A10(moby, 0xE, 3, 5);
                }
            }
        }
        if (8.0f < func_0038CF38(&moby->pos, &pvars->target_pos)) {
            func_L01_004450F0(moby, 0xD, -1);
            if (moby->target_sequence != 8) {
                func_003C3A10(moby, 8, 0, 8);
            }
        }
        if (3.0f < fabs_asm((f32)pvars->i928 - pvars->health)) {
            func_L01_004450F0(moby, 0xD, -1);
            if (moby->target_sequence != 8) {
                func_003C3A10(moby, 8, 0, 5);
            }
        }
        if (moby->previous_state >= 0xA && moby->previous_state <= 0xC) {
            if (pvars->phase == 2) {
                if (D_001A4BE0.state != 0x13 || 4.5f < func_0038CF38(&moby->pos, &pvars->target_pos) ||
                    func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                    func_L01_004450F0(moby, 0x11, -1);
                    if (moby->target_sequence != 0x10) {
                        func_003C3A10(moby, 0x10, 0, 5);
                    }
                }
            }
        }
        if (pvars->phase != 0) {
            if (D_001A4BE0.state == 0x13) {
                if (func_0038CF38(&moby->pos, &pvars->target_pos) < 4.5f) {
                    if (func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                        Ent_34CB58 *e = &D_002F3D10[D_001A4BE0.hBDC];
                        if (e->i4 == 0 && moby->previous_state != 0xB) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xB, -1);
                        } else if (e->i4 == 1 && D_001A4BE0.fC18 < 13.0f) {
                            if (moby->target_sequence != 0xA) {
                                func_003C3A10(moby, 0xA, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xA, -1);
                        } else if (e->i4 == 2 && D_001A4BE0.fC18 < 8.0f) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xC, -1);
                        }
                    }
                }
            }
            if ((D_001A4BE0.state == 0x14 && func_0038CF38(&moby->pos, &pvars->target_pos) < 4.5f) || D_001A4BE0.state == 0x15) {
                if (func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                    if (D_001A4BE0.i1B8 >= 11) {
                        if (D_001A4BE0.i1B8 < 30) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 15: {
        f32 dist;
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.060000002f, 0.060000002f, 0.010053097f, 0.25132743f);
        }
        dist = func_L01_004395E0(moby);
        if (18.0f < dist && dist < 40.0f) {
            a = moby->vC0;
            func_0038CF68(&a, &a, 3.0f);
            vec_add_ab(&a, &a, &moby->pos);
            func_L01_0045A748(moby, &a);
        }
        if ((21.0f < dist && dist < 28.0f) || (42.0f < dist && dist < 50.0f)) {
            func_003C2EC0(moby, 0, &a);
            func_L01_00446780(moby, &d, 0.5f, 1, (f32)pvars->b044, 2.5f, 0, 1, 0);
            f = a;
            vec_add_ab(&e, &f, &d);
            func_L01_00446780(moby, &e, 0.5f, 1, (f32)pvars->b044, 2.5f, 0, 1, 0);
        }
        if (pvars->phase != 0) {
            if (D_001A4BE0.state == 0x13 && (dist < 20.0f || moby->sequence != 0xE) &&
                func_0038CF38(&moby->pos, &D_001A4BE0.v80) < 4.5f &&
                func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                Ent_34CB58 *en = &D_002F3D10[D_001A4BE0.hBDC];
                if (en->i4 != 1 && en->i4 != 2) {
                    if (moby->target_sequence != 0xB) {
                        func_003C3A10(moby, 0xB, 5, 2);
                    }
                    func_L01_004450F0(moby, 0xB, -1);
                }
            } else if ((dist < 20.0f || moby->sequence != 0xE) &&
                       ((D_001A4BE0.state == 0x14 && func_0038CF38(&moby->pos, &pvars->target_pos) < 4.5f) || D_001A4BE0.state == 0x15)) {
                if (func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                    if (D_001A4BE0.i1B8 >= 11) {
                        if (D_001A4BE0.i1B8 < 30) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xB, -1);
                        }
                    }
                }
            }
        }
        if (func_L01_0044E1B8(moby, 50.0f)) {
            s32 r;
            if (moby->target_sequence != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
            func_L01_004450F0(moby, 0xE, -1);
            if (D_001A4BE0.m2808 == moby || func_00382468(3) == 0) {
                func_L01_004450F0(moby, 0x15, -1);
                if (moby->target_sequence != 0xD) {
                    func_003C3A10(moby, 0xD, 0, 8);
                }
            }
            if (D_001A4BE0.m2808 == moby) {
                r = func_00382468(6);
                if (D_001CCFD0.i6C == 0 && D_001CCFD0.i24 == -1 && D_001CCFD0.i94 == 0) {
                    if (r == 0) {
                        pvars->iA3C = 1;
                    } else {
                        pvars->iA3C = 1;
                    }
                }
            }
        }
        break;
    }
    case 16: {
        f32 dist;
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.07000001f, 0.07000001f, 0.010053097f, 0.25132743f);
        }
        dist = func_L01_004395E0(moby);
        if (18.0f < dist && dist < 28.0f) {
            a = moby->vC0;
            func_0038CF68(&a, &a, 3.0f);
            vec_add_ab(&a, &a, &moby->pos);
            func_L01_0045A748(moby, &a);
        }
        if (21.0f < dist && dist < 28.0f) {
            func_003C2EC0(moby, 0, &a);
            func_L01_00446780(moby, &d, 0.5f, 1, (f32)pvars->b044, 2.0f, 0, 1, 0);
            f = a;
            vec_add_ab(&e, &f, &d);
            func_L01_00446780(moby, &e, 0.5f, 1, (f32)pvars->b044, 2.0f, 0, 1, 0);
        }
        if (moby->b060 & 2) {
            if (moby->target_sequence != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
            func_L01_004450F0(moby, 0xE, -1);
            if (D_001A4BE0.m2808 == moby || func_00382468(3) == 0) {
                func_L01_004450F0(moby, 0x15, -1);
                if (moby->target_sequence != 0xD) {
                    func_003C3A10(moby, 0xD, 0, 8);
                }
            }
        }
        break;
    }
    case 21:
        if (moby->b060 & 2) {
            func_L01_004450F0(moby, 0xE, -1);
            if (moby->target_sequence != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
        }
        if (pvars->phase != 0) {
            if (D_001A4BE0.state == 0x13) {
                if (func_0038CF38(&moby->pos, &pvars->target_pos) < 4.5f) {
                    if (func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                        Ent_34CB58 *e = &D_002F3D10[D_001A4BE0.hBDC];
                        if (e->i4 == 0 && moby->previous_state != 0xB) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xB, -1);
                        } else if (e->i4 == 1 && D_001A4BE0.fC18 < 13.0f) {
                            if (moby->target_sequence != 0xA) {
                                func_003C3A10(moby, 0xA, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xA, -1);
                        } else if (e->i4 == 2 && D_001A4BE0.fC18 < 8.0f) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xC, -1);
                        }
                    }
                }
            }
            if ((D_001A4BE0.state == 0x14 && func_0038CF38(&moby->pos, &pvars->target_pos) < 4.5f) || D_001A4BE0.state == 0x15) {
                if (func_0038DBA0(D_001A4BE0.moby->yaw, func_0038D160(moby->pos.x - D_001A4BE0.moby->pos.x, moby->pos.y - D_001A4BE0.moby->pos.y)) < 0.43633232f) {
                    if (D_001A4BE0.i1B8 >= 11) {
                        if (D_001A4BE0.i1B8 < 30) {
                            if (moby->target_sequence != 0xB) {
                                func_003C3A10(moby, 0xB, 4, 2);
                            }
                            func_L01_004450F0(moby, 0xB, -1);
                        }
                    }
                }
            }
        }
        break;
    case 17:
        if (func_L01_0044E1B8(moby, 16.0f)) {
            if (moby->sequence == 0x10) {
                Child_34CB58 *ch = (Child_34CB58 *)pvars->projectile->pv;
                moby->bBC = 1;
                pvars->projectile->state = 0;
                func_003C2EC0(moby, 0, &a);
                ch->f14 = 0.06f;
                if (func_0038CF38(&moby->pos, &pvars->target_pos) < 6.0f) {
                    ch->f14 = 0.32f;
                }
                ch->v00 = a;
                ch->v30 = pvars->target_pos;
                ch->i20 = pvars->i230;
                func_0038CF68(ch, ch, -1.0f);
                func_0038CF68(ch, ch, 0.70000005f);
                pvars->projectile->mode_flags &= 0xFFFD;
                pvars->projectile->mode_flags &= 0xFFFB;
            }
        }
        if (func_L01_0044E1B8(moby, 23.0f)) {
            if (moby->target_sequence != 0x11) {
                func_003C3A10(moby, 0x11, 0, 8);
            }
            func_L01_004450F0(moby, 0x12, -1);
        }
        if (func_L01_004561B8(moby)) {
            if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                dead = 1;
            } else {
                dead = 2;
            }
        }
        if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
            break;
        }
        break;
    case 18:
        if (moby->bBC == 0) {
            func_L01_004450F0(moby, 0x13, -1);
            if (moby->target_sequence != 0x12) {
                func_003C3A10(moby, 0x12, 0, 2);
            }
            pvars->projectile->mode_flags |= 2;
        }
        break;
    case 19:
        func_L02_00351950(pvars->projectile);
        func_L01_00404808(func_L02_00351838, pvars->projectile);
        func_L01_0044FD88(moby, (s32)pvars->projectile, 0, 0);
        if (moby->b060 & 2) {
            func_L01_004450F0(moby, 0xE, -1);
            if (moby->target_sequence != 9) {
                func_003C3A10(moby, 9, 0, 7);
            }
            func_L02_003519F0(pvars->projectile);
        }
        break;
    }
    func_L02_0034FC88((u8 *)moby);
}
/* localdecomp:end func_L02_0034CB58 */

/* localdecomp:start func_L02_0034F710 */
typedef struct { u8 p0[0x24]; s32 f24; u8 p1[0x44]; s32 f6C; u8 p2[0x24]; s32 f94; } S_34F710;
extern s32 func_L02_0034F958(void *);
extern void func_L01_0044FD88(void *, s32, s32, s32);
extern void func_L02_0034FC40(void *);
extern s32 *func_L01_00447490(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_00382468(s32);
extern void func_L02_0034FD58(void *);
extern s32 func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L02_003FB148(s32, s32, f32);
extern S_34F710 D_001CCFD0_34F710;
__asm__(".extern D_001CCFD0_34F710, 16");

/* Shared start of frame for the enemy with the thrown projectile: initializes it on its first
   frame, keeps its attached mobys in place, takes hits (hits from classes 0x18BE and 0x184F are
   cut to three quarters), looks for a target and draws the health bar in sub-states 2 and 3.
   Returns 1 when the moby should be removed. */
s32 func_L02_0034F710(u8 *moby)
{
    u8 *pvars;
    s32 *hit;
    s32 health;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (func_L02_0034F958(moby) != 0) return 1;
    }
    if (*(s32 *)(pvars + 0x938) != 0) func_L01_0044FD88(moby, *(s32 *)(pvars + 0x938), 2, 0);
    if (pvars[0x3E] == 2) {
        func_L02_0034FC40(moby);
        return 1;
    }
    if (*(s32 *)(pvars + 0x2EC) != 0 && moby[0xBC] == 0) func_L01_0044FD88(moby, *(s32 *)(pvars + 0x2EC), 0, 0);
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0 && *(u8 **)((u8 *)hit + 0x20) != 0) {
        s32 attacker_class = *(s16 *)(*(u8 **)((u8 *)hit + 0x20) + 0xAA);
        if (attacker_class == 0x18BE || attacker_class == 0x184F) {
            *(f32 *)((u8 *)hit + 0x2C) *= 0.75f;
        }
    }
    if (*(f32 *)(pvars + 0x2CC) > 0.0f) {
        if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
            if (*(s32 *)(pvars + 0x21C) == 0) *(s32 *)(pvars + 0x21C) = 100;
            if (*(s32 *)(pvars + 0xA3C) == 0 && D_001CCFD0_34F710.f6C == 0 && D_001CCFD0_34F710.f24 == -1
                && D_001CCFD0_34F710.f94 == 0 && *(f32 *)(pvars + 0x30) > 0.0f) {
                func_00382468(4);
                *(s32 *)(pvars + 0xA3C) = 1;
            }
            func_L02_0034FD58(moby);
        }
    }
    func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
    if ((u8)(moby[0x95] - 2) < 2) {
        health = (s32)*(f32 *)(pvars + 0x30);
        if (health < 0) health = 0;
        func_L02_003FB148(10, 0, (f32)health / (f32)*(s16 *)(pvars + 0x34));
    }
    return 0;
}
/* localdecomp:end func_L02_0034F710 */

/* localdecomp:start func_L02_0034F958 */
extern void func_L01_00456160(s32, void *);
extern void func_L01_0044FD88(void *, s32, s32, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L02_0034FE10(void *);
extern s32 func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
typedef struct { u8 pad[0x464]; u8 spent[1]; } S_34F958;
extern S_34F958 D_L02_00234840;
__asm__(".extern D_L02_00234840, 16");
__asm__(".extern D_001BBE90, 16");
extern s32 D_001D545C;

/* Sets up the enemy's pvars (health, hit reaction, walker limits), spawns its class 0x1743
   projectile on joint 0 and hides it if its pvars ask for a delayed entrance. Returns 1 if it
   was already defeated, so the caller removes it. */
s32 func_L02_0034F958(void *self)
{
    u8 *moby = self;
    u8 *pvars;
    s32 kill_byte;
    s32 uid;
    s32 one;

    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)(pvars + 0x300) = *(vu0_q *)(moby + 0x10);
    *(s32 *)(pvars + 0x920) = 0;
    moby[0x30] = 0xFF;
    if (*(s32 *)(pvars + 0x938) != 0) {
        func_L01_00456160(*(s32 *)(pvars + 0x938), moby);
        *(u16 *)(*(u8 **)(pvars + 0x938) + 0x32) = *(u16 *)(moby + 0x32);
    }
    pvars[0x1DB] = 0xFF;
    pvars[0x1A8] = 3;
    pvars[0x176] = 0;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    pvars[0x171] = 1;
    pvars[0x172] = 1;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    one = 1;
    *(s32 *)(pvars + 0x218) = one;
    *(s32 *)(pvars + 0x74) = 0;
    *(f32 *)(pvars + 0x1B8) = 0.01f;
    *(s32 *)(pvars + 0x1DC) = *(s32 *)(pvars + 0x924);
    *(f32 *)(pvars + 0x70) = 1.5f;
    pvars[0x170] = 0x17;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 1.4835298f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    func_L01_0045BD78(moby, 0.0032000002f, 0.060000002f, 0.010053097f, 0.25132743f);
    *(s32 *)(pvars + 0xAC) = *(s32 *)(pvars + 0x924);
    func_L02_0034FE10(moby);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    pvars[0x39] = one;
    pvars[0x3E] = 3;
    pvars[0x3F] = 0;
    *(f32 *)(pvars + 0x40) = 2.0f;
    *(s32 *)(pvars + 0x2EC) = func_003C24B0(0x1743, 0x80);
    func_L01_00456160(*(s32 *)(pvars + 0x2EC), moby);
    *(u8 **)(*(u8 **)(pvars + 0x2EC) + 0xB8) = moby;
    func_L01_0044FD88(moby, *(s32 *)(pvars + 0x2EC), 0, 0);
    func_L01_004450F0(moby, 3, 0);
    if (moby[0x43] != 0xC) func_003C3A10(moby, 0xC, 0, 0);
    if (*(s32 *)(pvars + 0x2C0) != -1) {
        func_L01_004450F0(moby, 0x16, 7);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    }
    uid = *(u16 *)(moby + 0xB2);
    if (D_L02_00234840.spent[(s16)uid] == 0) {
        kill_byte = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
        if (uid & 1) {
            if (((kill_byte >> 4) & 7) == 0) return 0;
        } else {
            if ((kill_byte & 7) == 0) goto fail;
        }
    }
    return 1;
fail:
    return 0;
}
/* localdecomp:end func_L02_0034F958 */

/* localdecomp:start func_L02_0034FC40 */
void func_L01_004443E8(s32, s32, s32);
void func_L01_00315900(s32, s32, s32);

/* Death of the enemy: reports the kill with at most 3 bolt coins and moves its projectile onto
   the dying list, clearing the reference. */
void func_L02_0034FC40(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    func_L01_004443E8((s32) moby, 0, 3);
    func_L01_00315900((*(s32 *)((u8 *)pvars + 0x2EC)), 0, 0);
    *(s32 *)((u8 *)pvars + 0x2EC) = 0;
}
/* localdecomp:end func_L02_0034FC40 */

/* localdecomp:start func_L02_0034FC88 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L02_00350200(void *, s32);
extern u8 D_L02_001E1300[];

/* Shared end of frame for the enemy: counts down two timers, counts frames in the state, drives
   a joint spring, probes the ground when it is within 24 units of the camera, and turns its head
   and torso toward the hero except in state 3. */
void func_L02_0034FC88(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 frames;

    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFEu) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    func_L01_00451DF8(moby, pvars + 0x240, 2, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L02_001E1300, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (moby[0x20] != 3) {
        func_L02_00350200(moby, 1);
    }
}
/* localdecomp:end func_L02_0034FC88 */
