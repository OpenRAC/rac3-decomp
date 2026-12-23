#include "common.h"

typedef struct N_65FDA0 { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct N_65FDA0 *next; } N_65FDA0;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} S_6601C8;

/* declared by functions of L39_00665C18.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_00666518 */
typedef int q_00666518 __attribute__((mode(TI)));

typedef union V4_00666518 {
    q_00666518 q;
    f32 f[4];
} V4_00666518;

typedef union Buf_00666518 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00666518;

typedef struct V_00666518 {
    f32 x, y, z;
    s32 w;
} V_00666518;

typedef struct Cfg_00666518 {
    f32 f0, f4, f8;
    u8 padC[0x10 - 0xC];
    f32 f10, f14, f18;
    s32 w1C;
    u8 pad20[0x38 - 0x20];
    s32 w38;
    u8 b3C;
    u8 pad3D[3];
    s32 w40;
    f32 f44;
    u8 pad48[0x54 - 0x48];
    s32 w54;
    s32 w58[3];
    s32 w64[3];
    s32 w70[3];
} Cfg_00666518;

typedef struct Own_00666518 {
    u8 pad0[4];
    Cfg_00666518 *p4;
    u8 pad8[0x10 - 8];
    u8 a10[0x100 - 0x10];
    void *p100;
    u8 pad104[0x1B0 - 0x104];
    u8 a1B0[1];
} Own_00666518;

typedef struct Mp_00666518 {
    u8 a0[8][0x10];
    u8 pad80[0xC0 - 0x80];
    s16 hC0[8];
    s16 hD0[8];
} Mp_00666518;

typedef struct Mdl_00666518 {
    u8 pad0[0x7E];
    u8 b7E;
} Mdl_00666518;

typedef struct Sub_00666518 {
    u8 pad0[0x46];
    u8 b46;
} Sub_00666518;

typedef struct Ren_00666518 {
    void *p0;
    u8 pad4[0x30 - 4];
    f32 f30;
    s16 h34;
    u8 pad36[2];
    u8 b38;
    u8 pad39[0x3E - 0x39];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x70 - 0x44];
    struct Pl_00666518 *p70;
} Ren_00666518;

typedef struct Ob_00666518 {
    u8 pad0[0x10];
    V4_00666518 q10;
    u8 pad20[0x24 - 0x20];
    Sub_00666518 *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x62 - 0x36];
    u8 b62;
    u8 pad63[0x68 - 0x63];
    Ren_00666518 *p68;
    u8 pad6C[0x7E - 0x6C];
    u8 b7E;
    u8 pad7F[0xBE - 0x7F];
    u8 bBE;
    u8 padBF[0xC0 - 0xBF];
    u8 aC0[0xF0 - 0xC0];
    V4_00666518 qF0;
} Ob_00666518;

typedef struct Tbl_00666518 {
    u8 pad0[0x10];
    f32 f10, f14, f18;
    u8 pad1C[0x70 - 0x1C];
} Tbl_00666518;

typedef struct Ent_00666518 {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20[0x80 - 0x20];
} Ent_00666518;

typedef struct Vt_00666518 {
    u8 pad0[0x24];
    void (*fn24)(struct Pl_00666518 *, Mdl_00666518 *, Cfg_00666518 *, V_00666518 *, s32);
} Vt_00666518;


typedef struct Pl_00666518 {
    s32 w0;
    u8 pad4[0x10];
    Vt_00666518 *vt;
    u8 pad18[0x8];
    V4_00666518 v20;
    u8 pad30[0x70];
    V4_00666518 vA0;
    V4_00666518 vB0;
    u8 padC0[0x20];
    f32 aE0[4];
    u8 padF0[0xF0];
    f32 f1E0;
    f32 f1E4;
    u8 pad1E8[0xC];
    f32 f1F4;
    u8 pad1F8[0x22C];
    u8 *p424;
    u8 pad428[0xD78];
    u8 a11A0[0x40];
    f32 f11E0;
    u8 pad11E4[0x1C];
    f32 f1200;
    u8 pad1204[0x8C];
    V4_00666518 v1290;
    u8 pad12A0[0x2C];
    s32 w12CC;
    u8 pad12D0[0x8];
    s32 w12D8;
    u8 pad12DC[0x708];
    u8 h19E4;
    u8 pad19E5[0x5B];
    u8 a1A40[0x13];
    u8 h1A53;
    u8 pad1A54[0x8F4];
    s32 w2348;
    s32 w234C;
    u8 pad2350[0x60];
    V4_00666518 v23B0;
    u8 a23C0[0x30];
    u8 pad23F0[0x86];
    u8 h2476;
    u8 pad2477[0xA3];
    u8 b251A;
    u8 pad251B[0x5];
    Tbl_00666518 *p2520;
    Ob_00666518 *p2524;
    u8 pad2528[0x8];
    u8 *p2530;
    u8 pad2534[0x10];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x8];
    u8 h2554;
    u8 pad2555[0x3];
    struct Own_00666518 *p2558;
    u8 pad255C[0x3];
    u8 b255F;
    u8 pad2560[0x2824];
    s32 w4D84;
    u8 pad4D88[0x38];
} Pl_00666518;

extern Pl_00666518 D_L39_00310900[];
extern u8 D_L39_0047B338[];
extern s32 D_L39_0047A6C0[];
extern Mp_00666518 *D_L39_00241640;
extern Tbl_00666518 D_L39_0049C750[];
extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u32 D_L39_0024B9C8;
extern Ent_00666518 D_L39_0049C890[];
extern s32 D_001A58D0[][8];
extern s32 D_001A5930[][8];
extern s32 D_001A5990[][8];
extern u8 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern u8 D_L39_002461B0[] __attribute__((section(".sdata")));

extern void func_L39_00620BE8(void);
extern void *func_L39_00662510(u8 *p);
extern void func_0038CC88(void *, void *, s32);
extern Mdl_00666518 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, s32);
extern void *func_001206F4(void *, void *);
extern void *func_L39_0055D598(u8 *);
extern void func_003C7C38(void *);
extern void func_L39_0061C1E0(void *, s32);
extern void func_L39_0061ECE0(void *, void *, s32);
extern void func_0038D308(void *, void *);
extern void func_0038D328(void *, void *);
extern void func_L39_00632180(u8 *, f32 *, s32, f32, f32, f32);
extern void func_L01_00412E70(void *, void *, f32, u8 *, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L39_00673A80(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void Prep_00666518(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++D_L39_004997E0[0];
    } else {
        old_index = *scrambled;
        *scrambled = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_index;
    }
}

/* Stores value as a scrambled float at scrambled: moves it to another table slot, masks it with
   a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void SetF_00666518(u8 *scrambled, f32 value) {
    u8 *address = scrambled;
    Buf_00666518 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_00666518(scrambled);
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

/* Stores value as a scrambled 32-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set_00666518(u8 *scrambled, u32 value) {
    u8 *address = scrambled;
    Buf_00666518 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_00666518(scrambled);
    key = ((u32 *)D_L39_004997E0)[((u32)address * D_L39_0024B9C8) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[1] = value ^ key;
    work.w[0] = (u32)scrambled ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Decodes the scrambled float kept at scrambled. Returns 0 when its slot byte is 0. */
static __inline__ f32 DecF_00666518(u8 *scrambled) {
    Buf_00666518 work;
    u32 a;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0.0f;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = work.w[0] ^ (u32)scrambled;
    work.w[0] = a;
    work.w[1] ^= a;
    return work.f[1];
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void PrepC_00666518(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++D_L39_00483A00[0];
    } else {
        old_index = *scrambled;
        *scrambled = D_L39_00483A01[0];
        D_L39_00483A01[0] = old_index;
    }
}

/* Stores value as a scrambled 16-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set16C_00666518(u8 *scrambled, s16 value) {
    u8 *address = scrambled;
    Buf_00666518 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    PrepC_00666518(scrambled);
    key = ((u32 *)D_L39_00483A00)[((u32)address * D_L39_0024B9C8) % 418];
    k = ((u32)scrambled - *scrambled) & 7;
    work.h[2] = value;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00483A00[((k + i) & 7) * 209 + m] = *in_byte++;
    }
}

/* Runs the base hero constructor and installs the remote hero method table. Returns the record. */
static __inline__ Pl_00666518 *Ctor_00666518(Pl_00666518 *hero) {
    func_L39_00662510((u8 *)hero);
    hero->vt = (Vt_00666518 *)D_L39_0047B338;
    return hero;
}

/* Returns the hero's moby. */
static __inline__ Ob_00666518 *moby_00666518(Pl_00666518 *hero) { return hero->p2524; }

/* Copies a quadword from s to d. */
static __inline__ void Copy_00666518(V4_00666518 *dest, V4_00666518 *source) {
    dest->q = source->q;
}

/* Spawns the hero of a remote player from his shared player data: builds the record and its
   moby, places it at the received position and rotation, and sets up health, weapon settings,
   model and camera. */
void func_L39_00666518(Own_00666518 *net_data) {
    V_00666518 rotation;
    s32 player;
    Pl_00666518 *hero;
    Mdl_00666518 *moby;
    s32 i;
    f32 f;
    u8 team;
    f32 health;

    func_L39_00620BE8();
    player = net_data->p4->w54;
    hero = Ctor_00666518(&D_L39_00310900[player]);
    moby = func_003C24B0(D_L39_0047A6C0[D_L39_00241640->hC0[player]], 0x80);
    func_L01_00456160(moby, 0);
    moby->b7E = (moby->b7E | 0x80) & 0x8F | D_L39_00241640->hD0[player] * 16;
    rotation.x = net_data->p4->f10;
    rotation.y = net_data->p4->f14;
    rotation.z = net_data->p4->f18;
    rotation.w = 0;
    hero->vt->fn24(hero, moby, net_data->p4, &rotation, player);
    team = net_data->p4->b3C;
    hero->b255F = 0xFF;
    hero->b251A = team;
    hero->p2520 = &D_L39_0049C750[hero->b251A];
    hero->w0 = net_data->p4->w38;
    hero->w2548 = net_data->p4->w40;
    SetF_00666518(&hero->h2476, net_data->p4->f44);
    SetF_00666518(&hero->h2554, net_data->p4->f44);
    for (i = 0; i < 3; i++) {
        D_001A58D0[i][player] = net_data->p4->w58[i];
        D_001A5930[i][player] = net_data->p4->w64[i];
        D_001A5990[i][player] = net_data->p4->w70[i];
    }
    func_001206F4(net_data->a1B0, D_L39_00241640->a0[player]);
    func_L39_0055D598((u8 *)hero);
    hero->w4D84 = 0;
    if (moby_00666518(hero) != 0) {
        moby_00666518(hero)->p68->p0 = &moby_00666518(hero)->p68->f30;
        health = DecF_00666518(&hero->h2476);
        moby_00666518(hero)->p68->f30 = health;
        moby_00666518(hero)->p68->h34 = 0xF;
        moby_00666518(hero)->p68->f40 = 0.65f;
        moby_00666518(hero)->p68->b38 = hero->w2548;
        moby_00666518(hero)->p68->b3E = 1;
        moby_00666518(hero)->p68->p70 = hero;
        moby_00666518(hero)->h34 |= 0x1020;
        moby_00666518(hero)->h34 |= 0x46;
        moby_00666518(hero)->b7E |= 2;
        moby_00666518(hero)->p24->b46 = 5;
        moby_00666518(hero)->b62 = 0;
        Copy_00666518(&moby_00666518(hero)->q10, &hero->vA0);
        Copy_00666518(&moby_00666518(hero)->qF0, &hero->vB0);
        func_003C7C38(moby_00666518(hero));
    }
    hero->w234C = 0;
    hero->w2348 = 0;
    hero->f1F4 = D_L39_0049C750[hero->b251A].f10;
    hero->f1E0 = D_L39_0049C750[hero->b251A].f14;
    hero->f1E4 = D_L39_0049C750[hero->b251A].f18;
    func_L39_0061C1E0(moby_00666518(hero), hero->w2544);
    if (hero->w2548 == 0) {
        moby_00666518(hero)->bBE |= 0x10;
        moby_00666518(hero)->bBE &= ~8;
    } else if (hero->w2548 == 1) {
        moby_00666518(hero)->bBE |= 8;
        moby_00666518(hero)->bBE &= ~0x10;
    }
    D_L39_0024CE20[player] = (u8 *)hero;
    hero->p2558 = net_data;
    {
        V_00666518 position;
        s32 t;
        t = net_data->p4->w1C;
        position.x = net_data->p4->f0;
        position.y = net_data->p4->f4;
        position.z = net_data->p4->f8;
        net_data->p100 = D_L39_002461B0 + hero->b251A * 0x28;
        func_L39_0061ECE0(net_data->a10, &position, t);
    }
    Copy_00666518((V4_00666518 *)(hero->p2530 + 0x10), &hero->vB0);
    Copy_00666518(&hero->v23B0, &hero->vB0);
    func_0038D308(hero->p2530 + 0x380, &hero->vB0);
    func_0038D328(&hero->v20, &hero->vB0);
    func_0038D308(moby_00666518(hero)->aC0, &hero->vB0);
    hero->f1200 = 0.0f;
    hero->f11E0 = hero->vB0.f[2];
    Copy_00666518(&hero->v1290, &hero->v20);
    f = hero->f1200;
    func_L39_00632180((u8 *)hero, hero->aE0, 1, f, f, 0.7f);
    func_0038CC88(hero->a23C0, hero->p2530 + 0x380, 0x30);
    func_L01_00412E70(hero->a11A0, &hero->vA0, hero->vB0.f[2], hero->p424, f);
    hero->w12CC = 0;
    hero->w12D8 = hero->w2544;
    func_00382760(&hero->v1290, 1.0f, hero->f11E0, -hero->f1200);
    func_L39_00673A80(hero->a1A40, 1);
    Set16C_00666518(&hero->h1A53, D_L39_0049C890[1].h1E);
    Set_00666518(&hero->h19E4, 0);
    func_003C3A10(moby_00666518(hero), 0, 0, -1);
}
/* localdecomp:end func_L39_00666518 */
