#include "common.h"

/* localdecomp:start func_L39_00524E00 */
typedef union {
    u8 b[8];
    u32 w[2];
} Buf_00524E00;
typedef struct {
    u8 pad0[0x1C];
    s32 (*fn)(void *, s32);
} VT_00524E00;
typedef struct {
    u8 p0[3];
    u8 b3;
    u8 p4[0x14 - 4];
    VT_00524E00 *vt;
    u8 p18[0x19E4 - 0x18];
    u8 b19E4;
    u8 p19E5;
    u8 b19E6;
    u8 p19E7[0x2530 - 0x19E7];
    u8 *p2530;
} G_00524E00;

extern u8 D_L39_004997E0[];
extern void *func_L39_0061D7B0(void *);
extern u8 *func_00382348(void *);

/* the 5-step byte decode of an obfuscated u32, as in matched func_L39_00560618 */
static __inline__ u32 dec5_00524E00(u8 *scrambled) {
    Buf_00524E00 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns 1 when the moby can be targeted by a shot from the given team: a live moby of class
   category 5 with a damage record whose byte +0xE is not 3, not of class 0x10AA or 0x1080. A
   moby with a guber must also pass its check against that team, and a player must pass tests on
   its scrambled state. */
s32 func_L39_00524E00(void *moby_ptr, s32 team) {
    u8 *moby = moby_ptr;
    G_00524E00 *guber;
    u8 *pclass;
    u8 *record;
    s16 oclass;
    u8 host;
    u8 st;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) return 0;
    pclass = *(u8 **)(moby + 0x24);
    if (pclass == 0) return 0;
    if (pclass[0x46] != 5) return 0;
    guber = func_L39_0061D7B0(moby);
    if (guber != 0) {
        if (guber->vt->fn(guber, team) != 0) return 0;
        st = guber->b3;
        if ((st & 0xF) == 0) {
            if ((dec5_00524E00(&guber->b19E6) ^ 0x14) == 0
                || (host = guber->p2530 != 0 ? (guber->p2530[0x27B] != 0 && (dec5_00524E00(&guber->b19E4) ^ 0x31) == 0) : 0)) {
                return 0;
            }
        }
    } else if (*(u16 *)(moby + 0x34) & 1) {
        return 0;
    }
    oclass = *(s16 *)(moby + 0xAA);
    if (oclass == 0x10AA) return 0;
    if (oclass == 0x1080) return 0;
    record = func_00382348(moby);
    if (record == 0 || record[0xE] == 3) return 0;
    return 1;
}
/* localdecomp:end func_L39_00524E00 */

/* localdecomp:start func_L39_00525030 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00525030;
typedef struct R_00525030 { u8 pad0[0x10]; void *p10; } R_00525030;
typedef struct M_00525030 {
    u8 pad0[0x10];
    V_00525030 pos;
    u8 pad20[4];
    R_00525030 *p24;
    u8 pad28[0x70];
    void *p98;
    u8 pad9C[0xE];
    s16 hAA;
    u8 padAC[0x14];
    V_00525030 vC0;
    u8 padD0[0x10];
    V_00525030 vE0;
    u8 padF0[8];
    f32 fF8;
} M_00525030;
typedef struct G_00525030 {
    u8 pad0[0xA0];
    f32 fA0;
    f32 fA4;
    u8 padA8[0x2B4 - 0xA8];
    f32 f2B4;
    u8 pad2B8[0x2D8 - 0x2B8];
    s16 h2D8;
    u8 pad2DA[0x2524 - 0x2DA];
    M_00525030 *p2524;
    u8 pad2528[0x2548 - 0x2528];
    s32 i2548;
} G_00525030;
typedef struct T_00525030 { u8 pad0[0x10]; M_00525030 *target; u8 pad14[0x40]; G_00525030 *g; } T_00525030;
typedef struct S_00525030 { u8 pad0[0x68]; T_00525030 *t; } S_00525030;
typedef struct C_00525030 { u8 pad0[0x18]; M_00525030 *hit; u8 pad1C[4]; V_00525030 pos; } C_00525030;
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L39_00524E00(void *, s32);
extern u8 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);
extern M_00525030 *D_L39_00292C20[];
extern C_00525030 D_L39_0025F740;
extern V_00525030 D_L39_0025F760;
__asm__(".extern D_L39_002429BC, 16");
extern s32 D_L39_002429BC;
extern s32 D_001D72B0_sda;
/* Finds the moby to aim at from origin: the first valid one within 2.5 units in front of the
   player, or else the nearest within 12 units and about 15 degrees of the aim that has a clear
   line, keeping the current target when possible. It writes the pitch, and the yaw when it is
   close enough, and returns the target or 0; when the way from the player to origin is blocked,
   it writes neither angle and returns 0. */
M_00525030 *func_L39_00525030(S_00525030 *moby, V_00525030 *origin, f32 *yawOut, f32 *pitchOut) {
    V_00525030 pos;
    V_00525030 *pp;
    V_00525030 tmp;
    V_00525030 end;
    M_00525030 *skipped[128];
    V_00525030 mpos;
    V_00525030 off;
    V_00525030 v250;
    V_00525030 v260;
    T_00525030 *data;
    G_00525030 *player;
    M_00525030 *result;
    M_00525030 *candidate;
    M_00525030 *hit;
    u8 *record;
    s32 idx;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 found;
    f32 best_dist;
    f32 yaw, pitch, dyaw, dist, d, a, l, ang, rad, sub;

    best_dist = 12.0f;
    pp = &pos;
    *pp = *origin;
    data = moby->t;
    player = data->g;
    result = 0;
    func_0038CE20(&tmp, &player->p2524->vE0, 0.5f);
    vec_add_ba(&end, &player->p2524->pos, &tmp);
    if (func_003D3CB0(&end, pp, 6, player->p2524, 0) != 0) {
        *(vu0_q *)pp = *(vu0_q *)&D_L39_0025F760;
        return 0;
    }
    skipped_count = 0;
    for (idx = 0; (candidate = D_L39_00292C20[idx]) != 0; idx++) {
        if (candidate == player->p2524) continue;
        if (func_L39_00524E00(candidate, player->i2548) == 0) continue;
        mpos = candidate->pos;
        record = func_00382348(candidate);
        if (record == 0) continue;
        func_0038CE20(&off, &candidate->vE0, *(f32 *)(record + 0x10));
        found = 0;
        vec_add_ab(&mpos, &mpos, &off);
        yaw = func_0038D160(mpos.x - pp->x, mpos.y - pp->y);
        d = func_0038CF38(pp, &mpos);
        pitch = func_0038D160(d, mpos.z - pp->z);
        dyaw = func_0038DBA0(*yawOut, yaw);
        dist = func_0038CF00(pp, &mpos);
        if (D_L39_002429BC != 0 || player->h2D8 != 0 || D_001D72B0_sda != 0) {
            if (dist < 2.5f) {
                vec_sub_ab(&v250, &candidate->pos, &player->p2524->pos);
                d = func_0038CE68(&v250, &player->p2524->vE0);
                if (fabs_asm(d) < 2.0f) {
                    func_0038CE20(&v260, &player->p2524->vE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    a = func_0038CE68(&v250, &player->p2524->vC0);
                    l = func_0038CEA8(&v250);
                    if (l != 0.0f) {
                        if (1.5707964f - func_0038D0C8(a / l) < 1.0471976f) {
                            found = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                M_00525030 *p = player->p2524;
                if (func_0038DBA0(p->fF8, func_0038D160(candidate->pos.x - player->fA0, candidate->pos.y - player->fA4)) < 1.0471976f) {
                    if (fabs_asm(pp->z - mpos.z) < 2.0f) {
                        found = 1;
                    }
                }
            }
        }
        if (found) {
            if (func_003D3CB0(pp, &mpos, 6, player->p2524, 0) == 0) {
                *pitchOut = -pitch;
                result = candidate;
                *yawOut = yaw;
                break;
            }
        }
        if (best_dist < dist && candidate != data->target) continue;
        if (12.0f < dist) continue;
        func_00382760(&off, dist, *yawOut, *pitchOut + player->f2B4 * 0.5f);
        vec_add_ab(&off, &off, pp);
        ang = func_0038D0C8(func_0038CF00(&off, &mpos) / (dist + dist)) * 2.0f;
        if (0.2617994f < ang) {
            record = func_00382348(candidate);
            if (record != 0) {
                rad = record[0xA] * 0.125f;
                sub = func_0038D0C8(rad / dist);
                if (rad < dist) {
                    ang -= sub;
                    if (ang < 0.0f) ang = 0.0f;
                }
            }
        }
        if (!(ang < 0.2617994f)) continue;
        found = 1;
        v250 = *pp;
        for (i = 0; func_003D3CB0(&v250, &mpos, 6, moby, 0) != 0 && ++i < 7; ) {
            hit = D_L39_0025F740.hit;
            if (hit != 0) {
                if (hit->hAA == 0x10AA || hit->hAA == 0x1080) {
                    skipped[skipped_count] = hit;
                    skipped_count++;
                    hit->p98 = 0;
                    if (skipped_count >= 0x80) break;
                    v250 = D_L39_0025F740.pos;
                    continue;
                }
                if (hit == candidate) break;
            }
            found = 0;
            break;
        }
        if (found) {
            *pitchOut = -pitch;
            best_dist = dist;
            if (dyaw < 0.17453292f) *yawOut = yaw;
            result = candidate;
            if (candidate == data->target) return result;
        }
    }
    for (j = 0; j < skipped_count; j++) {
        skipped[j]->p98 = skipped[j]->p24->p10;
    }
    return result;
}
/* localdecomp:end func_L39_00525030 */

/* localdecomp:start func_L39_00525690 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00525690;
typedef union { u8 b[16]; u32 w[4]; u16 h[8]; } Buf_00525690;
typedef struct { V_00525690 r[4]; } M_00525690;
typedef struct { u8 pad0[0x2F8]; u32 w2F8; } P2528_00525690;
typedef struct { u8 pad0[0x27B]; u8 b27B; } P2530_00525690;
typedef struct G_00525690 G_00525690;
typedef struct { u8 pad0[0x34]; void (*f34)(G_00525690 *, s32, s32, s32, s32); } VT_00525690;
struct G_00525690 {
    u8 pad0[0x14];
    VT_00525690 *vt;
    u8 pad18[0x380 - 0x18];
    u8 m380[0x1078 - 0x380];
    void *p1078;
    u8 pad107C[0x122C - 0x107C];
    u8 *p122C;
    u8 pad1230[0x1250 - 0x1230];
    f32 f1250;
    u8 pad1254[0x1310 - 0x1254];
    s32 w1310;
    u8 pad1314[0x1338 - 0x1314];
    u8 m1338[4];
    u8 m133C[0x19E4 - 0x133C];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
    u8 b1A08;
    u8 pad1A09[0x1A14 - 0x1A09];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 m1A40;
    u8 b1A41;
    u8 pad1A42[0x23C0 - 0x1A42];
    u8 m23C0[0x2460 - 0x23C0];
    G_00525690 *p2460;
    u8 b2464;
    u8 pad2465[0x24C9 - 0x2465];
    u8 b24C9;
    u8 pad24CA[0x2524 - 0x24CA];
    void *p2524;
    P2528_00525690 *p2528;
    u8 pad252C[0x2530 - 0x252C];
    P2530_00525690 *p2530;
    u8 pad2534[0x2544 - 0x2534];
    s32 w2544;
    s32 w2548;
    void *p254C;
};
typedef struct {
    V_00525690 pos;
    u8 *p10;
    f32 f14;
    f32 f18;
    s16 h1C;
    s16 h1E;
    u8 pad20[0x38 - 0x20];
    f32 f38;
    u8 pad3C[0x44 - 0x3C];
    s32 w44;
    f32 f48;
    f32 f4C;
    s32 w50;
    G_00525690 *g;
    u8 b58;
    s8 b59;
    u8 b5A;
    u8 pad5B;
    s32 w5C;
} V68_00525690;
typedef struct {
    u8 pad0[0x10];
    V_00525690 pos;
    u8 b20;
    u8 pad21[0x43 - 0x21];
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    V68_00525690 *v;
    u8 pad6C[0xC0 - 0x6C];
    V_00525690 mC0;
    V_00525690 mD0;
} O_00525690;
typedef struct { f32 f0; s16 h4; u8 pad6[0xE - 6]; u8 bE; u8 padF[0x17 - 0xF]; u8 b17; } I_00525690;
typedef struct { u8 pad0[0x21]; s8 b21; u8 pad22[0x30 - 0x22]; f32 f30; u8 pad34[0x80 - 0x34]; } E_00525690;
typedef struct { u8 pad0[0xD0]; u8 bD0; u8 padD1[0xDC - 0xD1]; void *pDC; u8 padE0[0x80 - 0xE0 + 0x80]; } S_00525690;

extern s32 D_L39_0024112C;
__asm__(".extern D_L39_0024AA00, 4");
extern s32 D_L39_0024AA00;
__asm__(".extern D_L39_0024AA04, 4");
extern void *D_L39_0024AA04;
extern u8 D_L39_004997E0[];
extern u8 D_L39_00483A00[];
extern G_00525690 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern void *D_L39_002637C0[];
extern E_00525690 D_L39_0049C890[];
extern u8 D_001FE020[];
extern f32 D_L39_0024AA28;
extern f32 D_L39_0024AA2C;
extern s32 D_L39_0024AA20;
extern s32 D_L39_0024AA24;

extern void func_L39_0061C4D0(void *, void *);
extern void func_L39_005DB0E0(s32, f32, s32);
extern s32 func_L39_00639D90(void *);
extern s32 func_L39_00524E00(void *, s32);
extern s32 func_L39_005FFD20(f32, f32 *, s32 *, s32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_0038CB00(void *);
extern s32 func_L39_006732D0(void *, s32, s32, s32);
extern s32 func_L39_00673498(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L39_00621D60(void *, s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L39_00674320(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D4D00(void *, f32, s32, void *, s32);
extern void func_L39_005FFE78(void);
extern s32 func_0038CAD0(void *);
extern u8 *func_00382348(void *);
extern s32 func_L39_00648AE0(u8 *, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L01_00451D38(void *, s32, s32, f32);
extern void func_L39_005DB148(s32, f32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_00557600(void *, void *);
extern u8 *func_L39_005285A8(u8 *, s32);
extern void func_L39_00526340(void *);
extern s32 func_L39_005F2FA0(void *, s32);
extern void func_L39_005F3088(s32);
extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
extern void func_L39_00622288(void *);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, which are unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 dec_00525690(u8 *scrambled) {
    Buf_00525690 buf;
    s32 n, k, m, i;
    u8 *d;
    u32 a, b;

    if (*scrambled == 0) return 0;
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}


/* Returns the weapon table entry for weapon_id, or its upgraded entry (index at +0x21) when the
   player has that weapon upgraded. */
static __inline__ E_00525690 *ent_00525690(G_00525690 *player, s32 weapon_id) {
    return func_L39_00648AE0((u8 *)player, weapon_id) ? &D_L39_0049C890[D_L39_0049C890[weapon_id].b21] : &D_L39_0049C890[weapon_id];
}

/* Returns the player behind a moby (its guber of type 0), or 0 when the moby is not a player. */
static __inline__ G_00525690 *pl_00525690(void *moby) {
    u8 *guber = (u8 *)func_L39_0061D7B0(moby);
    if (guber != 0 && (guber[3] & 0xF) == 0) return (G_00525690 *)guber;
    return 0;
}

/* Per-frame update of the held moby of multiplayer weapon 9, probably the Morph-O-Ray. While
   firing it finds and keeps a target and drains a charge by the weapon's damage; when it runs
   out, the victim is turned into a creature (a player is marked instead). When not firing it
   releases the target and stops the sound. */
void func_L39_00525690(O_00525690 *moby) {
    V68_00525690 *data = moby->v;
    G_00525690 *player = data->g;
    void *target = 0;
    I_00525690 *record = 0;
    G_00525690 *held_player;
    s32 one;
    G_00525690 *victim_hud;
    G_00525690 *victim;

    D_L39_0024AA00 = D_L39_0024112C;
    D_L39_0024AA04 = moby;
    if (moby->b20 == 0) {
        data->f38 = 1.0f;
        func_L39_0061C4D0(moby, &data->g);
        player = data->g;
        moby->b20 = 1;
        data->b59 = -1;
        data->w5C = -1;
        data->b5A = 0;
        if (data->g->b1A14) func_L39_005DB0E0(0, 0.0f, data->g->b24C9);
    }
    if (func_L39_00639D90(player)) {
        u8 hit;
        s32 r = func_L39_005FFD20(150.0f, (f32 *)player->m1338, (s32 *)player->m133C, hit = player->f1250 >= 0.7f && func_L39_00524E00(player->p122C, player->w2548));
        if (player->b1A14) {
            func_L01_003F6F20(player->b24C9, moby, r, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    func_0038CB00(&data->h1C);
    one = 1;
    func_L39_006732D0(&player->m1A40, 0, one, 0);
    if ((u8)func_L39_00673498(&player->m1A40, 0)) {
        if (moby->b43 != 2) func_003C3A10(moby, 2, 0, 0);
        if (player->b1A07 == 0) func_L39_00621D60(player, -1);
        if (data->h1E == 0) data->h1E = one;
        if (data->h1C == 0) data->h1C = 12;
        func_003C2F58(moby, 0, data);
        if ((dec_00525690(&player->b19E4) ^ 1) == 0) player->vt->f34(player, 0x1D, 1, 0, 1);
        {
        V_00525690 aim_dir;
        *(vu0_q *)&aim_dir = 0;
        {
            if ((dec_00525690(&player->b19E4) ^ 0x1D) == 0) {
                M_00525690 m;
                func_0038D5B0(&m, player->m23C0);
                aim_dir.z = 1.0f;
                func_0038D028(&aim_dir, &aim_dir, &m);
            } else if (player->b1A08 == 1) {
                func_0038CE20(&aim_dir, &moby->mD0, -1.0f);
            } else {
                aim_dir.x = 1.0f;
                func_0038D000(&aim_dir, &aim_dir, player->m380);
            }
        }
        data->f48 = func_0038D160(aim_dir.x, aim_dir.y);
        data->f4C = func_0038D160(func_0038CED8(&aim_dir), aim_dir.z);
        if (player->b1A14 == 0) {
            func_L39_00674320(player);
            if (player->p1078 != 0 && func_L39_00524E00(player->p1078, player->w2548)) target = player->p1078;
        }
        {
        if (data->g->w1310 != 0 && data->g->b1A14 != 0) {
            if (data->g->p122C != 0) {
                if (player->f1250 > 0.7f && func_0038CF00(data, data->g->p122C + 0x10) < 12.0f) {
                    if (func_L39_00524E00(player->p122C, player->w2548)) target = data->g->p122C;
                } else if (func_L01_0040E548(data, data->g->p122C + 0x10) < 6.25f) {
                    V_00525690 a;
                    V_00525690 b;
                    void *p;
                    G_00525690 *e;
                    s32 id;
                    s32 n, i;
                    void **pp;

                    func_0038CE20(&a, &moby->mD0, -1.35f);
                    vec_add_ba(&a, &a, &moby->pos);
                    func_0038CE20(&b, &moby->mC0, -0.275f);
                    vec_add_ab(&a, &a, &b);
                    p = player->p2524;
                    id = player->w2544;
                    e = D_L39_0024CE20[id];
                    id = e != 0 ? e->w2548 : -1;
                    func_L39_005FFDF8(id);
                    n = func_003D4D00(&a, 1.5f, 1, p, 0);
                    func_L39_005FFE78();
                    pp = D_L39_002637C0;
                    for (i = 0; i < n; i++) {
                        if (*pp != player->p2524 && func_L39_00524E00(*pp, player->w2548)) {
                            target = *pp;
                            break;
                        }
                        pp++;
                    }
                }
            }
        } else if (target == 0) {
            V_00525690 tmp = data->pos;
            target = func_L39_00525030((S_00525030 *)moby, (V_00525030 *)&tmp, &data->f48, &data->f4C);
        }
        }
        func_0038CAD0(&data->w44);
        if (data->p10 != 0) {
            u8 host;
            held_player = pl_00525690(data->p10);
            if (data->p10 == 0 || data->p10[0x20] == 0xFE || data->p10[0x20] == 0xFD
                || (held_player != 0 && ((held_player->p2528 != 0 && !(held_player->p2528->w2F8 & 0x4000000))
                    || (host = held_player->p2530 != 0 ? (held_player->p2530->b27B != 0 && (dec_00525690(&held_player->b19E4) ^ 0x31) == 0) : 0)))) {
                data->p10 = 0;
                data->w44 = 0;
            }
        }
        if (target != 0 || data->w44 != 0) {
            E_00525690 *e;
            if (target != 0) {
                record = (I_00525690 *)func_00382348(target);
                if (target != data->p10 && data->w44 == 0) {
                    data->p10 = target;
                    data->f14 = record->h4;
                    data->f18 = record->f0;
                    data->w44 = 0x13;
                    if (data->f14 <= 1.0f) data->f18 = 0.0f;
                }
                player->p1078 = target;
            }
            {
            f32 rate = 1.2f;
            e = ent_00525690(player, 9);
            data->f18 -= e->f30 * 0.020000001f * rate;
            }
            if (data->f18 < 0.0f) data->f18 = 0.0f;
            /* Fraction of the target's health still to be drained. */
            data->f38 = data->f18 / data->f14;
        } else {
            data->f38 = 1.0f;
        }
        {
            s32 r = func_L01_00451D38(&data->w50, D_L39_0024AA20, D_L39_0024AA24,
                                      func_003C4088(D_L39_0024AA28, D_L39_0024AA2C, data->f38) * 0.017453292f * 0.020000001f);
            if (player->b1A14) func_L39_005DB0E0(r, data->f38, player->b24C9);
        }
        victim_hud = pl_00525690(data->p10);
        if (victim_hud != 0 && victim_hud->b1A14) func_L39_005DB148(victim_hud->b24C9, data->f38);
        if (data->p10 != 0 && data->f18 <= 0.0f) {
            func_L39_005F33E0(3, 0, moby);
            victim = pl_00525690(data->p10);
            if (victim != 0) {
                if (((victim->p2528 == 0 && victim->p254C == 0) || (victim->p2528 != 0 && (victim->p2528->w2F8 & 0x4000000))) && record != 0) {
                    u8 *q;
                    u16 bits;
                    record->b17 = 9;
                    q = &player->b1A41;
                    if (*q == 0) {
                        bits = 0;
                    } else {
                        Buf_00525690 buf;
                        s32 n, k, m, i;
                        u8 *d;
                        u32 a0, b0;
                        n = *q;
                        k = ((u32)q - n) & 7;
                        m = n + 1;
                        d = buf.b;
                        for (i = 0; i < 24; i += 3) {
                            *d++ = D_L39_00483A00[((k + i) & 7) * 209 + m];
                        }
                        a0 = buf.w[0] ^ (u32)q;
                        b0 = buf.w[1] ^ a0;
                        buf.w[0] = a0;
                        buf.w[1] = (b0 >> 16) / (((b0 ^ (b0 >> 16)) << 16) + 1);
                        bits = buf.h[2];
                    }
                    victim->p2460 = player;
                    victim->b2464 = (bits >> 9) & 1;
                    if (record->bE == 1) {
                        if (func_L39_005B43C8(1, 2) == 1) record->bE = 4;
                        else record->bE = 2;
                    }
                }
            } else {
                s32 ok = 1;
                if (record != 0 && record->bE == 2) ok = 0;
                if (ok) {
                    if (func_L39_005B43C8(1, 2) == 1) func_L39_00557600(data->p10, player);
                    else func_L39_005285A8(data->p10, (s32)player);
                }
                data->p10 = 0;
            }
        }
        func_L39_00526340(moby);
        if (func_L39_005F2FA0(moby, data->w5C) == 0) data->w5C = func_L39_005F33E0(1, 4, moby);
        }
    } else {
        data->b58 = one;
        data->p10 = 0;
        data->h1E = 0;
        data->w44 = 0;
        if (data->w5C >= 0) {
            s32 id = data->w5C;
            if (id != -1 && ((S_00525690 *)(D_001FE020 + (id << 7)))->pDC == moby && ((S_00525690 *)(D_001FE020 + (id << 7)))->bD0 != 0) {
                func_L39_005F3088(id);
            }
            data->w5C = -1;
        }
        if (moby->b60 & 2) func_L01_00444F38((u8 *)moby, 1, 0, 1, 0);
        func_L39_00622288(player);
        if (player->b1A14) {
            f32 t = func_003C4088(D_L39_0024AA28, D_L39_0024AA2C, data->f38) * 0.017453292f * 0.020000001f;
            s32 r = func_L01_00451D38(&data->w50, D_L39_0024AA20, D_L39_0024AA24, t);
            func_L39_005DB0E0(r, 1.0f, player->b24C9);
        }
    }
}
/* localdecomp:end func_L39_00525690 */

/* localdecomp:start func_L39_00526280 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos[12];
} T_00526280;

extern T_00526280 D_L39_003B5140[];
extern void func_0038CE20(void *, void *, f32);

/* When the restart flag (pvar +0x58) is set, lays the owner's 12-point beam chain out again in a
   straight line from the start point, opposite the moby's forward row (+0xC0), and clears the
   beam's counters. */
void func_L39_00526280(u8 *moby)
{
    vu0_v4 step;
    u8 *data;
    s32 player_index;
    s32 i;
    vu0_q q1, q2;

    data = *(u8 **)(moby + 0x68);
    player_index = 0;
    if (*(u8 **)(data + 0x54) != 0) {
        player_index = *(s32 *)(*(u8 **)(data + 0x54) + 0x2544);
    }
    if (data[0x58] != 0) {
        data[0x58] = 0;
        *(f32 *)(data + 0x30) = 1.0f;
        func_0038CE20(&step, moby + 0xC0, -*(f32 *)(data + 0x30));
        i = player_index;
        *(vu0_q *)&D_L39_003B5140[i].pos[0] = *(vu0_q *)data;
        for (i = 1; i < 12; i++) {
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(D_L39_003B5140[player_index].pos[i - 1]));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(D_L39_003B5140[player_index].pos[i]) : "j"(q2));
        }
        *(s32 *)(data + 0x3C) = 0;
        *(s32 *)(data + 0x20) = 0;
        *(s32 *)(data + 0x24) = 0;
        *(s32 *)(data + 0x34) = 0;
        *(s32 *)(data + 0x2C) = 0;
    }
}
/* localdecomp:end func_L39_00526280 */

/* localdecomp:start func_L39_00526340 */
#include "vu0.h"
typedef vu0_v4 V_00526340;
typedef struct G_00526340 {
    u8 pad0[0x250];
    V_00526340 v250;
    u8 pad260[0x2524 - 0x260];
    M_00525030 *p2524;
    u8 pad2528[0x2544 - 0x2528];
    s32 i2544;
} G_00526340;
typedef struct T_00526340 {
    V_00526340 pos;
    M_00525030 *target;
    u8 pad14[0x30 - 0x14];
    f32 f30;
    f32 f34;
    u8 pad38[0x48 - 0x38];
    f32 f48;
    f32 f4C;
    u8 pad50[4];
    G_00526340 *g;
} T_00526340;
typedef struct S_00526340 {
    u8 pad0[0x10];
    V_00526340 pos;
    u8 pad20[0x68 - 0x20];
    T_00526340 *t;
    u8 pad6C[0xD0 - 0x6C];
    V_00526340 vD0;
} S_00526340;
typedef struct { s32 c[5]; } K_00526340;
extern f32 func_L01_0044AE78(f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_L39_005FFB48(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L39_005BE900(void *, void *, f32);
extern void func_L39_00526FC0(u8 *);
extern void func_L01_00404A10(void *, void *);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B4398(s32);
extern f32 func_L39_005B4468(f32, f32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_0046E5A8(void *, s32, f32, f32, s32, s32, s32, f32 *, s32);
extern V_00526340 D_L39_003B5740_00526340[][12];
extern V_00526340 D_L39_003B5D40_00526340[][12];
extern V_00526340 D_L39_003B6340[][12][20];
extern K_00526340 D_L39_0024AA08;
__asm__(".extern D_L39_00242930, 16");
extern u8 D_L39_00242930[] __attribute__((section(".sdata")));
extern u8 *D_L39_0029699C __attribute__((section(".data")));
/* Copies one quadword from src to dst. */
static __inline__ void qcopy_00526340(void *dst, void *src) { *(vu0_q *)dst = *(vu0_q *)src; }

/* from rac2-decomp's func_L00_003C6B98 */
/* Simulates and builds the weapon's beam for one frame: a 12-point chain from the muzzle that
   bends toward the target or along the aim, rings of 20 points around it and two spiraling side
   strands. Queues the beam's draw callback when in view and spawns sparkles at the strand ends
   and sparks flowing from the muzzle. */
void func_L39_00526340(void *moby_ptr) {
    S_00526340 *moby = moby_ptr;
    V_00526340 bend;
    V_00526340 v10;
    V_00526340 v20;
    V_00526340 end_point;
    V_00526340 v40;
    M_00525030 *skipped[128];
    V_00526340 v250;
    V_00526340 v260;
    V_00526340 v270;
    union {
        V_00526340 m[4];
        struct {
            K_00526340 cols;
            V_00526340 axis;
            V_00526340 perp;
        } tr;
    } u;
    s32 color = 0;
    s32 spark_life = 0;
    f32 r1;
    f32 ang;
    T_00526340 *data;
    G_00526340 *player;
    M_00525030 *hit = 0;
    u8 *r = 0;
    u8 *p = 0;
    s32 idx;
    s32 skipped_count;
    s32 i;
    s32 j = 0;
    s32 k = 0;
    s32 l = 0;
    s32 spark_rarity = 0;
    s32 spin = 0;
    f32 reach;
    f32 d;
    f32 len;
    f32 frac;
    f32 scale;
    f32 w;
    f32 spark_size;
    f32 view_dist;
    f32 step;

    data = moby->t;
    player = data->g;
    idx = 0;
    if (player != 0) {
        idx = player->i2544;
    }
    v20.x = 0.0f;
    v20.w = 1.0f;
    func_L39_00526280((u8 *)moby);
    data->f34 = func_L01_0044AE78(data->f34 + 0.20071286f);
    func_0038CF68(&bend, &moby->vD0, -data->f30);
    if (data->target != 0 && (r = func_00382348(data->target)) != 0) {
        func_0038CE20(&v40, &data->target->vE0, *(f32 *)(r + 0x10));
        vec_add_ab(&end_point, &data->target->pos, &v40);
    } else {
        func_00382760(&end_point, 12.0f, data->f48, data->f4C);
        vec_add_ab(&end_point, &end_point, &data->pos);
    }
    skipped_count = 0;
    reach = 12.0f;
    i = 0;
    if (data->target == 0) {
        qcopy_00526340(&v40, &data->pos);
        for (; func_003D3CB0(&v40, &end_point, 0x14, player->p2524, 0) != 0 && ++i < 7; ) {
            hit = D_L39_0025F740.hit;
            if (hit != 0 && (hit->hAA == 0x10AA || hit->hAA == 0x1080)) {
                skipped[skipped_count] = hit;
                skipped_count++;
                hit->p98 = 0;
                if (skipped_count < 0x80) {
                    qcopy_00526340(&v40, &D_L39_0025F740.pos);
                    continue;
                }
            }
            vec_sub_ab(&v250, &data->pos, &D_L39_0025F760);
            d = func_0038CE68(&player->p2524->vE0, &v250);
            func_0038CE20(&v260, &player->p2524->vE0, d);
            vec_sub_ab(&v270, &v250, &v260);
            reach = func_0038CEA8(&v270);
            break;
        }
        for (l = 0; l < skipped_count; l++) {
            skipped[l]->p98 = skipped[l]->p24->p10;
        }
    } else {
        vec_sub_ba(&v40, &data->pos, &data->target->pos);
        d = func_0038CE68(&player->p2524->vE0, &v40);
        func_0038CE20(&v250, &player->p2524->vE0, d);
        vec_sub_ab(&v260, &v40, &v250);
        reach = func_0038CEA8(&v260);
    }
    data->f30 = reach * 0.08333f;
    qcopy_00526340(&D_L39_003B5140[idx].pos[0], &data->pos);
    qcopy_00526340(&D_L39_003B5740_00526340[idx][0], &data->pos);
    qcopy_00526340(&D_L39_003B5D40_00526340[idx][0], &data->pos);
    for (j = 1; j < 12; j++) {
        func_L39_005FFB48(&D_L39_003B5140[idx].pos[j], &D_L39_003B5140[idx].pos[j]);
        frac = (f32)j * 0.08333f;
        w = frac * (0.4f - 0.9f) + 0.9f;
        vec_sub_ab(&v10, &D_L39_003B5140[idx].pos[j], &D_L39_003B5140[idx].pos[j - 1]);
        if (j >= 7 && data->target != 0) {
            vec_sub_ab(&v40, &data->target->pos, &D_L39_003B5140[idx].pos[j]);
            func_0038CF68(&v40, &v40, data->f30);
            func_0038CDF8(&bend, &bend, &v40, 0.2f);
        }
        func_0038CDF8(&v40, &v10, &bend, w);
        len = func_0038CEA8(&v40);
        if (len == 0.0f) {
            qcopy_00526340(&D_L39_003B5140[idx].pos[j], &D_L39_003B5140[idx].pos[j - 1]);
        } else {
            func_0038CE20(&v40, &v40, data->f30 / len);
            vec_add_ba(&D_L39_003B5140[idx].pos[j], &D_L39_003B5140[idx].pos[j - 1], &v40);
        }
        vec_sub_ab(&v250, &D_L39_003B5140[idx].pos[j], &D_L39_003B5140[idx].pos[j - 1]);
        func_0038CE90(&v260, &v250, &player->v250);
        func_0038CF68(&v260, &v260, frac * 1.184f + 0.05f);
        for (k = 0; k < 20; k++) {
            func_0038D890(&v270, &v260, &v250, (f32)k * 0.31415921f);
            vec_add_ba(&D_L39_003B6340[idx][j][k], &v270, &D_L39_003B5140[idx].pos[j]);
        }
        qcopy_00526340(&u.m[3], &D_L39_003B5140[idx].pos[j]);
        func_0038CF68(&u.m[0], &v250, 1.0f);
        func_0038CF68(&u.m[1], &v260, 1.0f);
        func_0038CE90(&u.m[2], &u.m[1], &u.m[0]);
        scale = frac * 0.49f + 0.01f;
        ang = func_L01_0044AE78(data->f34 + (f32)j * 0.39968038f);
        v20.y = scale * func_0038D0B0(ang);
        v20.z = scale * func_0038D098(ang);
        func_0038D028(&D_L39_003B5740_00526340[idx][j], &v20, u.m);
        v20.z = -v20.z;
        func_0038D028(&D_L39_003B5D40_00526340[idx][j], &v20, u.m);
    }
    qcopy_00526340(&v40, &moby->pos);
    v40.w = 32.0f;
    spark_rarity = 2;
    if (func_L39_005BE900(&v40, &view_dist, 64.0f) != -1) {
        if (!(view_dist < 256.0f)) {
            if (view_dist < 1024.0f) {
                spark_rarity = 4;
            } else {
                spark_rarity = 8;
            }
        }
    } else {
        spark_rarity = 0x80;
    }
    if (spark_rarity < 0x80) {
        func_L01_00404A10(func_L39_00526FC0, moby);
    }
    spark_size = func_L39_005B4410(0.1f, 1.7f);
    spin = func_L39_005B4398(2);
    if (spin == 0) {
        spin--;
    }
    if (func_L39_005B4398(spark_rarity) == 0) {
        qcopy_00526340(&v250, &D_L39_003B5740_00526340[idx][11]);
        p = func_L01_0046B458((u8 *)&v250, 0x19, spark_size * 0.1f, spark_size, 0x7F10107F, 0, spin, D_L39_00242930, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L39_0029699C[7];
        }
        spin = -spin;
        p = func_L01_0046B458((u8 *)&v250, 0x19, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, spin, D_L39_00242930, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L39_0029699C[7];
        }
    }
    if (func_L39_005B4398(spark_rarity) == 0) {
        qcopy_00526340(&v250, &D_L39_003B5D40_00526340[idx][11]);
        p = func_L01_0046B458((u8 *)&v250, 0x19, spark_size * 0.1f, spark_size, 0x7F104FFF, 0, spin, D_L39_00242930, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L39_0029699C[7];
        }
        spin = -spin;
        p = func_L01_0046B458((u8 *)&v250, 0x19, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, spin, D_L39_00242930, 0.003f, 1);
        if (p != 0) {
            p[2] = D_L39_0029699C[7];
        }
    }
    vec_sub_ab(&v260, &D_L39_003B5140[idx].pos[1], &D_L39_003B5140[idx].pos[0]);
    step = 0.2f * 1.2f;
    func_0038CF68(&v260, &v260, step);
    if (func_L39_005B4398(spark_rarity) == 0) {
        func_0038CF68(&v270, &moby->vD0, -0.25f);
        vec_add_ba(&v250, &D_L39_003B5140[idx].pos[0], &v270);
        u.tr.cols = D_L39_0024AA08;
        color = u.tr.cols.c[func_L39_005B4398(5)];
        r1 = func_L39_005B4468(0.0f, 0.2617994f);
        func_0038D890(&u.tr.axis, &v260, &player->v250, func_L39_005B4468(0.0f, 0.2617994f));
        func_0038CE90(&u.tr.perp, &v260, &player->v250);
        func_0038D890(&u.tr.axis, &u.tr.axis, &u.tr.perp, r1);
        spark_life = (s32)(reach * 1.2f / step);
        if (data->target != 0) {
            spark_life *= 3;
        }
        p = func_L01_0046E5A8(&v250, spark_life, spark_size * 0.1f, spark_size, color, 0, spin, (f32 *)&u.tr.axis, (s32)data->target);
        if (p != 0) {
            p[2] = D_L39_0029699C[6];
        }
        p = func_L01_0046E5A8(&v250, spark_life, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, -spin, (f32 *)&u.tr.axis, (s32)data->target);
        if (p != 0) {
            p[2] = D_L39_0029699C[6];
        }
    }
}
/* localdecomp:end func_L39_00526340 */

/* localdecomp:start func_L39_00526FC0 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} S_00526FC0;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[0x3C - 0x2C];
    f32 f3C;
    u8 pad40[0x54 - 0x40];
    u8 *p54;
} V_00526FC0;

extern vu0_v4 D_L39_003B5740[];
extern vu0_v4 D_L39_003B5D40[];
extern vu0_v4 D_L39_003B6200[][12][20];
extern void func_L39_00527460_00526FC0(void *, void *, s32, s32, f32, f32, f32, f32, s32, s32);
extern void func_L39_00527A38(u8 *);
extern long func_L39_00589890(s32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003D2DA0(void *, s32, s32);

/* Copies one vector from src to dst. */
static __inline__ void qcopy_00526FC0(vu0_v4 *dst, vu0_v4 *src) { *dst = *src; }

/* Draw callback for a live moby of class 0x10A7: draws its two side strands as ribbons, the
   nozzle glow, and the tube of textured quads between the beam's rings, skipping faces turned
   away from the camera and scrolling the texture. */
void func_L39_00526FC0(u8 *moby) {
    S_00526FC0 quad;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 n;
    vu0_v4 e;
    V_00526FC0 *data;
    u8 *player;
    s32 player_index;
    u32 col;
    s32 i, j, k;
    f32 y, u0, u1;

    if (moby == 0) return;
    if (*(s16 *)(moby + 0xAA) != 0x10A7) return;
    if (moby[0x20] == 0xFE) return;
    if (moby[0x20] == 0xFD) return;
    data = *(V_00526FC0 **)(moby + 0x68);
    if (data == 0) return;
    player_index = 0;
    player = data->p54;
    if (player != 0) player_index = *(s32 *)(player + 0x2544);

    data->f28 -= 0.36f;
    if (data->f28 <= -8.0f) data->f28 += 8.0f;
    func_L39_00527460_00526FC0(&D_L39_003B5740[player_index * 12], player + 0x23A0, 0x80, 0x40, 0.05f, 0.4f, 0.9f, data->f28, 0xC, 0x103FFF);
    col = 0x400000FF;
    func_L39_00527460_00526FC0(&D_L39_003B5D40[player_index * 12], player + 0x23A0, 0x80, 0x40, 0.05f, 0.4f, 0.9f, data->f28, 0xC, 0x10107F);
    func_L39_00527A38(moby);
    quad.tex = func_L39_00589890(0xD);
    quad.c = 0xFF9000000260;
    quad.d = 0x8000000048;
    quad.a = 0;
    quad.col[3] = col;
    quad.col[2] = col;
    quad.col[1] = col;
    quad.col[0] = col;

    y = data->f3C;
    data->f3C = y - 0.048f;
    if (data->f3C <= -8.0f) data->f3C += 8.0f;
    data->f20 -= 0.012f;
    if (data->f20 <= -7.0f) data->f20 += 7.0f;
    data->f24 += 0.012f;
    if (data->f24 >= 5.0f) data->f24 -= 5.0f;

    for (i = 2; i < 12; i++) {
        u0 = data->f20;
        u1 = data->f24;
        for (j = 0; j < 20; j++) {
            k = (j + 1) % 20;
            qcopy_00526FC0(&quad.pos[0], D_L39_003B6200[player_index][i + 1] + j);
            qcopy_00526FC0(&quad.pos[1], D_L39_003B6200[player_index][i + 1] + k);
            qcopy_00526FC0(&quad.pos[2], D_L39_003B6200[player_index][i] + j);
            qcopy_00526FC0(&quad.pos[3], D_L39_003B6200[player_index][i] + k);
            vec_sub_ba(&d0, &quad.pos[0], &quad.pos[1]);
            vec_sub_ab(&d1, &quad.pos[2], &quad.pos[1]);
            func_0038CE90(&n, &d1, &d0);
            vec_sub_ab(&e, &quad.pos[1], player + 0x23A0);
            if (func_0038CE68(&n, &e) >= 0.0f) {
                u0 += 0.05f;
                u1 += 0.05f;
            } else {
                f32 x;
                if (i == 11) {
                    quad.col[1] = 0xFF;
                    quad.col[0] = 0xFF;
                }
                x = y - 0.066667f;
                quad.uv[0][0] = y;
                quad.uv[0][1] = u0;
                quad.uv[1][0] = y;
                quad.uv[1][1] = u0 + 0.05f;
                quad.uv[2][0] = x;
                quad.uv[2][1] = u0;
                quad.uv[3][0] = x;
                quad.uv[3][1] = u0 + 0.05f;
                u0 += 0.05f;
                func_003D2DA0(&quad, 0, 0);
                quad.uv[0][0] = y;
                quad.uv[0][1] = u1;
                quad.uv[1][0] = y;
                quad.uv[1][1] = u1 + 0.05f;
                quad.uv[2][0] = x;
                quad.uv[2][1] = u1;
                quad.uv[3][0] = x;
                quad.uv[3][1] = u1 + 0.05f;
                u1 += 0.05f;
                func_003D2DA0(&quad, 0, 0);
            }
        }
        y += 0.066667f;
    }
}
/* localdecomp:end func_L39_00526FC0 */

/* localdecomp:start func_L39_00527460 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00527460;

typedef struct {
    V_00527460 v[4];
    s32 col[4];
    f32 uv[8];
    long tag[4];
} S_00527460;

extern long func_L39_00589890(s32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_003A9440(s32, unsigned long);

/* Draws a ribbon along count points, turned toward camera: first a thin strip (alpha line_alpha,
   texture offset by scroll), then a wider glow of half-width half_width over each segment
   (color, alpha glow_alpha), each segment lengthened at both ends by overlap times its length.
   Both fade out at the ends. */
void func_L39_00527460(V_00527460 *points, V_00527460 *camera, s32 line_alpha, s32 glow_alpha, s32 count, s32 color,
                       f32 unused, f32 half_width, f32 overlap, f32 scroll) {
    S_00527460 line_quad;
    S_00527460 glow_quad;
    V_00527460 nrm;
    V_00527460 h;
    V_00527460 d0;
    V_00527460 d1;
    V_00527460 e;
    V_00527460 f;
    V_00527460 a;
    V_00527460 b;
    V_00527460 d2;
    V_00527460 g;
    V_00527460 *p;
    s32 c1;
    s32 c2;
    s32 i;
    f32 len;
    f32 l0;
    f32 l1;
    f32 la;
    f32 lb;

    line_quad.tag[1] = func_L39_00589890(0xE);
    line_quad.tag[3] = 0x8000000048L;
    line_quad.tag[2] = 0xFF9000000260L;
    line_quad.tag[0] = 0;
    c1 = (line_alpha << 24) | 0x7F7F7F;
    line_quad.col[0] = line_quad.col[1] = line_quad.col[2] = line_quad.col[3] = c1;
    glow_quad.tag[1] = func_L39_00589890(0x10);
    glow_quad.tag[3] = line_quad.tag[3];
    glow_quad.tag[2] = line_quad.tag[2];
    glow_quad.tag[0] = line_quad.tag[0];
    c2 = color | (glow_alpha << 24);
    glow_quad.col[0] = glow_quad.col[1] = glow_quad.col[2] = glow_quad.col[3] = c2;
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[7] = 1.0f;
    line_quad.uv[0] = scroll + glow_quad.uv[0];
    line_quad.uv[1] = glow_quad.uv[1];
    line_quad.uv[2] = scroll + glow_quad.uv[2];
    line_quad.uv[3] = glow_quad.uv[3];
    line_quad.uv[4] = scroll + glow_quad.uv[4];
    line_quad.uv[5] = glow_quad.uv[5];
    line_quad.uv[6] = scroll + glow_quad.uv[6];
    line_quad.uv[7] = glow_quad.uv[7];

    vec_sub_ab(&d0, &points[0], camera);
    vec_sub_ab(&d1, &points[1], &points[0]);
    func_0038CE90(&nrm, &d1, &d0);
    l0 = func_0038CEA8(&nrm);
    if (l0 != 0.0f) {
        l0 = 1.0f / l0;
    }
    func_0038CE20(&nrm, &nrm, l0 * 0.05f);
    vec_add_ba(&line_quad.v[0], &points[0], &nrm);
    vec_sub_ab(&line_quad.v[1], &points[0], &nrm);

    for (i = 1; i < count - 1; i++) {
        p = &points[i];
        vec_sub_ab(&d0, p, camera);
        vec_sub_ab(&d1, p + 1, p);
        func_0038CE90(&nrm, &d1, &d0);
        l1 = func_0038CEA8(&nrm);
        if (l1 != 0.0f) {
            l1 = 1.0f / l1;
        }
        func_0038CE20(&nrm, &nrm, l1 * 0.05f);
        vec_add_ba(&line_quad.v[2], p, &nrm);
        vec_sub_ab(&line_quad.v[3], p, &nrm);
        if (i == 1) {
            line_quad.col[0] = line_quad.col[1] = 0x7F7F7F;
        } else if (i == count - 2) {
            line_quad.col[2] = line_quad.col[3] = 0x7F7F7F;
        } else if (i == 2) {
            line_quad.col[0] = line_quad.col[1] = c1;
        }
        func_003D2DA0(&line_quad, 0, 0);
        line_quad.v[0] = line_quad.v[2];
        line_quad.v[1] = line_quad.v[3];
    }

    for (i = 0; i < count - 1; i++) {
        p = &points[i];
        vec_sub_ab(&a, p, camera);
        vec_sub_ab(&b, p + 1, camera);
        la = func_0038CEA8(&a);
        lb = func_0038CEA8(&b);
        if (lb < la) {
            if (lb == 0.0f) {
                b = a;
            } else {
                func_0038CE20(&b, &b, la / lb);
            }
        } else {
            if (la == 0.0f) {
                a = b;
            } else {
                func_0038CE20(&a, &a, lb / la);
            }
        }
        vec_add_ba(&e, camera, &a);
        vec_add_ab(&f, camera, &b);
        vec_sub_ba(&d1, &f, &e);
        func_0038CE20(&g, &d1, overlap);
        vec_sub_ab(&e, &e, &g);
        vec_add_ab(&f, &f, &g);
        vec_sub_ba(&d2, camera, &e);
        func_0038CE90(&nrm, &d2, &d1);
        len = func_0038CEA8(&nrm);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        func_0038CE20(&h, &nrm, half_width * len);
        vec_add_ba(&glow_quad.v[0], &e, &h);
        vec_sub_ab(&glow_quad.v[1], &e, &h);
        vec_add_ba(&glow_quad.v[2], &f, &h);
        vec_sub_ab(&glow_quad.v[3], &f, &h);
        if (i == 0) {
            glow_quad.col[0] = glow_quad.col[1] = color;
        } else if (i == count - 2) {
            glow_quad.col[2] = glow_quad.col[3] = color;
        } else if (i == 1) {
            glow_quad.col[0] = glow_quad.col[1] = c2;
        }
        func_003D2DA0(&glow_quad, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L39_00527460 */

/* localdecomp:start func_L39_00527A38 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_00527A38;
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern vu0_v4 D_L39_0024AA30[] __attribute__((section(".sdata")));

/* Draws the glow at the start of the beam: a yellow quad and a smaller white one, oriented from
   the chain's first point toward the player's camera. */
void func_L39_00527A38(u8 *moby) {
    S_00527A38 quad;
    vu0_v4 matrix[4];
    vu0_v4 p;
    vu0_v4 d;
    u8 *player;
    s32 player_index;
    s32 i;
    vu0_v4 *c;

    player = *(u8 **)(*(u8 **)(moby + 0x68) + 0x54);
    player_index = 0;
    if (player != 0) {
        player_index = *(s32 *)(player + 0x2544);
    }
    quad.x78 = func_L39_00589890(0xB);
    c = D_L39_0024AA30;
    quad.x88 = 0x8000000048L;
    quad.x80 = 0xFF9000000260L;
    quad.c[3] = 0x7F207F7F;
    quad.c[2] = 0x7F207F7F;
    quad.c[1] = 0x7F207F7F;
    quad.c[0] = 0x7F207F7F;
    quad.x70 = 0;
    quad.x50 = 0.0f;
    quad.x54 = 0.0f;
    quad.x58 = 0.0f;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    func_0038CF68(&d, moby + 0xD0, -0.5f);
    vec_add_ba(&matrix[3], &D_L39_003B5140[player_index].pos[0], &d);
    vec_sub_ba(&d, player + 0x23A0, &matrix[3]);
    func_0038CF68(&matrix[0], &d, 1.0f);
    func_0038CE90(&matrix[1], &matrix[0], player + 0x250);
    func_0038CF68(&matrix[1], &matrix[1], -1.0f);
    func_0038CE90(&matrix[2], &matrix[1], &matrix[0]);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&p, &c[i], 0.4f);
        func_0038D028(&quad.m[i], &p, matrix);
    }
    func_003D2DA0(&quad, 0, 0);
    quad.c[3] = -1;
    quad.c[2] = -1;
    quad.c[1] = -1;
    quad.c[0] = -1;
    for (i = 0; i < 4; i++) {
        func_0038CE20(&p, &c[i], 0.1f);
        func_0038D028(&quad.m[i], &p, matrix);
    }
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L39_00527A38 */

/* localdecomp:start func_L39_00527C88 */
typedef struct {
    u8 p00[0x10];
    V_00525030 pos;
    u8 state;
    u8 p21[0x27];
    f32 f48;
    u8 p4C[0x14];
    u8 f60;
    u8 p61[7];
    struct P_00527C88 *f68;
    u8 p6C[0x54];
    V_00525030 vC0;
    u8 pD0[0x28];
    f32 fF8;
} O_00527C88;
typedef struct {
    u8 p0[0xA0];
    V_00525030 posA0;
    u8 pB0[0x2474];
    void *f2524;
} Q_00527C88;
typedef struct P_00527C88 {
    u8 p0[0x78];
    u8 f78[0x18];
    s32 f90;
    u8 p94[8];
    Q_00527C88 *f9C;
} P_00527C88;

extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L39_005287B0();
extern void func_L01_004471A8(void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004455E8(void *, f32, f32, void *, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L39_005B5558(void *, void *, void *, f32, s32, f32, f32, f32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_003D5630(void);
extern f32 func_003C3D30(void *, s32, s32, f32);
__asm__(".extern D_L39_002429C0, 16");
extern s32 D_L39_002429C0;

/* Update for the small creature a morphed moby becomes: it idles and wanders, reacts when the
   player who morphed it is within 2 units, and follows the ground. It bursts when damaged, when
   it starts on certain collision materials or when it leaves the 2 to 1021 world bounds. */
void func_L39_00527C88(O_00527C88 *moby) {
    V_00525030 t0;
    V_00525030 t1;
    V_00525030 pos;
    V_00525030 t30;
    V_00525030 t40;
    P_00527C88 *pvars;
    Q_00527C88 *morpher;
    void *turn_state;
    f32 r2;
    s32 n;

    pvars = moby->f68;
    if (func_L01_00447490(moby, 0x8010000, 0)) {
        func_L39_005287B0(moby);
        return;
    }
    morpher = pvars->f9C;
    func_0038D160(moby->pos.x - morpher->posA0.x, moby->pos.y - morpher->posA0.y);
    func_L01_004471A8(moby, 0.5f);
    switch (moby->state) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (moby->f60 & 2) {
            r2 = func_L39_005B4410(0.0f, 100.0f);
            if (r2 >= 0.0f && r2 < 20.0f) {
                func_003C3A10(moby, 0, 0, 8);
            }
            if (r2 >= 20.0f && r2 < 50.0f) {
                func_003C3A10(moby, 4, 0, 8);
            }
            if (r2 >= 50.0f && r2 < 100.0f) {
                func_003C3A10(moby, 1, 0, 8);
            }
        }
        if (func_0038CF38(&moby->pos, &morpher->posA0) < 2.0f && D_L39_002429C0 == 0 && D_L39_002429BC == 0) {
            func_L01_004450F0(moby, 2, -1);
            func_003C3A10(moby, 2, 0, 8);
            moby->f48 = 0.75f;
        }
        if (func_0038CAD0(&pvars->f90)) {
            if (D_L39_002429C0 == 0 && D_L39_002429BC == 0) {
                if (func_L39_005B4398(2)) {
                    func_L01_004450F0(moby, 5, -1);
                    pvars->f90 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
                    func_003C3A10(moby, 2, 0, 8);
                    moby->f48 = 0.75f;
                } else {
                    func_L01_004450F0(moby, 6, -1);
                    pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
                    func_003C3A10(moby, 3, 0, 8);
                }
            }
        }
        break;
    case 6:
        if (moby->f60 & 2) {
            func_003C3A10(moby, 3, 0, 8);
        }
        if (func_0038CAD0(&pvars->f90)) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f90 = (func_L39_005B43C8(120, 600) * 5 + 2) / 6;
            func_003C3A10(moby, func_L39_005B4398(2), 0, 8);
        }
        break;
    case 5:
        if (moby->f60 & 2) {
            func_003C3A10(moby, 2, 0, 8);
            moby->f48 = 0.75f;
        }
        if (func_0038CF38(&moby->pos, &morpher->posA0) < 2.0f) {
            func_L01_004450F0(moby, 2, -1);
            moby->f48 = 0.1f;
            func_003C3A10(moby, 2, 0, 8);
        }
        if (func_0038CAD0(&pvars->f90)) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f90 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
        }
        turn_state = pvars->f78;
        func_L01_004455E8(moby, func_0038DAB8(moby->fF8, func_L39_005B4410(-30.0f, 30.0f) * 0.0174532924f), 0.000209439531f, turn_state, 0.000628318579f, 0.0157079641f);
        func_0038CF68(&t1, &moby->vC0, 0.00500000035f);
        vec_add_ba(&t0, &moby->pos, &t1);
        pos = moby->pos;
        if (func_L39_005B5558(moby, &moby->pos, &t0, 0.1f, 2, 0.7f, 0.25f, 0.52359879f)) {
            if (func_L01_003FB640(&moby->pos, 1, moby, 0.5f) && D_L39_0025F740.hit != 0) {
                moby->pos = pos;
            }
        } else {
            func_L01_004455E8(moby, func_0038DAB8(moby->fF8, func_L39_005B4410(20.0f, 135.0f) * 0.0174532924f), 6.98131698e-05f, turn_state, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 2:
        if (func_0038CF38(&moby->pos, &morpher->posA0) < 2.0f) {
            turn_state = pvars->f78;
            func_L01_004455E8(moby, func_0038DAB8(moby->fF8, func_L39_005B4410(-30.0f, 30.0f) * 0.0174532924f), 0.000209439531f, turn_state, 0.000628318579f, 0.0157079641f);
            func_0038CF68(&t1, &moby->vC0, 0.00500000035f);
            vec_add_ba(&t0, &moby->pos, &t1);
            pos = moby->pos;
            if (func_L39_005B5558(moby, &moby->pos, &t0, 0.5f, 2, 0.7f, 0.25f, 0.52359879f)) {
                if (func_L01_003FB640(&moby->pos, 1, moby, 0.5f) && D_L39_0025F740.hit != 0) {
                    moby->pos = pos;
                }
            } else {
                func_L01_004455E8(moby, func_0038DAB8(moby->fF8, func_L39_005B4410(-90.0f, -10.0f) * 0.0174532924f), 8.37758125e-05f, turn_state, 0.000628318579f, 0.0157079641f);
            }
        } else {
            moby->f48 = 1.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        func_L01_00451290(moby, &pos, 0);
        func_0038CF68(&pos, &pos, 4.0f);
        vec_add_ba(&t30, &moby->pos, &pos);
        func_0038CF68(&pos, &pos, -1.0f);
        vec_add_ba(&t40, &moby->pos, &pos);
        if (func_003D3CB0(&t40, &t30, 0, moby, 0)) {
            if (D_L39_0025F740.hit != morpher->f2524) {
                moby->pos = D_L39_0025F740.pos;
            }
        }
        n = func_003D5630();
        if (n > 0 && n != 10 && D_L39_002429C0 == 0) {
            func_L39_005287B0(moby);
            return;
        }
        func_L01_004450F0(moby, 0, -1);
        break;
    }
    if (D_L39_002429C0 == 0 && D_L39_002429BC == 0) {
        pos = moby->pos;
        pos.z += 0.5f;
        moby->pos.z = func_003C3D30(&pos, 0, 0, 0.5f);
    }
    if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
        moby->pos.z < 2.0f || 1021.0f < moby->pos.z) {
        func_L39_005287B0(moby);
    }
}
/* localdecomp:end func_L39_00527C88 */

/* localdecomp:start func_L39_005285A8 */
extern u8 *func_003C24B0(s32, s32);
extern void func_003C25D8(u8 *, s32);
extern void func_0038D570(void *, void *);
extern void func_003C48A8(void *, void *);
extern f32 func_L39_005B44C8(void);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_005B49A8(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_003C7C38(void *);
extern u8 *func_00382348(void *);
extern void func_L39_00528B38(s32);
extern u8 D_L39_00273610[];
extern s32 D_L39_00271B40[];
extern s32 D_L39_00271F00[];
__asm__(".extern D_L39_002429C0, 16");
extern s32 D_L39_002429C0;
extern s32 D_L39_002429BC;

/* Turns the victim moby into a creature for the given player: spawns it at the same position and
   orientation, adds it to the creature list, removes or flags the original, and returns the
   creature (0 when no moby slot is free). */
u8 *func_L39_005285A8(u8 *victim, s32 player) {
    u8 *creature = func_003C24B0(0x10AA, 0xA0);
    u8 *pvars;
    u8 kind;
    vu0_q buf[4];
    u8 *record;
    if (creature != 0) {
        pvars = *(u8 **)(creature + 0x68);
        kind = creature[0x22];
        func_003C25D8(creature, 0x1080);
        creature[0x22] = D_L39_00273610[0];
        *(s32 *)(creature + 0x24) = D_L39_00271B40[creature[0x22]];
        *(s32 *)(creature + 0x64) = D_L39_00271F00[kind];
        *(u8 **)(creature + 0x68) = pvars;
        creature[0x30] = 0x7F;
        *(s16 *)(creature + 0x32) = 0x7F;
        creature[0x31] = 1;
        *(f32 *)(creature + 0x48) = func_L39_005B4410(0.85f, 1.15f);
        *(vu0_q *)(creature + 0x10) = *(vu0_q *)(victim + 0x10);
        if (D_L39_002429C0 != 0 || D_L39_002429BC != 0) {
            func_0038D570(buf, victim + 0xC0);
            func_003C48A8(buf, creature + 0xF0);
        } else {
            qzero(creature + 0xF0);
            *(f32 *)(creature + 0xF8) = func_L39_005B44C8();
        }
        creature[0x20] = 0;
        *(s16 *)(pvars + 0x76) = 0;
        *(s16 *)(pvars + 0x74) = func_L39_005B43C8(100, 250);
        *(s32 *)(pvars + 0x90) = 500;
        *(s32 *)(pvars + 0x94) = 25;
        *(s32 *)(pvars + 0x9C) = player;
        *(s32 *)(pvars + 0x7C) = 0;
        *(s32 *)(pvars + 0x98) = 0;
        creature[0x20] = 4;
        func_L39_00528B38((s32)creature);
        *(s32 *)(creature + 0x98) = *(s32 *)(*(u8 **)(creature + 0x24) + 0x10);
        *(f32 *)(pvars + 0x88) = 1.0f;
        *(s32 *)(pvars + 0x80) = -1;
        record = func_00382348(victim);
        record[0x17] = 9;
        if (*(u16 *)(creature + 0x34) & 0x1000) {
            func_L39_005B49A8(victim, 0, 3);
        }
        if (record != 0 && record[0xE] == 1) {
            record[0xE] = 2;
        } else {
            func_003C2880(victim);
        }
        *(u8 **)(pvars + 0x70) = victim;
        func_003C7C38(creature);
    }
    return creature;
}
/* localdecomp:end func_L39_005285A8 */

/* localdecomp:start func_L39_005287B0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005287B0;
typedef struct { u8 pad0[0x10]; V_005287B0 pos; } O_005287B0;
typedef struct { u8 pad0[0x140]; f32 x; f32 y; } T_005287B0;
extern s32 D_L39_0024D4E0_b;
extern T_005287B0 D_L39_0024DCC0;
__asm__(".extern D_L39_0024AA70, 4");
extern f32 D_L39_0024AA70;
__asm__(".extern D_L39_0024AA74, 4");
extern f32 D_L39_0024AA74;
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B44C8(void);
extern f32 func_L39_005B4468(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_005C8CA8(void *, void *, s32, s32, s32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L39_005D2930(void *, void *, s32);
extern void func_L39_00528AF0(s32);
extern void func_003C2880(void *);
/* Bursts a morphed creature into two sprays of particles, fewer the more creatures are alive,
   takes it off the creature list and removes its moby. */
void func_L39_005287B0(O_005287B0 *creature) {
    V_005287B0 v0;
    V_005287B0 v1;
    s32 i;
    f32 a, b, c;
    f32 ang, spd, dir, s;

    for (i = 0; i < 0x21 - D_L39_0024D4E0_b; i++) {
        a = func_L39_005B4410(0.0f, 0.37f);
        b = func_L39_005B44C8();
        c = func_L39_005B44C8();
        func_00382760(&v1, a, b, c);
        v1.z += func_L39_005B4410(0.35f, 0.6f);
        vec_add_ba(&v1, &v1, &creature->pos);
        a = func_L39_005B4410(0.002f, 0.020000001f);
        b = func_L39_005B44C8();
        c = func_L39_005B44C8();
        func_00382760(&v0, a, b, c);
        func_L39_005C8CA8(&v1, &v0, 0x4F20507F, 0x102F, func_L39_005B43C8(0x19, 0x2F), 150000.0f);
    }
    for (i = 0; i < 0x32 - D_L39_0024D4E0_b; i++) {
        ang = func_0038D160(D_L39_0024DCC0.x - creature->pos.x, D_L39_0024DCC0.y - creature->pos.y);
        func_L39_005B4468(1.0f, 2.0f);
        v0.x = creature->pos.x + func_L39_005B4468(0.0f, 0.15f);
        v0.y = creature->pos.y + func_L39_005B4468(0.0f, 0.15f);
        v0.z = creature->pos.z + func_L39_005B4468(0.0f, 0.15f);
        s = D_L39_0024AA70;
        spd = s * 0.020000001f;
        dir = func_0038DAB8(ang, func_L39_005B4468(0.0f, -1.5707964f));
        v1.x = func_0038D098(dir) * spd;
        v1.y = func_0038D0B0(dir) * spd;
        s = D_L39_0024AA74;
        v1.z = s * 0.020000001f;
        func_L39_005D2930(&v0, &v1, 0xFA);
    }
    func_L39_00528AF0((s32)creature);
    func_003C2880(creature);
}
/* localdecomp:end func_L39_005287B0 */
