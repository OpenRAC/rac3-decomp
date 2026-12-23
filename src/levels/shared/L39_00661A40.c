#include "common.h"

/* localdecomp:start func_L39_00661A40 */
#include "vu0.h"

typedef union Buf_00661A40 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_00661A40;

typedef struct V_00661A40 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00661A40;

typedef struct VT_00661A40 {
    u8 pad0[0x24];
    void (*f24)(void *, void *, void *, void *, s32);
} VT_00661A40;

typedef struct L_00661A40 {
    u8 pad0[0xC0];
    s16 hC0[8];
    s16 hD0[8];
    s16 hE0[8];
    u8 pad1[0x19A - 0xF0];
    s8 b19A;
    u8 pad2;
    s8 b19C;
} L_00661A40;

typedef struct E_00661A40 {
    u8 pad[0x28];
} E_00661A40;

typedef struct Pv_00661A40 {
    void *p0;
    u8 pad4[0x2C];
    f32 f30;
    s16 h34;
    u8 pad36[0x2];
    u8 b38;
    u8 pad39[0x5];
    u8 b3E;
    u8 pad3F[0x1];
    f32 f40;
    u8 pad44[0x2C];
    void *p70;
} Pv_00661A40;

typedef struct Mob_00661A40 {
    u8 pad0[0x10];
    V_00661A40 v10;
    u8 pad20[0x4];
    u8 *p24;
    u8 pad28[0x8];
    u8 b30;
    u8 pad31[0x3];
    u16 h34;
    u8 pad36[0x2C];
    u8 b62;
    u8 pad63[0x5];
    Pv_00661A40 *p68;
    u8 pad6C[0x12];
    u8 b7E;
    u8 pad7F[0x3F];
    s8 bBE;
    u8 padBF[0x1];
    u8 oC0[0x30];
    V_00661A40 vF0;
} Mob_00661A40;

typedef struct O2534_00661A40 {
    u8 pad0[0x56C];
    void *p56C;
    u8 *p570;
} O2534_00661A40;

typedef struct O2530_00661A40 {
    u8 pad0[0x10];
    V_00661A40 v10;
    u8 pad20[0x360];
    u8 o380[0x10];
    u8 pad390[0xD0];
} O2530_00661A40;

typedef struct O4_00661A40 {
    u8 pad0[0x38];
    s32 w38;
} O4_00661A40;

typedef struct O2558_00661A40 {
    u8 pad0[0x4];
    O4_00661A40 *p4;
    u8 pad8[0x8];
    u8 o10[0x10];
    u8 pad20[0xC40];
    s32 wC60;
    s32 wC64;
} O2558_00661A40;

typedef struct P_00661A40 {
    s32 w0;
    u8 pad4[0x10];
    void *vt;
    u8 pad18[0x8];
    V_00661A40 v20;
    u8 pad30[0x10];
    V_00661A40 v40;
    u8 pad50[0x50];
    V_00661A40 vA0;
    V_00661A40 vB0;
    u8 padC0[0x20];
    f32 fE0[4];
    u8 padF0[0xF0];
    f32 f1E0;
    f32 f1E4;
    u8 pad1E8[0xC];
    f32 f1F4;
    u8 pad1F8[0x134];
    s16 h32C;
    u8 pad32E[0xF6];
    u8 *p424;
    u8 pad428[0x50];
    s32 w478;
    u8 pad47C[0xD24];
    u8 o11A0[0x40];
    f32 f11E0;
    u8 pad11E4[0x1C];
    f32 f1200;
    u8 pad1204[0x8C];
    V_00661A40 v1290;
    u8 pad12A0[0x2C];
    s32 w12CC;
    u8 pad12D0[0x8];
    s32 w12D8;
    u8 pad12DC[0x50];
    f32 f132C;
    u8 pad1330[0x6D6];
    u8 b1A06;
    u8 pad1A07[0xA];
    u8 b1A11;
    u8 pad1A12[0x2E];
    u8 o1A40[0x10];
    u8 pad1A50[0xA00];
    s32 w2450;
    u8 pad2454[0x22];
    u8 b2476;
    u8 pad2477[0x4D];
    u8 b24C4;
    u8 b24C5;
    u8 pad24C6[0x3];
    u8 b24C9;
    u8 pad24CA[0x50];
    u8 b251A;
    u8 pad251B[0x5];
    f32 *p2520;
    Mob_00661A40 *mob;
    s32 w2528;
    u8 pad252C[0x4];
    O2530_00661A40 *p2530;
    O2534_00661A40 *p2534;
    f32 f2538;
    f32 f253C;
    f32 f2540;
    s32 w2544;
    s32 w2548;
    s32 w254C;
    u8 pad2550[0x4];
    u8 b2554;
    u8 pad2555[0x3];
    O2558_00661A40 *p2558;
    u8 pad255C[0x3];
    u8 b255F;
    u8 pad2560[0x1DAC];
    u8 o430C[0x10];
    u8 pad431C[0x1E4];
} P_00661A40;

extern P_00661A40 D_L39_002FB000[];
extern u8 D_L39_0047B2E0[];

typedef struct G_00661A40 {
    s32 w0;
    s32 w4;
    s32 w8;
} G_00661A40;

extern G_00661A40 D_001A5CD0;
extern L_00661A40 *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern s32 D_001D5A50_sda;
extern s32 D_L39_002412DC;
__asm__(".extern D_L39_002412DC, 16");
extern u8 D_001FC6B0[];
extern s32 D_L39_00240370[] __attribute__((section(".sdata")));

typedef struct T5810_00661A40 {
    u8 pad0[0x14];
    s32 a14[3][4];
    s32 a44[3][4];
    s32 a74[3][4];
    u8 aA4[8];
} T5810_00661A40;

extern T5810_00661A40 D_001A5810;
extern s32 D_L39_0047A6C0[];
extern P_00661A40 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern s32 D_L39_002410F8[] __attribute__((section(".sdata")));
extern f32 D_L39_0049C750[];
extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;
extern O2530_00661A40 D_L39_0024DE80[];
extern O2534_00661A40 *D_L39_00241170[] __attribute__((section(".sdata")));
extern s32 D_001A58D0[][8];
extern s32 D_001A5930[][8];
extern s32 D_001A5990[][8];
extern E_00661A40 D_001DAAA0_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DAAA0_sda, 8");

extern void *func_L39_00662510(u8 *p);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L39_0061C1E0(void *, s32);
extern void func_L39_005C2FA8(void *, s32);
extern void func_L39_0066EF48(void);
extern void func_L39_00671448(void *, void *, void *, s32);
extern void func_0038D328(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_L39_00630548(void *);
extern void func_L39_00632180(u8 *, f32 *, s32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00412E70(void *, void *, f32, u8 *, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_00412FE0(void *, void *, f32, f32);
extern void func_L39_00646B98(void *);
extern void func_003C7C38(void *);
extern void func_0019A180(s32, void *, void *, void *, s32, s32, f32, s32, void *);
extern void func_L39_0061ECE0(void *, void *, s32);
extern void func_L39_00673540(void *, s32, s32);
extern void func_L39_00647AD0(void *, s32);
extern s32 func_L39_00647A20(void *);
extern s32 func_L39_00673A80(void *, s32);
extern void func_L39_0063B0A8(void *);
extern void func_L39_0057B4C0(s32, s32);
extern void func_L39_0063AC60(u8 *);

/* Runs the base hero constructor, marks the player index as unset and installs the local hero
   method table. Returns the record. */
static __inline__ P_00661A40 *Ctor_00661A40(P_00661A40 *hero) {
    func_L39_00662510((u8 *)hero);
    hero->w2544 = -1;
    hero->vt = D_L39_0047B2E0;
    return hero;
}

/* Stores value as a scrambled float at scrambled: moves it to another table slot, masks it with
   a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void SetF_00661A40(u8 *scrambled, f32 value) {
    u8 *address = scrambled;
    Buf_00661A40 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    if (*scrambled == 0) {
        *scrambled = ++D_L39_004997E0[0];
    } else {
        s32 t = *scrambled;
        *scrambled = D_L39_004997E1[0];
        D_L39_004997E1[0] = t;
    }
    key = ((u32 *)D_L39_004997E0)[((u32)address * D_L39_0024B9C8) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.f[1] = value;
    work.w[1] ^= key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Decodes the scrambled float kept at scrambled. Returns 0 when its slot byte is 0. */
static __inline__ f32 GetF_00661A40(u8 *scrambled) {
    Buf_00661A40 work;
    u32 a;

    if (*scrambled == 0) {
        return 0.0f;
    } else {
        s32 index = *scrambled;
        s32 k = ((u32)scrambled - index) & 7;
        s32 m = index + 1;
        s32 i;
        u8 *out_byte = work.b;

        for (i = 0; i < 40; i += 5) {
            *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        a = work.w[0] ^ (u32)scrambled;
        work.w[1] ^= a;
        work.w[0] = a;
        return work.f[1];
    }
}

/* Spawns the hero of local player idx at the start of a multiplayer match: builds the record and
   its moby, places it, sets up camera, pad, health and network data, and hands out the starting
   weapons. */
void func_L39_00661A40(s32 local_index) {
    P_00661A40 *hero = Ctor_00661A40(&D_L39_002FB000[local_index]);
    s32 player = 0;
    s32 local_count;
    s32 i;
    Mob_00661A40 *moby;
    V_00661A40 scale;
    V_00661A40 v1;

    local_count = 0;
    for (i = 0; i < 8; i++) {
        if (D_L39_00241640->hE0[i] == D_001A5CD0.w8) {
            if (local_count == local_index) {
                player = i;
                break;
            }
            local_count++;
        }
    }
    D_001A5810.aA4[player] = D_001FC6B0[D_L39_00240370[local_index] * 0x1F0 + 0x1C];
    moby = (Mob_00661A40 *)func_003C24B0(D_L39_0047A6C0[D_L39_00241640->hC0[player]], 0x80);
    func_L01_00456160((u8 *)moby, 0);
    moby->b7E = (moby->b7E | 0x80) & 0x8F | D_L39_00241640->hD0[player] * 16;
    *(vu0_q *)&scale = 0;
    qzero(&v1);
    scale.x = 25.0f;
    scale.y = 25.0f;
    scale.z = 25.0f;
    ((VT_00661A40 *)hero->vt)->f24(hero, moby, &scale, &v1, player);
    hero->w2548 = D_L39_00241640->hD0[hero->w2544];
    D_L39_0024CE20[hero->w2544] = hero;
    func_L39_0061C1E0(hero->mob, hero->w2544);
    if (hero->w2548 == 0) {
        hero->mob->bBE |= 0x10;
        hero->mob->bBE &= ~8;
    } else if (hero->w2548 == 1) {
        hero->mob->bBE |= 8;
        hero->mob->bBE &= ~0x10;
    }
    D_L39_002410F8[player] = D_001A5810.aA4[player];
    hero->p2520 = D_L39_0049C750;
    hero->b251A = 0;
    SetF_00661A40(&hero->b2476, 15.0f);
    SetF_00661A40(&hero->b2554, 15.0f);
    hero->b255F = 0xFF;
    hero->b1A11 = 0;
    hero->b24C4 = 0;
    hero->b24C5 = 0;
    hero->p2530 = &D_L39_0024DE80[local_index];
    hero->b24C9 = local_index;
    hero->w2528 = 0;
    hero->w254C = 0;
    hero->p2534 = D_L39_00241170[local_index];
    if (*D_L39_00241120 >= 3) {
        func_L39_005C2FA8(hero->p2534, 2);
    } else {
        func_L39_005C2FA8(hero->p2534, D_001D5A50_sda);
    }
    hero->p2534->p56C = func_L39_0066EF48;
    hero->p2534->p570 = hero->o430C;
    hero->h32C = 10;
    if (*D_L39_00241120 >= 2) {
        hero->mob->b62 = 0;
    }
    {
        V_00661A40 v20;
        V_00661A40 v30;
        V_00661A40 v40;
        f32 *p = hero->p2520;

        hero->f1F4 = p[4];
        hero->f1E0 = p[5];
        hero->f1E4 = p[6];
        func_L39_00671448(hero, &v20, &v30, 1);
        hero->vA0 = v20;
        hero->vB0 = v30;
        hero->p2530->v10 = v30;
        func_0038D328(&hero->v20, &hero->vB0);
        func_0038D308(hero->mob->oC0, &hero->vB0);
        if (hero->v40.z < 0.866f) {
            hero->b1A06 = 1;
        }
        func_L39_00630548(hero);
        hero->f1200 = 0.0f;
        hero->v1290 = hero->v20;
        hero->f11E0 = hero->vB0.z;
        func_L39_00632180((u8 *)hero, hero->fE0, 1, hero->f1200, hero->f1200, 0.7f);
        func_0038D308(hero->p2530->o380, &v30);
        if (D_001A5810.aA4[hero->w2544] == 1) {
            hero->f132C = 2.0f;
        } else {
            hero->f132C = 1.15f;
        }
        func_0038CF68(&v40, &hero->v40, hero->f132C);
        vec_add_ab(&v40, &v40, &hero->vA0);
        func_L01_00412E70(hero->o11A0, &v40, hero->vB0.z, hero->p424, 0.0f);
        hero->w12CC = local_index;
        hero->w12D8 = hero->w2544;
        func_00382760(&hero->v1290, 1.0f, hero->f11E0, -hero->f1200);
        func_L01_00412FE0(hero->o11A0, &v40, hero->vB0.z, 0.0f);
        func_L39_00646B98(hero);
        if (hero->mob != 0) {
            hero->mob->b30 = 0xFF;
            hero->mob->v10 = v20;
            hero->mob->vF0 = v30;
            hero->mob->h34 |= 0x1000;
            hero->mob->h34 |= 0x66;
            hero->mob->p68->p70 = hero;
            hero->mob->p68->p0 = &hero->mob->p68->f30;
            hero->mob->p68->f30 = GetF_00661A40(&hero->b2476);
            hero->mob->p68->h34 = 0xF;
            hero->mob->p68->f40 = 0.65f;
            hero->mob->p68->b38 = hero->w2548;
            hero->mob->p68->b3E = 1;
            hero->mob->p24[0x46] = 5;
            hero->mob->b7E |= 2;
            func_003C7C38(hero->mob);
        }
        for (i = 0; i < 3; i++) {
            D_001A58D0[i][player] = D_001A5810.a14[i][local_index];
            D_001A5930[i][player] = D_001A5810.a44[i][local_index];
            D_001A5990[i][player] = D_001A5810.a74[i][local_index];
        }
        func_0019A180(hero->w2544, &v20, &v30, &D_001DAAA0_sda[hero->b251A], hero->b251A, hero->w2548,
                      GetF_00661A40(&hero->b2476), hero->w478, &hero->p2558);
        func_L39_0061ECE0(hero->p2558->o10, &v20, 0);
    }
    hero->w0 = hero->p2558->p4->w38;
    func_L39_00673540(hero->o1A40, 0xB, 0);
    func_L39_00673540(hero->o1A40, 0xE, 0);
    if (D_L39_002412DC == 0x7F9) {
        func_L39_00673540(hero->o1A40, 9, 0);
    }
    if (D_L39_00241640->b19C != 0) {
        func_L39_00647AD0(hero, 3);
    } else {
        s32 weapon = func_L39_00647A20(hero);
        func_L39_00673540(hero->o1A40, weapon, 0);
        func_L39_00673A80(hero->o1A40, weapon);
    }
    if (D_L39_00241640->b19A != 0) {
        func_L39_00673540(hero->o1A40, 0xF, 0);
    }
    hero->w2450 = 0;
    func_L39_0063B0A8(hero);
    func_L39_0057B4C0(local_index, 1);
    func_L39_0063AC60((u8 *)hero);
    hero->p2558->wC60 = -1;
    hero->p2558->wC64 = -1;
    hero->f2538 = hero->vA0.x;
    hero->f253C = hero->vA0.y;
    hero->f2540 = hero->vA0.z;
}
/* localdecomp:end func_L39_00661A40 */
