#include "common.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void func_L39_00637E10(void *);

/* localdecomp:start func_L39_00637EC8 */
#include "vu0.h"

typedef struct V4_00637EC8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00637EC8;

typedef union Buf_00637EC8 {
    V4_00637EC8 v;
    u8 b[8];
    u32 w[2];
} Buf_00637EC8;

typedef struct Msg_00637EC8 {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    f32 pos[3];
    f32 rot[3];
    s16 h1C;
    u8 b1E;
} Msg_00637EC8;

typedef struct VT_00637EC8 {
    u8 pad0[0x30];
    void (*f30)(void *);
    void (*f34)(void *, s32, s32, s32, s32);
} VT_00637EC8;

typedef struct P2524_00637EC8 {
    u8 pad0[0x10];
    V4_00637EC8 v10;
    u8 pad20[0x41 - 0x20];
    u8 b41;
    u8 pad42;
    u8 b43;
    u8 pad44[0xC0 - 0x44];
    u8 bC0[0x40];
} P2524_00637EC8;

typedef struct P50_00637EC8 {
    u8 pad0[0x94];
    s32 w94;
} P50_00637EC8;

typedef struct P2530_00637EC8 {
    u8 pad0[0x50];
    P50_00637EC8 *p50;
    u8 pad54[0x458 - 0x54];
    s32 w458;
} P2530_00637EC8;

typedef struct Self_00637EC8 {
    u8 pad0[0x14];
    VT_00637EC8 *vt;
    u8 pad18[0x20 - 0x18];
    V4_00637EC8 v20;
    u8 pad30[0x40 - 0x30];
    V4_00637EC8 v40;
    u8 pad50[0xA0 - 0x50];
    V4_00637EC8 vA0;
    V4_00637EC8 vB0;
    u8 padC0[0xE0 - 0xC0];
    f32 fE0[4];
    u8 padF0[0x260 - 0xF0];
    V4_00637EC8 v260;
    u8 pad270[0x2DE - 0x270];
    s16 h2DE;
    u8 pad2E0[0x424 - 0x2E0];
    s32 w424;
    u8 pad428[0x11A0 - 0x428];
    u8 b11A0[0x40];
    f32 f11E0;
    u8 pad11E4[0x1200 - 0x11E4];
    s32 w1200;
    u8 pad1204[0x1280 - 0x1204];
    u16 h1280;
    u8 pad1282[0x1290 - 0x1282];
    V4_00637EC8 v1290;
    u8 pad12A0[0x12C0 - 0x12A0];
    f32 f12C0;
    u8 pad12C4[0x12CC - 0x12C4];
    s32 w12CC;
    u8 pad12D0[0x12D8 - 0x12D0];
    s32 w12D8;
    u8 pad12DC[0x132C - 0x12DC];
    f32 f132C;
    u8 pad1330[0x1334 - 0x1330];
    s32 w1334;
    u8 pad1338[0x1630 - 0x1338];
    u8 b1630[0x150];
    u8 b1780[4];
    u8 pad1784[0x19E6 - 0x1784];
    u8 b19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;
    u8 pad1A07[0x1A14 - 0x1A07];
    u8 b1A14;
    u8 b1A15;
    u8 pad1A16[0x24C9 - 0x1A16];
    u8 b24C9;
    u8 pad24CA[0x251C - 0x24CA];
    s32 w251C;
    u8 pad2520[0x2524 - 0x2520];
    P2524_00637EC8 *p2524;
    u8 pad2528[0x2530 - 0x2528];
    P2530_00637EC8 *p2530;
    s32 w2534;
    f32 f2538;
    f32 f253C;
    f32 f2540;
    s32 w2544;
    u8 pad2548[0x44ED - 0x2548];
    u8 b44ED;
} Self_00637EC8;

typedef struct Tab_00637EC8 {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} Tab_00637EC8;

typedef struct Net_00637EC8 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x170 - 8];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} Net_00637EC8;

extern void func_L39_0063D240(void *, s32);
extern void func_L01_004606A8(s32);
extern void func_0038D328(void *, void *);
extern void func_0038D308(void *, void *);
extern s32 func_L39_00632180(u8 *, f32 *, s32, f32, f32, f32);
extern void func_L01_0044E740(void *);
extern void func_L39_00622288(void *);
extern void func_L39_0063EC78(void *);
extern void func_L39_0062B670(void *, s32, s32);
extern void func_L39_00630548(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00412E70(void *, V4_00637EC8 *, f32, f32, s32);
extern void func_L01_00412FE0(void *, V4_00637EC8 *, f32, f32);
extern void func_L39_00646B98(void *);
extern void func_L39_0057B4C0(s32, s32);
extern void func_L39_005AC128(void *);
extern void func_0038CC88(void *, void *, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern u8 D_L39_004997E0[];
typedef struct G_00637EC8 {
    u8 pad0[0x450];
    s32 w450;
} G_00637EC8;

extern G_00637EC8 D_L39_0024DE80;
__asm__(".extern D_L39_0024DE80, 16");
extern Tab_00637EC8 D_001A5810;
extern Net_00637EC8 D_001A5CD0;
extern s32 D_002405D0;

/* Places the multiplayer hero at a position (clamped into 2..1021 on each axis) and rotation and
   resets his matrices, trails, camera and movement; new_state other than -1 is entered through
   the hero's vtable. A local hero also sends the placement to the network on the first client
   that may. */
void func_L39_00637EC8(void *hero_ptr, void *position, void *rotation, s32 new_state, s32 reset_camera, s32 clear_pad, s32 extra) {
    Self_00637EC8 *hero = hero_ptr;
    V4_00637EC8 *pos = position;
    V4_00637EC8 *rot = rotation;
    f32 save;
    Buf_00637EC8 buf;
    u8 *q;
    u32 r;
    s32 in_state_type_11;

    if (hero->b1A14 != 0 && hero->w251C != 0) {
        func_L39_0063D240(hero, 1);
    }
    if (clear_pad != 0) {
        func_L01_004606A8(hero->w2534);
    }
    if (pos->x < 2.0f || pos->x > 1021.0f || pos->y < 2.0f || pos->y > 1021.0f ||
        pos->z < 2.0f || pos->z > 1021.0f) {
        if (pos->x < 2.0f) pos->x = 2.0f;
        if (pos->x > 1021.0f) pos->x = 1021.0f;
        if (pos->y < 2.0f) pos->y = 2.0f;
        if (pos->y > 1021.0f) pos->y = 1021.0f;
        if (pos->z < 2.0f) pos->z = 2.0f;
        if (pos->z > 1021.0f) pos->z = 1021.0f;
    }
    hero->vA0 = *pos;
    hero->p2524->v10 = *pos;
    hero->vB0 = *rot;
    func_0038D328(&hero->v20, &hero->vB0);
    func_0038D308(hero->p2524->bC0, &hero->vB0);
    hero->v1290 = hero->v20;
    hero->f11E0 = hero->vB0.z;
    hero->w1200 = 0;
    if (hero->v40.z < 0.866f) {
        hero->b1A06 = 1;
    }
    func_L39_00632180((u8 *)hero, hero->fE0, 1, 0.0f, 0.0f, 0.7f);
    hero->vt->f30(hero);
    func_L01_0044E740(hero->b1630);
    func_L01_0044E740(hero->b1780);
    hero->h2DE = 1;
    func_L39_00622288(hero);
    func_L39_0063EC78(hero);
    if (new_state != -1) {
        hero->vt->f34(hero, new_state, 1, 1, 1);
    }
    func_L39_0062B670(hero, hero->p2524->b43, hero->p2524->b41);

    q = &hero->b19E6;
    if (*q == 0) {
        r = 0;
    } else {
        s32 n, k, msg, i;
        u8 *d;
        u32 x, y;

        n = *q;
        k = ((u32)q - n) & 7;
        msg = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = D_L39_004997E0[msg + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    in_state_type_11 = (r == 0x11);
    if (in_state_type_11) {
        D_L39_0024DE80.w450 = 1;
    } else {
        D_L39_0024DE80.w450 = 0;
    }
    func_L39_00630548(hero);
    /* Keeps the earlier position when the new one is within 1 unit of it. */
    if (func_0038CF00(&hero->vA0, &hero->v260) < 1.0f) {
        hero->vA0 = hero->v260;
    }
    {
        save = hero->f12C0;
        if (D_001A5810.bA4[hero->w2544] == 1) {
            hero->f132C = 2.0f;
        } else {
            hero->f132C = 1.15f;
        }
        func_0038CF68(&buf.v, &hero->v40, hero->f132C);
        vec_add_ab(&buf.v, &buf.v, &hero->vA0);
        func_L01_00412E70(hero->b11A0, &buf.v, hero->vB0.z, 0.0f, hero->w424);
        if (hero->b1A14 != 0) {
            hero->w12CC = hero->b24C9;
        } else {
            hero->w12CC = 0;
        }
        hero->w1334 = 0;
        hero->w12D8 = hero->w2544;
        if (hero->v40.z > 0.99f) {
            hero->h1280 |= 2;
        } else {
            hero->h1280 &= ~2;
        }
        func_L01_00412FE0(hero->b11A0, &buf.v, hero->vB0.z, 0.0f);
    }
    func_L39_00646B98(hero);
    hero->p2530->w458 = 1;
    hero->f12C0 = save;
    if (reset_camera != 0 && hero->b1A14 != 0) {
        func_L39_0057B4C0(hero->p2530->p50->w94, 1);
    }
    func_L39_005AC128(hero->p2524);
    if (hero->b1A14 != 0) {
        Msg_00637EC8 msg;

        msg.b0 = hero->w2544;
        func_0038CC88(msg.pos, pos, 12);
        func_0038CC88(msg.rot, rot, 12);
        msg.b2 = clear_pad;
        msg.h1C = new_state;
        msg.b1E = extra;
        msg.b1 = hero->b1A15;
        msg.b3 = hero->b44ED;
        if (D_001A5CD0.w170 == 0) {
            func_0014AD08(D_001A5CD0.b7D4 | 0x40, D_001A5CD0.w4, -1, D_002405D0, 0x20, &msg);
        }
        hero->f2538 = hero->vA0.x;
        hero->f253C = hero->vA0.y;
        hero->f2540 = hero->vA0.z;
    }
}
/* localdecomp:end func_L39_00637EC8 */
