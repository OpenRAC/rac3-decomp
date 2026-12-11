#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad[9668];
    s32 a;
    s32 pad2;
    s32 b;
} S_004E5540;
typedef struct {
    u8 pad0[9836];
    f32 arr[32];
    s32 f26EC;
    s32 f26F0;
} G_4E5630;
typedef struct S_4E56A8vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S_4E56A8vec __attribute__((aligned(16)));
typedef struct S_4E56A8c {
    u8 pad0[0x46];
    u8 x46;
} S_4E56A8c;
typedef struct S_4E56A8m {
    u8 pad0[0x10];
    S_4E56A8vec x10;
    u8 pad20[4];
    S_4E56A8c *x24;
} S_4E56A8m;
typedef struct S_4E56A8g {
    u8 pad0[0x80];
    S_4E56A8vec x80;
    u8 pad90[0x2A8];
    f32 x338;
    u8 pad33c[0x2288];
    s32 x25C4;
} S_4E56A8g;
typedef struct S_4E56A8q {
    S_4E56A8vec x0;
    f32 x10;
    f32 x14;
    f32 x18;
} S_4E56A8q;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x64 - 0x21];
    void (*fn64)(void);
} S_4E8698o;
typedef struct {
    u8 pad0[0x1200];
    S_4E8698o *p0;
    S_4E8698o *p4;
    u8 pad8[0x14 - 0x8];
    s32 w14;
    u8 pad18[0x24 - 0x18];
    s32 w24;
    s32 w28;
} S_4E8698e;
typedef struct {
    u8 pad0[9664];
    s32 unk25C0;
    s32 unk25C4;
    s32 pad25C8;
    s32 unk25CC;
    u8 pad25D0[24];
    u8 unk25E8;
    u8 pad25E9[4];
    u8 unk25ED;
    u8 pad25EE;
    u8 unk25EF;
} S_001A4BE0;
typedef struct M004E9888 {
    u8 pad0[16];
    s128 pos;
    u8 pad20[52 - 32];
    u16 h52;
    u8 pad36[64 - 54];
    u8 b64;
    u8 b65;
    u8 b66;
    u8 b67;
    u8 pad44[88 - 68];
    s32 w88;
    s32 w92;
    u8 pad60[156 - 96];
    s32 w156;
} M004E9888;
typedef struct {
    u8 pad0[128];
    s128 q128;
    u8 pad90[3060 - 144];
    M004E9888 *m3060;
    M004E9888 *m3064;
    M004E9888 *m3068;
    u8 padC00[3076 - 3072];
    f32 f3076;
    u8 padC08[6672 - 3080];
    s32 w6672;
    u8 pad1A14[6688 - 6676];
    M004E9888 *m6688;
    M004E9888 *m6692;
    u8 pad1A28[6736 - 6696];
    M004E9888 *m6736;
    u8 pad1A54[6744 - 6740];
    M004E9888 *m6744;
    u8 pad1A5C[9664 - 6748];
    M004E9888 *m9664;
    s32 w9668;
    u8 pad25C8[9700 - 9672];
    u8 b9700;
    u8 pad25E5[10320 - 9701];
    s32 w10320;
    s32 w10324;
    s16 h10328;
} P004E9888;
typedef struct { u8 pad[0xAA]; s16 t; } S4EA;
typedef struct {
    /* 0x0000 */ u8 pad0[64];
    /* 0x0040 */ u8 v64[64];
    /* 0x0080 */ s128 v128;
    /* 0x0090 */ u8 v144[8];
    /* 0x0098 */ f32 f152;
    /* 0x009C */ u8 pad9c[656 - 156];
    /* 0x0290 */ s32 w656;
    /* 0x0294 */ u8 pad294[5172 - 660];
    /* 0x1434 */ s16 h5172;
    /* 0x1436 */ u8 pad1436[8256 - 5174];
    /* 0x2040 */ s128 hist[32];
    /* 0x2240 */ u8 pad2240[8800 - 8768];
    /* 0x2260 */ f32 f8800;
    /* 0x2264 */ f32 f8804;
    /* 0x2268 */ u8 pad2268[9668 - 8808];
    /* 0x25C4 */ s32 w9668;
    /* 0x25C8 */ u8 pad25c8[9716 - 9672];
    /* 0x25F4 */ u8 b9716;
    /* 0x25F5 */ u8 pad25f5[9836 - 9717];
    /* 0x266C */ f32 fhist[32];
    /* 0x26EC */ s32 w9964;
    /* 0x26F0 */ s32 w9968;
    /* 0x26F4 */ s32 w9972;
    /* 0x26F8 */ s32 w9976;
    /* 0x26FC */ u8 pad26fc[10296 - 9980];
    /* 0x2838 */ f32 f10296;
    /* 0x283C */ f32 f10300;
    /* 0x2840 */ f32 f10304;
} func_004EA708_P;
typedef struct { u8 pad[432]; s32 a; s32 b; } S_004EAA60;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[152];
    u8 f98[264];
    f32 f1A0;
    u8 f1A4[4];
    f32 f1A8;
    u8 pad1AC[5380];
    s32 f16B0;
    u8 pad16B4[3893];
    u8 f25E9;
    u8 pad25EA[10];
    u8 f25F4;
} G_004EAFF8;

typedef union {
    s128 q;
    f32 f[4];
} Vec_004E5300;
typedef struct {
    u8 pad0[516];
    s16 f516;
    u8 pad518[616];
    u8 f1134;
    u8 pad1135[545];
    s32 f1680;
    s32 f1684;
    f32 f1688;
    s32 f1692;
    u8 pad1696[12];
    s32 f1708;
    u8 pad1712[7964];
    s32 f9676;
} Game_004E5300;

typedef struct {
    u8 pad0[0xE78];
    u8 *objects[2];
    u32 padp;
    u32 pending;
    u8 pad1[0x25C0 - 0xE88];
    void *resource;
    u8 pad2[0x25E4 - 0x25C4];
    u8 disabled;
    u8 pad3[4];
    u8 enabled;
    u8 pad4;
    u8 active;
    u8 mode;
} S_004EA638;

typedef struct Cap_004EE068 {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ S_4E56A8vec v80;
    /* 0x090 */ u8 pad90[0x1B8 - 0x90];
    /* 0x1B8 */ s32 f1B8;
    /* 0x1BC */ u8 pad1BC[0x260 - 0x1BC];
    /* 0x260 */ S_4E56A8vec v260;
    /* 0x270 */ f32 top;
    /* 0x274 */ f32 bottom;
    /* 0x278 */ f32 top_target;
    /* 0x27C */ f32 bottom_target;
    /* 0x280 */ f32 radius_target;
    /* 0x284 */ f32 radius;
    /* 0x288 */ f32 radius_vel;
    /* 0x28C */ u8 pad28C[0x2A7 - 0x28C];
    /* 0x2A7 */ u8 wall_hit;
    /* 0x2A8 */ u8 pad2A8[0x360 - 0x2A8];
    /* 0x360 */ s32 f360;
    /* 0x364 */ u8 pad364[0x46E - 0x364];
    /* 0x46E */ u8 f46E;
    /* 0x46F */ u8 pad46F[0x47C - 0x46F];
    /* 0x47C */ s16 f47C;
    /* 0x47E */ u8 pad47E[0x488 - 0x47E];
    /* 0x488 */ f32 f488;
    /* 0x48C */ u8 pad48C[0x1474 - 0x48C];
    /* 0x1474 */ u8 f1474;
    /* 0x1475 */ u8 pad1475;
    /* 0x1476 */ u8 f1476;
    /* 0x1477 */ u8 pad1477[0x25C4 - 0x1477];
    /* 0x25C4 */ s32 move_state;
    /* 0x25C8 */ s32 pad25C8;
    /* 0x25CC */ s32 control_mode;
    /* 0x25D0 */ s32 pad25D0;
    /* 0x25D4 */ s32 prev_control_mode;
    /* 0x25D8 */ u8 pad25D8[0x25E0 - 0x25D8];
    /* 0x25E0 */ s32 f25E0;
    /* 0x25E4 */ u8 vehicle_mode;
} Cap_004EE068;

typedef struct {
    u8 pad0[0xC18];
    f32 plane;
    f32 depth;
} Interval_004EE7F8;

typedef struct MovementView_004EEEC0 {
    u8 pad0[0x3EF];
    u8 alternate;
    u8 pad1[0x25E9 - 0x3F0];
    u8 special;
    u8 pad2[0x2838 - 0x25EA];
    f32 speed;
} MovementView_004EEEC0;

typedef struct {
    u8 pad0[0x1FC];
    s16 h1FC;
    u8 pad1FE[0xC0C - 0x1FE];
    s32 wC0C;
    u8 padC10[0xE80 - 0xC10];
    u8 *overlayE80;
    u8 padE84[0x25C0 - 0xE84];
    u8 *res25C0;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 w25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA[0x27FC - 0x25EA];
    void *obj27FC;
    u8 pad2800[0x287C - 0x2800];
    s16 h287C;
} G_004E9D40;

typedef struct {
    u8 pad0[0x18];
    s32 category;
    u8 pad1C[0x24 - 0x1C];
    s32 primary;
    s32 held;
    s32 alternate;
    s32 flags;
    u8 pad34[0xF0 - 0x34];
    /* size 0xF0 */
} Def_004EA7D8;
typedef struct {
    u8 first[0x600];
    u8 second[0x600];
} Buf_004EA7D8;

typedef struct {
    u8 pad0[0xE78];
    s32 slots[2];
    s32 padE80;
    s32 cancel;
    u8 padE88[0x1180 - 0xE88];
    s32 idleTimer;
    u8 pad1184[0x15A0 - 0x1184];
    f32 stick;
    u8 pad15A4[0x25C0 - 0x15A4];
    s32 moby;
    s32 pad25C4;
    s32 pad25C8;
    s32 controlMode;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 active;
    u8 pad25EA;
    u8 flags;
    u8 dual;
    u8 pad25ED[0x2830 - 0x25ED];
    s32 animation;
    s32 item;
    u8 pad2838[0x2874 - 0x2838];
    s16 suppressed;
} Anim_004EA7D8;
typedef struct {
    u8 pad0[8];
    f32 weight;
    u8 pad0C[0x38 - 0xC];
    u8 *first;
    u8 *second;
} Slot_004EA7D8;

/* localdecomp:start func_L01_004E8EE0 */

extern u8 D_00142CAE[];
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];

extern s32 func_L01_004E8BC8(s128 *, s32 *, s128 *, s32 *, f32 *, s32 *, s32, s32, s32);

void func_L01_004E8EE0(void) {
    u8 *d;
    u8 *e;
    u8 *q;
    s32 v;
    s128 vec[2];
    s32 w48;
    s32 w52;
    f32 f56;
    s32 w60;
    f32 dz;

    if (D_00142CAE[0] == 0) {
        return;
    }
    d = D_001A4BE0;
    *(s32 *)(d + 1500) = 0;
    if (*(s16 *)(d + 500) != 0) {
        return;
    }
    v = *(s32 *)(d + 9676);
    if (v == 2 || v == 0 || v == 1 || v == 6) {
        goto go;
    }
    if (*(s32 *)(d + 9668) == 1) {
        goto go;
    }
    if ((u32)(*(s32 *)(d + 9668) - 40) < 2) {
        if (*(s32 *)(d + 1504) != 0 || *(s32 *)(d + 1588) != 0) {
            goto go;
        }
    }
    if (v != 4) {
        return;
    }
    if (d[1134] == 0 && *(s16 *)(d + 502) == 0) {
        return;
    }
go:
    q = D_001A4C60;
    vec[1] = *(s128 *)q;
    if (func_L01_004E8BC8(&vec[1], &w48, &vec[0], &w52, &f56, &w60, 0, 0, 0) == 0) {
        return;
    }
    d = q - 0x80;
    if (*(s32 *)(d + 9668) == 40 && *(s32 *)(d + 1588) != 0 && w48 == *(s32 *)(d + 1488)) {
        return;
    }
    e = D_001A4BE0;
    dz = *(f32 *)(e + 136) - ((f32 *)&vec[0])[2];
    if (!(-0.5f < dz)) {
        return;
    }
    if (!(dz < 0.57f) && *(s16 *)(e + 502) == 0) {
        return;
    }
    *(s128 *)(e + 1392) = vec[0];
    *(s32 *)(e + 1488) = w48;
    *(s32 *)(e + 1492) = w52;
    *(f32 *)(e + 1496) = f56;
    *(s32 *)(e + 1524) = w60;
    *(s32 *)(e + 1500) = 1;
}
/* localdecomp:end func_L01_004E8EE0 */

/* localdecomp:start func_L01_004E9090 */
extern void func_L01_005110E8(s32, s32, f32, f32, f32);
void func_L01_004E9090(s32 a0) {
    func_L01_005110E8(a0, 1, 0.3f, 0.0f, 1.34f);
}
/* localdecomp:end func_L01_004E9090 */

/* localdecomp:start func_L01_004E90C8 */
extern s32 func_L01_004E8BC8(s128 *, s32 *, s128 *, s32 *, f32 *, s32 *, s32, s32, s32);
extern void func_L01_004E9090(s32 a0);
extern u8 D_001A4BE0[];



extern s128 D_001A5250;
extern u8 *D_001D52FC;

void func_L01_004E90C8(void) {
    Vec_004E5300 a;
    Vec_004E5300 b;
    s32 i48;
    s32 i52;
    f32 f56;
    s32 i60;
    f32 k;
    f32 d;
    s32 m;
    Game_004E5300 *g;
    s128 *pv;

    (*(Game_004E5300 *)&D_001A4BE0).f1692 = 0;
    if ((*(Game_004E5300 *)&D_001A4BE0).f516 != 0) {
        return;
    }
    ((void (*)(Vec_004E5300 *))func_L01_004E9090)(&a);
    m = (*(Game_004E5300 *)&D_001A4BE0).f9676;
    if ((m == 4 && (*(Game_004E5300 *)&D_001A4BE0).f1134 == 0) || m == 2 || m == 15) {
        if (((s32 (*)(Vec_004E5300 *, s32 *, Vec_004E5300 *, s32 *, f32 *, s32 *, s32, s32, s32))func_L01_004E8BC8)(&a, &i48, &b, &i52, &f56, &i60, 0, 0, 1) == 0) {
            return;
        }
        d = a.f[2] - b.f[2];
        k = -0.7f;
        if (*(s32 *)(D_001D52FC + 420) & 0x80) {
            k = -1.2f;
        }
        if (k < d && d < 0.4f) {
            pv = &D_001A5250;
            *pv = b.q;
            g = (Game_004E5300 *)((u8 *)pv - 1648);
            g->f1680 = i48;
            g->f1684 = i52;
            g->f1688 = f56;
            g->f1708 = i60;
            g->f1692 = 1;
        }
    }
}
/* localdecomp:end func_L01_004E90C8 */

/* localdecomp:start func_L01_004E9200 */
extern u8 D_001A4BE0[];

s32 func_L01_004E9200(s32 arg0) {
    void *temp_a0;

    temp_a0 = (arg0 * 0x50) + D_001A4BE0;
    if ((*(s32 *)((u8 *)temp_a0 + 0x1224)) == 2) {
        return (*(s32 *)((u8 *)temp_a0 + 0x1200));
    }
    return 0;
}
/* localdecomp:end func_L01_004E9200 */

/* localdecomp:start func_L01_004E9238 */
extern u8 D_001A4BE0[];

s32 func_L01_004E9238(arg0)
s32 arg0;
{
    u8 *p = (arg0 * 0x50) + D_001A4BE0;

    if (*(s32 *)(p + 0x1224) == 2) {
        return *(s32 *)(p + 0x1228);
    }
    return -1;
}
/* localdecomp:end func_L01_004E9238 */

/* localdecomp:start func_L01_004E9270 */
extern s32 func_L01_004E9238();

int func_L01_004E9270(void)
{
    return func_L01_004E9238() == 30;
}
/* localdecomp:end func_L01_004E9270 */

/* localdecomp:start func_L01_004E9298 */
extern s32 func_L01_004E9238();

int func_L01_004E9298(void)
{
    return func_L01_004E9238() == 23;
}
/* localdecomp:end func_L01_004E9298 */

/* localdecomp:start func_L01_004E92C0 */
extern s32 func_L01_004E9238();

s32 func_L01_004E92C0(void) {
    s32 v = func_L01_004E9238();

    if (v == 13 || v == 28 || v == 29 || v == 14) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E92C0 */

/* localdecomp:start func_L01_004E9308 */
extern u8 D_001A4BE0[];

int func_L01_004E9308(void)
{
    S_004E5540 *p = &(*(S_004E5540 *)&D_001A4BE0);
    if ((u32)(p->b - 17) < 2 || p->a == 108 || p->a == 132 || p->a == 120 || p->a == 119) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E9308 */

/* localdecomp:start func_L01_004E9358 */
s32 func_L01_004E9358(u8 *a0, s32 a1) {
    if (a1 == 255) a1 = a0[169];
    return a1;
}
/* localdecomp:end func_L01_004E9358 */

/* localdecomp:start func_L01_004E9370 */
extern f32 D_001A57F8[];

s32 func_L01_004E9370(s32 kind, f32 *out)
{
    *out = 0.0f;
    switch (kind) {
    case 50:
        *out = -0.95993108f;
        return 1;
    case 44: case 45: case 66: case 67:
    case 72: case 80: case 84: case 85:
        return 1;
    case 28: case 29: case 31:
        if (D_001A57F8[0] > 25.0f) {
            *out = -1.30899691f;
        }
        return 1;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_004E9370 */

/* localdecomp:start func_L01_004E93F8 */
extern u8 D_001A4BE0[];
f32 func_L01_004E93F8(s32 a0) {
    s32 n;
    s32 m;
    n = a0 < 32 ? a0 : 31;
    m = (*(G_4E5630 *)&D_001A4BE0).f26F0;
    if (m < n) {
        n = m;
    }
    return (*(G_4E5630 *)&D_001A4BE0).arr[((*(G_4E5630 *)&D_001A4BE0).f26EC - n + 31) % 32];
}
/* localdecomp:end func_L01_004E93F8 */

/* localdecomp:start func_L01_004E9450 */
extern void func_L01_00456C20_004E9450();
 
void func_L01_004E9450(void) {
    func_L01_00456C20_004E9450();
}
/* localdecomp:end func_L01_004E9450 */

/* localdecomp:start func_L01_004E9470 */
extern u8 D_001A4C60[];
extern S_4E56A8q D_L01_001E2A40;
extern f32 func_0038CF00(S_4E56A8vec *a, S_4E56A8vec *b);
extern f32 func_0038CF38(S_4E56A8vec *a, S_4E56A8vec *b);
extern f32 func_0038D160(f32 a, f32 b);
extern f32 func_0038DBA0(f32 a, f32 b);
extern s32 func_003C4B50(S_4E56A8m *m);
f32 func_L01_004E9470(S_4E56A8m *m, f32 a, f32 b, f32 c, f32 d, s32 *out) {
    S_4E56A8g *g;
    S_4E56A8vec p;
    f32 dist;
    f32 yaw;
    f32 lim;
    f32 pitch;
    f32 t;
    f32 res;

    *out = 0;
    p = (*(S_4E56A8vec *)&D_001A4C60);
    g = (S_4E56A8g *)((u8 *)&(*(S_4E56A8vec *)&D_001A4C60) - 0x80);
    if (g->x25C4 == 20) {
        p.z = g->x338;
    }
    dist = func_0038CF00(&p, &m->x10);
    if (b < dist) {
        *out = 1;
    }
    yaw = func_0038DBA0(func_0038D160(m->x10.x - p.x, m->x10.y - p.y), a);
    lim = yaw;
    pitch = func_0038DBA0(func_0038D160(func_0038CF38(&p, &m->x10), m->x10.z - p.z), 0.0f);
    if (g->x25C4 == 1 || g->x25C4 == 29) {
        t = func_0038DBA0(func_0038D160(m->x10.x - D_L01_001E2A40.x0.x, m->x10.y - D_L01_001E2A40.x0.y), D_L01_001E2A40.x18);
        pitch = func_0038DBA0(func_0038D160(func_0038CF38(&D_L01_001E2A40.x0, &m->x10), m->x10.z - D_L01_001E2A40.x0.z), -D_L01_001E2A40.x14);
        lim = pitch;
        yaw = t + pitch;
        if (pitch < t) {
            lim = t;
        }
    }
    if (0.0f < c && c < lim) {
        *out = 1;
    }
    if (0.0f < d && d < pitch) {
        *out = 1;
    }
    res = dist + yaw * dist;
    if (func_003C4B50(m) != 0) {
        res += b * 0.8f;
    } else if (m != 0 && m->x24 != 0 && m->x24->x46 == 22) {
        res += b * 0.8f;
    }
    return res;
}
/* localdecomp:end func_L01_004E9470 */

/* localdecomp:start func_L01_004E96E8 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 D_001A4C20[];
extern S_4E56A8q D_L01_001E2A40;
extern f32 func_0038CF00(S_4E56A8vec *a, S_4E56A8vec *b);
extern void func_0038D028(Vec4 *out, void *a, void *b);
extern f32 func_0038D160(f32 a, f32 b);
extern f32 func_0038DBA0(f32 a, f32 b);
extern f32 func_0038CED8(void *a0);
extern s32 func_003C4B50(S_4E56A8m *m);
/* target_search's score of one target in first person (func_L01_004E9470 is the third-person
 * one): the target's distance from the hero plus the distance times its yaw off the aim direction,
 * measured in the hero's frame (in the camera's when the hero is in state 1 or 29), with *out set
 * when it is beyond the range, the cone or the rise; 80% of the range is added when
 * func_003C4B50 accepts the target. */
f32 func_L01_004E96E8(S_4E56A8m *moby, Vec4 *forward, f32 range, f32 cone, f32 rise, s32 *out, void *camera_matrix) {
    Vec4 position, direction, facing, camera_direction;
    u8 *hero;
    void *hero_matrix;
    f32 distance, angle, facing_angle, yaw, pitch, limit, result;
    *out = 0;
    position.q = *(s128 *)D_001A4C60;
    hero = D_001A4C60 - 0x80;
    if (*(s32 *)(hero + 0x25C4) == 20 && *(f32 *)(hero + 0x338) > 0.0f) {
        position.q = *(s128 *)(hero + 0x2F0);
    }
    distance = func_0038CF00((S_4E56A8vec *)&position, &moby->x10);
    if (range < distance) *out = 1;
    vec_sub_ba(&direction, &moby->x10, &position);
    hero_matrix = D_001A4C20;
    func_0038D028(&direction, &direction, hero_matrix);
    facing.q = forward->q;
    func_0038D028(&facing, &facing, hero_matrix);
    angle = func_0038D160(direction.f[0], direction.f[1]);
    facing_angle = func_0038D160(facing.f[0], facing.f[1]);
    yaw = func_0038DBA0(angle, facing_angle);
    limit = yaw;
    pitch = func_0038D160(func_0038CED8(&direction), direction.f[2]);
    if (*(s32 *)((u8 *)hero_matrix + 0x2584) == 1 || *(s32 *)((u8 *)hero_matrix + 0x2584) == 29) {
        vec_sub_ab(&camera_direction, &moby->x10, &D_L01_001E2A40.x0);
        func_0038D028(&camera_direction, &camera_direction, camera_matrix);
        angle = func_0038D160(camera_direction.f[0], camera_direction.f[1]);
        pitch = func_0038D160(func_0038CED8(&camera_direction), camera_direction.f[2]);
        limit = pitch;
        yaw = angle + pitch;
        if (pitch < angle) limit = angle;
    }
    if (0.0f < cone && cone < limit) *out = 1;
    if (0.0f < rise && rise < pitch) *out = 1;
    result = distance + yaw * distance;
    if (func_003C4B50(moby)) result += range * 0.8f;
    return result;
}
/* localdecomp:end func_L01_004E96E8 */

/* localdecomp:start func_L01_004E9980 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_004E9980;
typedef struct { u8 pad[0x25F4]; u8 first_person; } Hero_004E9980;
extern u8 D_001A4BE0[];
extern u8 D_L01_001E2DC0[];
extern S_4E56A8m *D_L01_0021E860[];
extern void func_0038D5B0(void *a0, void *a1);
extern u8 *func_00382348(void *);
extern f32 func_L01_004E96E8(S_4E56A8m *moby, Vec4 *forward, f32 range, f32 cone, f32 rise, s32 *out, void *camera_matrix);
extern f32 func_L01_004E9470(S_4E56A8m *m, f32 a, f32 b, f32 c, f32 d, s32 *out);
extern void func_0038CF68(void *, s32, float);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
/* target_search: the best target in the target list (flag 0x1000) within range, cone and rise,
 * optionally of one class category only (5: lock-on, with a nonzero first word of target data)
 * and only when a ray from the hero reaches it. */
S_4E56A8m *func_L01_004E9980(void *aim, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 in_sight) {
    struct { s128 view[4]; s128 start; Vec_004E9980 end; s32 reject; } local;
    s32 i;
    S_4E56A8m *m;
    S_4E56A8m *best = 0;
    f32 score, best_score = 100000000.0f;

    if (((Hero_004E9980 *)D_001A4BE0)->first_person) {
        func_0038D5B0(local.view, D_L01_001E2DC0);
    }
    i = 0;
    while ((m = D_L01_0021E860[i]) != 0) {
        if (cls != -1 && m->x24->x46 != cls) goto next;
        if (cls == 5) {
            u8 *data = func_00382348(m);
            if (!data || *(f32 *)data == 0.0f) goto next;
        }
        if (*(u16 *)((u8 *)m + 0x34) & 0x1000) {
            if (((Hero_004E9980 *)D_001A4BE0)->first_person) {
                score = func_L01_004E96E8(m, aim, range, cone, rise, &local.reject, local.view);
            } else {
                score = func_L01_004E9470(m, yaw, range, cone, rise, &local.reject);
            }
            if (!local.reject && score < best_score) {
                if (in_sight) {
                    local.start = *(s128 *)(D_001A4BE0 + 0xE0);
                    func_0038CF68(&local.end, (s32)((u8 *)m + 0xE0), 1.0f);
                    vec_add_ab(&local.end, &local.end, (u8 *)m + 0x10);
                    if (func_003D3CB0(&local.start, &local.end, 2, 0, 0)) goto next;
                }
                best_score = score;
                best = m;
            }
        }
next:
        i++;
    }
    return best;
}
/* localdecomp:end func_L01_004E9980 */

/* localdecomp:start func_L01_004E9BB0 */
s32 func_L01_004E9BB0(s32 value) {
    switch (value) {
    case 1: return 0x60;
    case 2: return 0x5E;
    case 3: return 0x5C;
    default: return 0;
    }
}
/* localdecomp:end func_L01_004E9BB0 */

/* localdecomp:start func_L01_004E9C08 */
extern u8 D_001A4BE0[];
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern void func_L01_00439E10(u8 *, u8 *);
extern f32 func_L01_004396C0(u8 *);
typedef struct { u8 *m; s32 keep; f32 target; f32 out; } E_4E9C08;
void func_L01_004E9C08(E_4E9C08 *arr, s32 n) {
    s32 i = 0;
    u8 *h;
    E_4E9C08 *e;
    if (n > i) {
        h = D_001A4BE0;
        e = arr;
        do {
            u8 *m = e->m;
            if (m != 0 && *(s32 *)(m + 0x34) != 0) {
                if (func_003C4138((f32 *)(m + 8), 0.0f, 0.120000005f) == 0.0f) {
                    func_L01_00439D70(*(M004E9888 **)(h + 0x25C0), (s32 *)e);
                }
            }
            if (e->m != 0) {
                if (*(s32 *)(m + 0x34) == 0) {
                    func_003C4138((f32 *)(m + 8), e->target, 0.3f);
                }
                func_L01_00439E10(*(u8 **)(h + 0x25C0), m);
                e->out = func_L01_004396C0(m);
                if (e->keep == 0 && (*(u8 *)(m + 5) & 2)) {
                    *(s32 *)(m + 0x34) = 1;
                    *(s32 *)(m + 0x28) = 0;
                }
            }
            i++;
            e++;
        } while (i < n);
    }
}
/* localdecomp:end func_L01_004E9C08 */

LINKER_REMNANT("asm/levels", func_L01_004E9D38);

/* localdecomp:start func_L01_004E9D40 */
__asm__(".extern D_L01_001DBDA8, 4");
extern s32 D_L01_001DBDA8;
extern u8 D_001A4BE0[];
extern u8 D_L01_00253480[];
extern u8 *func_00382348(void *);
extern s32 func_L01_004E9BB0(s32);
extern s32 func_L01_004DFD60(void);
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern void func_L01_0043A250(u8 *, u8 *, s32, s32, s32, s32);
extern void func_L01_00439E10(u8 *, u8 *);
extern f32 func_003C4138(f32 *, f32, f32);

void func_L01_004E9D40(void)
{
    s32 enabled = 0;
    s32 id = 0;
    s32 mode;
    f32 opacity = 1.0f;
    u8 *data;
    u8 *overlay;

    if ((*(G_004E9D40 *)&D_001A4BE0).obj27FC) {
        data = func_00382348((*(G_004E9D40 *)&D_001A4BE0).obj27FC);
        if (data) {
            enabled = 1;
            id = 0x60;
            if (data[0x2C]) {
                id = func_L01_004E9BB0(data[0x2C]);
                if ((*(G_004E9D40 *)&D_001A4BE0).w25CC == 1) {
                    opacity = 0.7f;
                }
            }
        }
    }
    if ((*(G_004E9D40 *)&D_001A4BE0).h1FC) {
        enabled = 1;
        id = func_L01_004E9BB0((*(G_004E9D40 *)&D_001A4BE0).h287C);
    }
    if (func_L01_004DFD60()) {
        s32 anim = (*(G_004E9D40 *)&D_001A4BE0).res25C0[0x43];
        enabled = 1;
        if (anim == 0x4A || anim == 0x66 || anim == 0x4E) {
            if (!(*(G_004E9D40 *)&D_001A4BE0).wC0C) {
                enabled = 0;
            }
        }
        opacity = 0.8f;
        id = 0x62;
    }
    mode = func_L01_004E9238(0);
    if (mode == 0x2F || mode == 0x10 || mode == 0x11 || mode == 0x47 || mode == 0x77) {
        if ((*(G_004E9D40 *)&D_001A4BE0).b25E9) {
            enabled = 1;
            opacity = 0.8f;
            id = 0x5D;
        }
    }
    if (enabled) {
        if (!(*(G_004E9D40 *)&D_001A4BE0).overlayE80) {
            (*(G_004E9D40 *)&D_001A4BE0).overlayE80 = func_L01_00439CB8((*(G_004E9D40 *)&D_001A4BE0).res25C0, 0x18, D_L01_001DBDA8, 0x840);
            *(s32 *)((*(G_004E9D40 *)&D_001A4BE0).overlayE80 + 8) = 0;
        }
    } else {
        if (!(*(G_004E9D40 *)&D_001A4BE0).overlayE80) {
            return;
        }
        if (func_003C4138((f32 *)((*(G_004E9D40 *)&D_001A4BE0).overlayE80 + 8), 0.0f, 0.060000002f) == 0.0f) {
            func_L01_00439D70((M004E9888 *)(*(G_004E9D40 *)&D_001A4BE0).res25C0, (s32 *)&(*(G_004E9D40 *)&D_001A4BE0).overlayE80);
        }
    }
    overlay = (*(G_004E9D40 *)&D_001A4BE0).overlayE80;
    if (!overlay) {
        return;
    }
    if (!enabled) {
        return;
    }
    func_003C4138((f32 *)(overlay + 8), opacity, 0.060000002f);
    *(u8 **)((*(G_004E9D40 *)&D_001A4BE0).overlayE80 + 0x38) = D_L01_00253480;
    *(u8 **)((*(G_004E9D40 *)&D_001A4BE0).overlayE80 + 0x3C) = D_L01_00253480 + 0x600;
    if ((*(G_004E9D40 *)&D_001A4BE0).overlayE80[0x23] != id) {
        func_L01_0043A250((*(G_004E9D40 *)&D_001A4BE0).res25C0, (*(G_004E9D40 *)&D_001A4BE0).overlayE80, id, 0, 10, 1);
    }
    func_L01_00439E10((*(G_004E9D40 *)&D_001A4BE0).res25C0, (*(G_004E9D40 *)&D_001A4BE0).overlayE80);
}
/* localdecomp:end func_L01_004E9D40 */

/* localdecomp:start func_L01_004E9FB0 */
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern u8 D_001A4BE0[];
extern u8 D_L01_001FDBD0[];
extern u8 *D_L01_001FD180[];
extern u8 D_L01_002F4540[];
extern u8 D_L01_00254080[];
extern u8 D_L01_00257080[];
extern f32 func_003C4138(f32 *, f32, f32);
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern void func_L01_00439E10(u8 *, u8 *);
extern s32 func_L01_004E9358(u8 *, s32);
extern s32 func_L01_004E9370(s32, f32 *);
extern u32 func_L01_004DFE80(s32);
typedef struct {
    u8 pad0[6]; u8 flags[2]; f32 opacity; u8 padC[12]; u8 *icon; u8 pad1C[4];
    u8 ids[2]; u8 modes[2]; f32 progress, scale, speed; s16 transition; u8 active, fading;
    s32 destroy; u8 *buffers[2];
} Slot_4E9FB0;
typedef struct { u8 pad0[0x40]; u8 ids[2], modes[2]; f32 progress; } Player_4E9FB0;
typedef struct {
    u8 pad0[0xC0C]; s32 fC0C; u8 padC10[0xE70 - 0xC10];
    Slot_4E9FB0 *slots[2]; s32 fE78; u8 padE7C[8]; s32 fE84;
    u8 padE88[0x25C0 - 0xE88]; Player_4E9FB0 *f25C0;
    u8 pad25C4[0x25EC - 0x25C4]; u8 f25EC; u8 pad25ED[3]; u8 f25F0;
} State_4E9FB0;
typedef struct {
    u8 pad0[0x5E4]; f32 f5e4; u8 pad5e8[0x624 - 0x5E8]; f32 f624, f628;
    u8 pad62c[0x694 - 0x62C]; f32 f694; u8 pad698[0x6D4 - 0x698]; f32 f6d4, f6d8;
} Springs_4E9FB0;

void func_L01_004E9FB0(void)
{
    s32 i, j, enabled, different, active; struct { s16 v; } transition; f32 amount;
    Slot_4E9FB0 *p;
    for (i = 0; i < 2; i++) {
        State_4E9FB0 *g = (State_4E9FB0 *)D_001A4BE0;
        Slot_4E9FB0 *t0 = ((State_4E9FB0 *)D_001A4BE0)->slots[i];
        if (t0 && t0->destroy) {
            if (func_003C4138(&t0->opacity, 0.0f, 0.120000005f) == 0.0f)
                func_L01_00439D70((M004E9888 *)g->f25C0, (s32 *)&((State_4E9FB0 *)D_001A4BE0)->slots[i]);
        } else {
            enabled = 0;
            if (g->f25EC && (i == 0 || g->f25EC == 2)) enabled = 1;
            { State_4E9FB0 *k = (State_4E9FB0 *)D_001A4BE0;
            if (k->f25F0) {
                enabled = 0;
                if (((State_4E9FB0 *)D_001A4BE0)->slots[i]) ((State_4E9FB0 *)D_001A4BE0)->slots[i]->destroy = 1;
            } }
            if (enabled) {
                State_4E9FB0 *h = (State_4E9FB0 *)D_001A4BE0;
                if (!((State_4E9FB0 *)D_001A4BE0)->slots[i]) {
                    ((State_4E9FB0 *)D_001A4BE0)->slots[i] = (Slot_4E9FB0 *)func_L01_00439CB8(h->f25C0, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
                    ((State_4E9FB0 *)D_001A4BE0)->slots[i]->opacity = 0.0f;
                    ((State_4E9FB0 *)D_001A4BE0)->slots[i]->icon = D_L01_001FD180[D_L01_001FDBD0[i + 1]];
                }
            } else {
                State_4E9FB0 *h = (State_4E9FB0 *)D_001A4BE0;
                if (!((State_4E9FB0 *)D_001A4BE0)->slots[i]) continue;
                if (func_003C4138(&((State_4E9FB0 *)D_001A4BE0)->slots[i]->opacity, 0.0f, 0.18f) == 0.0f)
                    func_L01_00439D70((M004E9888 *)h->f25C0, (s32 *)&((State_4E9FB0 *)D_001A4BE0)->slots[i]);
            }
        }
        {
        State_4E9FB0 *h = (State_4E9FB0 *)D_001A4BE0;
        p = ((State_4E9FB0 *)D_001A4BE0)->slots[i]; if (!p) continue;
        different = h->f25C0->modes[0] != h->f25C0->modes[1];
        if (h->fE78 && !h->fE84)
            func_003C4138(&p->opacity, 0.0f, 0.18f);
        else if (!p->destroy) func_003C4138(&p->opacity, 1.0f, 0.3f);
        transition.v = 0;
        if (different && ((State_4E9FB0 *)D_001A4BE0)->fC0C &&
            func_L01_004DFE80(p->modes[1]) != func_L01_004DFE80(((State_4E9FB0 *)D_001A4BE0)->f25C0->modes[1]))
            transition.v = p->modes[0] != p->modes[1];
        p->transition = transition.v;
        active = func_L01_004E9370(g->f25C0->modes[1], &amount);
        if (active || p->active) {
            if (amount != 0.0f) {
                ((Springs_4E9FB0 *)D_L01_002F4540)->f6d4 = 0.072000004f; ((Springs_4E9FB0 *)D_L01_002F4540)->f6d8 = 0.43200004f;
                ((Springs_4E9FB0 *)D_L01_002F4540)->f694 = amount; ((Springs_4E9FB0 *)D_L01_002F4540)->f5e4 = amount;
                ((Springs_4E9FB0 *)D_L01_002F4540)->f624 = 0.072000004f; ((Springs_4E9FB0 *)D_L01_002F4540)->f628 = 0.43200004f;
            }
            if (active && (!p->active || p->modes[1])) {
                if (p->modes[0] == p->modes[1] || p->progress > 0.5f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; }
                { u8 v = 1; p->active = v; p->speed = 0.083333336f; p->progress = 0.0f; v = 0; p->modes[1] = v; p->ids[1] = 0; p->scale = 1.0f; p->fading = 0; }
            }
            if (!active) {
                if (!p->fading) {
                    p->modes[1] = func_L01_004E9358((u8 *)g->f25C0, g->f25C0->modes[1]);
                    p->fading = 1; p->ids[1] = 0; p->progress = 0; p->scale = 0;
                } else {
                    p->progress += 0.120000005f; if (p->progress > 1.0f) p->progress = 1.0f;
                    if (p->progress == 1.0f) p->active = 0;
                }
            } else p->scale = 1.0f;
            { s32 k;
            for (k = 0; k < 2; k++) {
                if (p->modes[k] < 23) { p->flags[k] = 1; p->buffers[k] = D_L01_00257080 + (i * 2 + k) * 0x400; }
                else { p->flags[k] = 0; p->buffers[k] = D_L01_00254080 + (i * 2 + k) * 0x600; }
            }
            }
            func_L01_00439E10((u8 *)g->f25C0, (u8 *)p);
        } else {
            if (!p->transition) for (j = 0; j < 2; j++) {
                if (different && j != 1) continue;
                p->modes[j] = func_L01_004E9358((u8 *)((State_4E9FB0 *)D_001A4BE0)->f25C0, ((State_4E9FB0 *)D_001A4BE0)->f25C0->modes[j]);
            }
            if (p->transition) {
                p->progress += 0.18f;
                if (p->progress >= 1.0f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; p->transition = 0; }
            } else {
                if (!different) {
                    p->ids[0] = g->f25C0->ids[0];
                    p->ids[1] = g->f25C0->ids[1];
                    p->progress = g->f25C0->progress;
                } else {
                    p->ids[1] = g->f25C0->ids[1];
                    p->progress = g->f25C0->progress;
                }
            }
            { s32 l;
            for (l = 0; l < 2; l++) {
                if (p->modes[l] < 23) { p->flags[l] = 1; p->buffers[l] = D_L01_00257080 + (i * 2 + l) * 0x400; }
                else { p->flags[l] = 0; p->buffers[l] = D_L01_00254080 + (i * 2 + l) * 0x600; }
            }
            }
            func_L01_00439E10((u8 *)g->f25C0, (u8 *)p);
        }
        }
    }
}
/* localdecomp:end func_L01_004E9FB0 */

/* localdecomp:start func_L01_004EA638 */
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5600[];
extern Buf_004EA7D8 D_L01_00255880[];
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern s32 func_L01_004E9238();
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_0043A1E8(void *, u8 *, s32, s32, s32, s32);

void func_L01_004EA638(s32 arg0, s32 arg1) {
    s32 id, i;

    if (((S_004EA638 *)D_001A4BE0)->disabled || !((S_004EA638 *)D_001A4BE0)->enabled ||
        !((S_004EA638 *)D_001A4BE0)->active || arg0 || !arg1)
        return;

    id = ((Def_004EA7D8 *)((u8 *)D_L01_002C5600 + D_001425C0[func_L01_004E9238(0)] * 0xF0))->held;
    if (id == -1)
        return;

    for (i = 0; i < 2; i++) {
        u8 *object;

        if (((S_004EA638 *)D_001A4BE0)->objects[i])
            continue;
        if (i == 1 && ((S_004EA638 *)D_001A4BE0)->mode != 2)
            break;

        object = func_L01_00439CB8(((S_004EA638 *)D_001A4BE0)->resource, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
        ((S_004EA638 *)D_001A4BE0)->objects[i] = object;
        if (object) {
            ((S_004EA638 *)D_001A4BE0)->pending = 0;
            *(s32 *)(object + 8) = 0;
            *(u8 **)(object + 0x38) = D_L01_00255880[i].first;
            *(u8 **)(object + 0x3C) = D_L01_00255880[i].second;
            func_L01_0043A1E8(((S_004EA638 *)D_001A4BE0)->resource, object, id, 0, 12, 1);
            *(f32 *)(object + 0x28) = 1.0f;
        }
    }
}
/* localdecomp:end func_L01_004EA638 */

/* localdecomp:start func_L01_004EA7D8 */
/* fabs is the game's fabs_asm (include/vu0.h) at every site of this file. */
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5600[];
extern u8 D_001439F4[];
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern Buf_004EA7D8 D_L01_00255880[];

extern void func_L01_004E67C0(void);
extern s32 func_00382498();
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_0043A1E8(void *, u8 *, s32, s32, s32, s32);

void func_L01_004EA7D8(s32 item)
{
    s32 duration, primary, held, blendDuration, i;
    Slot_004EA7D8 *slot;
    Def_004EA7D8 *def;

    if (item == -1)
        item = func_L01_004E9238(0);
    if (item == -1 || item == 0)
        return;
    ((Anim_004EA7D8 *)D_001A4BE0)->item = item;
    def = &D_L01_002C5600[D_001425C0[item]];
    primary = def->primary;
    held = def->held;
    if (((Anim_004EA7D8 *)D_001A4BE0)->controlMode == 12)
        held = def->alternate;
    ((Anim_004EA7D8 *)D_001A4BE0)->active = 1;
    { s32 flags = def->flags; ((Anim_004EA7D8 *)D_001A4BE0)->flags = flags; }
    duration = -1;
    if (D_L01_002C5600[D_001425C0[item]].category == 0)
        duration = 9;
    else if (primary == 0x31 || item == 0x12 || item == 0x27)
        duration = 2;
    else if (item == 0x2F)
        duration = 4;
    blendDuration = duration;
    if (blendDuration < 0)
        blendDuration = 9;
    func_L01_004E67C0();
    { s32 t = func_00382498(75, 100); ((Anim_004EA7D8 *)D_001A4BE0)->idleTimer = t; }
    if (((Anim_004EA7D8 *)D_001A4BE0)->controlMode == 0 && ((Anim_004EA7D8 *)D_001A4BE0)->suppressed == 0) {
        if (D_001439F4[0] != 1 || fabs_asm(((Anim_004EA7D8 *)D_001A4BE0)->stick) < 0.17453292f) {
            ((Anim_004EA7D8 *)D_001A4BE0)->animation = primary;
            func_L01_0050FB40(primary, 0, (f32)duration);
            return;
        }
    }
    if (held == -1)
        return;
    for (i = 0; i < 2 && (i != 1 || ((Anim_004EA7D8 *)D_001A4BE0)->dual == 2); i++) {
        if (((Anim_004EA7D8 *)D_001A4BE0)->slots[i])
            func_L01_00439D70((M004E9888 *)((Anim_004EA7D8 *)D_001A4BE0)->moby, &((Anim_004EA7D8 *)D_001A4BE0)->slots[i]);
        slot = (Slot_004EA7D8 *)func_L01_00439CB8((void *)((Anim_004EA7D8 *)D_001A4BE0)->moby, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
        ((Anim_004EA7D8 *)D_001A4BE0)->slots[i] = (s32)slot;
        if (slot) {
            ((Anim_004EA7D8 *)D_001A4BE0)->animation = held;
            ((Anim_004EA7D8 *)D_001A4BE0)->cancel = 0;
            slot->weight = 1.0f;
            slot->first = D_L01_00255880[i].first;
            slot->second = D_L01_00255880[i].second;
            func_L01_0043A1E8((void *)((Anim_004EA7D8 *)D_001A4BE0)->moby, (u8 *)slot, ((Anim_004EA7D8 *)D_001A4BE0)->animation, 0, blendDuration, 1);
        }
    }
}
/* localdecomp:end func_L01_004EA7D8 */

/* localdecomp:start func_L01_004EAA80 */
extern u8 D_001A4BE0[];
extern s32 func_L01_004DFDB0(s32);
extern void func_L01_0050FB40(s32, s32, f32);

void func_L01_004EAA80(void)
{
    u8 *g = D_001A4BE0;
    u8 *h;

    if (g[9705] == 0) {
        return;
    }
    if (*(s32 *)(g + 3704) != 0) {
        *(s32 *)(g + 3716) = 1;
    } else if (*(s32 *)(g + 9668) == 0 && (*(u8 **)(g + 9664))[67] == *(s32 *)(g + 10288)) {
        func_L01_0050FB40(func_L01_004DFDB0(0), 0, -2.0f);
    }
    h = D_001A4BE0;
    h[9705] = 0;
    h[9707] = 0;
}
/* localdecomp:end func_L01_004EAA80 */

/* localdecomp:start func_L01_004EAB10 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x8];
    u128_t rot;
    u8 padA0[0x5EC - 0xA0];
    f32 yaw;
    f32 pitch;
    u8 pad5F4[0x640 - 0x5F4];
    f32 target_yaw;
    u8 pad644[0x4];
    u8 *target;
    u8 pad64C[0x6C0 - 0x64C];
    u128_t gun_matrix[3];
    u128_t gun_pos;
    u128_t gun_rot;
    u8 pad710[0xE78 - 0x710];
    u8 *hands[2];
    u8 padE80[0x4];
    s32 holster;
    u8 padE88[0x1434 - 0xE88];
    s16 lock;
    u8 pad1436[0x16B0 - 0x1436];
    s32 camera_mode;
    u8 pad16B4[0x25C0 - 0x16B4];
    void *moby;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 mode;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 active;
    u8 pad25EA[0x1];
    u8 flags;
    u8 pad25EC[0x25F4 - 0x25EC];
    u8 first_person;
    u8 pad25F5[0x2830 - 0x25F5];
    s32 anim;
    s32 item;
} H_004EAB10;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5600[];
extern Buf_004EA7D8 D_L01_00255880[];
extern u8 D_L01_002F4540[];
extern s32 func_L01_005119E0(s32);
extern void func_L01_004EAA80(void);
extern s32 func_L01_004E9238();
extern void func_L01_0043A1E8(void *, u8 *, s32, s32, s32, s32);
extern void func_L01_00439E10(u8 *, u8 *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
/* hero_gun_update: runs the two arm layers of the firing animation (fading in at 0.24 a frame,
 * out at 0.084, or 0.3 when cut), stops firing when the held gun is done, and sets the fire
 * direction (gun_matrix, gun_rot) from the hero's matrix and angles: toward the target in mode 15,
 * else with the yaw turned by the camera's unless in first person. */
void func_L01_004EAB10(void) {
    u128_t matrix[3];
    Vec4 v;
    H_004EAB10 *hero;
    s32 i;
    f32 angle;

    if (((H_004EAB10 *)D_001A4BE0)->active && ((H_004EAB10 *)D_001A4BE0)->flags && !func_L01_005119E0(-1)) {
        func_L01_004EAA80();
    }
    for (i = 0; i < 2; i++) {
        s32 item;
        if (!((H_004EAB10 *)D_001A4BE0)->hands[i]) continue;
        *(u8 **)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 0x38) = D_L01_00255880[i].first;
        *(u8 **)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 0x3C) = D_L01_00255880[i].second;
        item = func_L01_004E9238(0);
        if (item == ((H_004EAB10 *)D_001A4BE0)->item) {
            Def_004EA7D8 *def = &D_L01_002C5600[D_001425C0[item]];
            s32 anim = def->held;
            if (((H_004EAB10 *)D_001A4BE0)->mode == 12) anim = def->alternate;
            if (anim != -1 && ((H_004EAB10 *)D_001A4BE0)->hands[i][0x23] != anim) {
                ((H_004EAB10 *)D_001A4BE0)->anim = anim;
                func_L01_0043A1E8(((H_004EAB10 *)D_001A4BE0)->moby, ((H_004EAB10 *)D_001A4BE0)->hands[i], anim, 0, 7, 1);
            }
        }
        func_L01_00439E10((u8 *)((H_004EAB10 *)D_001A4BE0)->moby, ((H_004EAB10 *)D_001A4BE0)->hands[i]);
        if (((H_004EAB10 *)D_001A4BE0)->holster) {
            if (((H_004EAB10 *)D_001A4BE0)->holster == 2) {
                func_003C4138((f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8), 0.0f, 0.3f);
            } else {
                func_003C4138((f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8), 0.0f, 0.084000006f);
            }
            if (*(f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8) == 0.0f) {
                func_L01_00439D70((M004E9888 *)((H_004EAB10 *)D_001A4BE0)->moby, (s32 *)&((H_004EAB10 *)D_001A4BE0)->hands[i]);
                return;
            }
        } else {
            func_003C4138((f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8), 1.0f, 0.24000001f);
            if ((((H_004EAB10 *)D_001A4BE0)->hands[i][5] & 2) && !((H_004EAB10 *)D_001A4BE0)->flags) {
                ((H_004EAB10 *)D_001A4BE0)->holster = 1;
                *(s32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 0x28) = 0;
                ((H_004EAB10 *)D_001A4BE0)->active = 0;
                return;
            }
        }
    }
    hero = (H_004EAB10 *)D_001A4BE0;
    if (hero->mode == 15) {
        u8 *target = hero->target;
        u128_t *m;
        if (target) {
            f32 x = hero->x;
            f32 y = hero->y;
            hero->gun_rot = hero->rot;
            ((f32 *)&hero->gun_rot)[2] = func_0038D160(*(f32 *)(target + 0x10) - x, *(f32 *)(target + 0x14) - y);
            ((f32 *)&hero->gun_rot)[1] = -hero->pitch;
        } else {
            hero->gun_rot = hero->rot;
            ((f32 *)&hero->gun_rot)[2] = func_0038DAB8(hero->yaw, hero->target_yaw);
            ((f32 *)&hero->gun_rot)[1] = -hero->pitch;
        }
        m = ((H_004EAB10 *)D_001A4BE0)->gun_matrix;
        func_0038D308(m, m + 4);
        qzero(m + 3);
        *(f32 *)(m + 3) = 1.0f;
        func_0038D000(m + 3, m + 3, m);
        return;
    }
    angle = 0.0f;
    if (hero->lock == 0 && (hero->camera_mode != 1 || !func_L01_004606E8(40, 2, 0, 0))) {
        u8 *camera = D_L01_002F4540;
        f32 yaw = *(f32 *)(camera + 0xF8);
        angle = func_0038DAB8(*(f32 *)(camera + 0x1A8), yaw);
    }
    qzero(&v);
    v.f[2] = angle;
    func_0038D308(matrix, &v);
    {
        u128_t *m = ((H_004EAB10 *)D_001A4BE0)->gun_matrix;
        u8 *moby;
        func_0038D5F0(m, m, matrix);
        moby = ((H_004EAB10 *)D_001A4BE0)->moby;
        m[0] = *(u128_t *)(moby + 0xC0);
        m[1] = *(u128_t *)(moby + 0xD0);
        m[2] = *(u128_t *)(moby + 0xE0);
        qzero(&((H_004EAB10 *)D_001A4BE0)->gun_pos);
        *(f32 *)&((H_004EAB10 *)D_001A4BE0)->gun_pos = 1.0f;
        func_0038D000(&((H_004EAB10 *)D_001A4BE0)->gun_pos, &((H_004EAB10 *)D_001A4BE0)->gun_pos, ((H_004EAB10 *)D_001A4BE0)->gun_matrix);
        ((H_004EAB10 *)D_001A4BE0)->gun_rot = ((H_004EAB10 *)D_001A4BE0)->rot;
        if (!((H_004EAB10 *)D_001A4BE0)->first_person) {
            ((f32 *)&((H_004EAB10 *)D_001A4BE0)->gun_rot)[2] = func_0038DAB8(((f32 *)&((H_004EAB10 *)D_001A4BE0)->gun_rot)[2], angle);
        }
    }
}
/* localdecomp:end func_L01_004EAB10 */

/* localdecomp:start func_L01_004EAEE8 */
extern void func_L01_004E9FB0(void);
extern void func_L01_004EAB10();
extern void func_L01_004E9D40();
void func_L01_004EAEE8(void) {
    func_L01_004E9FB0();
    func_L01_004EAB10();
    func_L01_004E9D40();
}
/* localdecomp:end func_L01_004EAEE8 */

/* localdecomp:start func_L01_004EAF18 */
typedef int s64_4EAF18 __attribute__((mode(DI)));

typedef struct {
    u8 pad0[0x234];
    s32 giant_clank;
    u8 pad238[0x1200 - 0x238];
    u8 *hand_moby;
    u8 pad1204[0x1210 - 0x1204];
    s32 fire_button;
    s32 w1214;
    u8 b1218;
    u8 pad1219[0x1224 - 0x1219];
    s32 hand_state;
    s32 held_item;
    u8 pad122C[0x1250 - 0x122C];
    u8 *p1250;
    u8 *p1254;
    u8 pad1258[0x1274 - 0x1258];
    s32 w1274;
    s32 w1278;
    u8 pad127C[0x12A0 - 0x127C];
    u8 *p12A0;
    u8 pad12A4[0x12C4 - 0x12A4];
    s32 w12C4;
    s32 w12C8;
    u8 pad12CC[0x12F0 - 0x12CC];
    u8 *back_pack;
    u8 *back_clank;
    u8 pad12F8[0x1314 - 0x12F8];
    s32 back_state;
    s32 back_item;
    u8 pad131C[0x1340 - 0x131C];
    u8 *p1340;
    u8 *p1344;
    u8 *p1348;
    u8 pad134C[0x1364 - 0x134C];
    s32 w1364;
    s32 w1368;
    u8 pad136C[0x1390 - 0x136C];
    u8 *p1390;
    u8 pad1394[0x13B4 - 0x1394];
    s32 w13B4;
    s32 w13B8;
    u8 pad13BC[0x25C0 - 0x13BC];
    u8 *hero_moby;
    u8 pad25C4[0x25EC - 0x25C4];
    u8 hold_type;
    u8 pad25ED[0x25F8 - 0x25ED];
    s32 w25F8;
    u8 pad25FC[0x2614 - 0x25FC];
    s32 w2614;
    u8 pad2618[0x2620 - 0x2618];
    s32 w2620;
    u8 pad2624[0x2884 - 0x2624];
    s16 h2884;
} H_4EAF18;

typedef struct {
    u8 pad0[0x24];
    u8 *cls;
    u8 pad28[0x31 - 0x28];
    u8 drawn;
    u16 draw_dist;
    u16 mode;
    u8 pad36[0x38 - 0x36];
    s64_4EAF18 d38;
    u8 pad40[0x63 - 0x40];
    u8 b63;
    u8 *update;
    u8 pad68[0x7E - 0x68];
    u8 armor_tint;
} M_4EAF18;

typedef struct {
    u8 pad0[6];
    u8 metal;
} C_4EAF18;

typedef struct {
    u8 pad0[0x10];
    s32 class_a;
    s32 class_b;
    u8 hold;
    u8 pad19[0x8A - 0x19];
    u16 max_ammo;
    u8 padEnd[0xF0 - 0x8C];
} R_4EAF18;

typedef struct {
    u8 pad0[0x30];
    u8 b30;
    u8 b31;
    u8 pad32[0x40 - 0x32];
    s16 h40;
    u8 pad42[0x4C - 0x42];
    s16 h4C;
    u8 pad4E[0x78 - 0x4E];
    s32 w78;
} P_4EAF18;

extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern s32 D_001D4C40[2];
extern s32 D_001D4C48[2];
extern u8 D_00142660[];
extern u8 D_00142CA5[];
extern u8 D_00142CBA[];
extern u8 D_00142CBE[];
extern u8 D_00142CC0[];
typedef struct {
    u8 pad0[0x4590];
    struct {
        s32 cls;
        u8 pad4[0x10];
    } e[48];
} Z_4EAF18;
extern Z_4EAF18 D_00160C40[];
typedef struct {
    u8 pad0[0xA0];
    s16 h_a0;
    u8 padA2[0xB0 - 0xA2];
} Q_4EAF18;
extern Q_4EAF18 D_001A6A10[];
extern u8 D_L01_001FDBD0[];
extern u8 *D_L01_001FD180[];
extern s32 D_L01_001DF948;
extern s32 D_L01_001DFB40;
extern Def_004EA7D8 D_L01_002C5600[];
extern void *func_003C24B0(s32, s32);
extern void func_003C2880(S_4E8698o *a0);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_0042D110(s32);
extern void func_L01_002FC8A8(s32);
extern s32 func_00381CB0(void);

/* hero_spawn_item_mobys: spawns the mobys of the hand item, the back pack and Clank, the suit,
 * the boots and the four extra slots (open-rac-engine: hero_spawn_item_mobys). The globals
 * D_001D4C40..4C4C are the equipped gun, boots, suit and back slots; declared as two
 * 2-word arrays so gcc keeps their stores out of delay slots, as retail does. */
void func_L01_004EAF18(void)
{
    s32 g, item, back, flag17, i, cls;
    M_4EAF18 *m1, *m2, *m3, *m4, *m5, *m6, *m7, *m8, *m9, *m10;

    if (((H_4EAF18 *)D_001A4BE0)->hand_moby == 0 && D_L01_001DF948 > ((H_4EAF18 *)D_001A4BE0)->w1214) {
        if (((H_4EAF18 *)D_001A4BE0)->w25F8 == 0 || ((H_4EAF18 *)D_001A4BE0)->w25F8 == ((H_4EAF18 *)D_001A4BE0)->w2614) {
            item = ((H_4EAF18 *)D_001A4BE0)->w2614;
            if (item == 0) {
                if (((P_4EAF18 *)D_00142660)->b30 != 0 || (g = D_001D4C40[0]) == 0) {
                    item = 9;
                } else {
                    item = g;
                }
            }
            cls = ((R_4EAF18 *)D_L01_002C5600)[D_001425C0[item]].class_a;
            if (!(D_L01_001FDBD0[cls] != 0xFF && D_L01_001FD180[D_L01_001FDBD0[cls]] != 0)) {
                for (i = 0; i < 48; i++) {
                    if (D_00160C40[0].e[i].cls == cls) {
                        break;
                    }
                }
                if (i == 48) {
                    ((H_4EAF18 *)D_001A4BE0)->w2614 = 0;
                    ((P_4EAF18 *)D_00142660)->b30 = 1;
                    item = 9;
                    D_001D4C40[0] = 0;
                }
            }
            func_L01_0042D110(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[item]].class_a);
            for (i = 0; i < 3; i++) {
                func_0038CB78(&D_001A6A10[i], 0, 0xB0);
                D_001A6A10[i].h_a0 = -1;
            }
            ((H_4EAF18 *)D_001A4BE0)->held_item = item;
            m1 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[item]].class_a, 0x80);
            if (m1 != 0) {
                m1->draw_dist = 0x20;
                m1->drawn = 1;
                m1->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
                if (m1->cls != 0 && ((C_4EAF18 *)m1->cls)->metal != 0) {
                    m1->b63 = 0x10;
                }
                ((H_4EAF18 *)D_001A4BE0)->hand_moby = (u8 *)m1;
                ((H_4EAF18 *)D_001A4BE0)->b1218 = 0;
                ((H_4EAF18 *)D_001A4BE0)->hand_state = 2;
                if (((R_4EAF18 *)D_L01_002C5600)[D_001425C0[item]].max_ammo != 0 && D_001427F0[item] == 0) {
                    ((H_4EAF18 *)D_001A4BE0)->b1218 = 0xFF;
                }
                if (item == 9) {
                    ((H_4EAF18 *)D_001A4BE0)->fire_button = 0x80;
                    ((H_4EAF18 *)D_001A4BE0)->hand_state = 2;
                    func_003C3A10((u8 *)m1, 1, 0, 1);
                } else {
                    ((H_4EAF18 *)D_001A4BE0)->fire_button = 0x20;
                }
                ((H_4EAF18 *)D_001A4BE0)->hold_type = ((R_4EAF18 *)D_L01_002C5600)[D_001425C0[((H_4EAF18 *)D_001A4BE0)->held_item]].hold;
            }
        }
    }

    if (((H_4EAF18 *)D_001A4BE0)->back_pack == 0) {
        back = ((H_4EAF18 *)D_001A4BE0)->w2620;
        if (back == 0) {
            back = D_001D4C48[1];
            if (back == 0 || back == 4) {
                back = ((P_4EAF18 *)D_00142660)->b31 ? 3 : 2;
                if (back != 0) {
                    D_001D4C48[1] = back;
                }
            }
        }
        ((H_4EAF18 *)D_001A4BE0)->back_item = back;
        m2 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[back]].class_a, 0x80);
        if (m2 != 0) {
            m2->draw_dist = 0x20;
            m2->drawn = 1;
            m2->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            if (m2->cls != 0 && ((C_4EAF18 *)m2->cls)->metal != 0) {
                m2->b63 = 0x10;
            }
            ((H_4EAF18 *)D_001A4BE0)->back_state = 2;
            ((H_4EAF18 *)D_001A4BE0)->back_pack = (u8 *)m2;
            if (((H_4EAF18 *)D_001A4BE0)->h2884 != 0) {
                m2->mode |= 0x41;
            }
            if (((H_4EAF18 *)D_001A4BE0)->h2884 == 0 && ((H_4EAF18 *)D_001A4BE0)->back_item == 3) {
                func_L01_002FC8A8(0);
                func_L01_002FC8A8(1);
            }
        }
    }

    if (((H_4EAF18 *)D_001A4BE0)->back_clank == 0) {
        m3 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[1]].class_a, 0x80);
        if (m3 != 0) {
            m3->draw_dist = 0x20;
            m3->drawn = 1;
            m3->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            if (m3->cls != 0 && ((C_4EAF18 *)m3->cls)->metal != 0) {
                m3->b63 = 0x10;
            }
            ((H_4EAF18 *)D_001A4BE0)->back_state = 2;
            ((H_4EAF18 *)D_001A4BE0)->back_clank = (u8 *)m3;
            if (((H_4EAF18 *)D_001A4BE0)->h2884 != 0) {
                m3->mode |= 0x41;
            }
        }
    }

    flag17 = (((P_4EAF18 *)D_00142660)->h40 == 4) || (func_00381CB0() > 0) || (((H_4EAF18 *)D_001A4BE0)->giant_clank != 0);
    if (((H_4EAF18 *)D_001A4BE0)->p12A0 != 0 && flag17) {
        func_003C2880((S_4E8698o *)((H_4EAF18 *)D_001A4BE0)->p12A0);
        ((H_4EAF18 *)D_001A4BE0)->p12A0 = 0;
    }
    if (((H_4EAF18 *)D_001A4BE0)->p12A0 == 0 && !flag17) {
        s32 suit = D_001D4C48[0];
        if (suit == 0) {
            suit = 0x17;
        }
        ((H_4EAF18 *)D_001A4BE0)->w12C8 = suit;
        m4 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[suit]].class_a, 0x80);
        if (m4 != 0) {
            m4->draw_dist = 0x20;
            m4->drawn = 1;
            m4->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            m4->mode |= 2;
            m4->update = 0;
            if (m4->cls != 0 && ((C_4EAF18 *)m4->cls)->metal != 0) {
                m4->b63 = 0x10;
            }
            m4->mode |= 0x800;
            ((H_4EAF18 *)D_001A4BE0)->w12C4 = 2;
            ((H_4EAF18 *)D_001A4BE0)->p12A0 = (u8 *)m4;
            m4->armor_tint &= 0x8F;
            if ((u32)(((P_4EAF18 *)D_00142660)->w78 - 1) < 3) {
                m4->armor_tint = (m4->armor_tint & 0x8F) | ((((P_4EAF18 *)D_00142660)->w78 << 4) | -0x80);
            }
        }
    }

    flag17 = (((P_4EAF18 *)D_00142660)->h40 == 4) || (func_00381CB0() > 0);
    if (flag17) {
        if (((H_4EAF18 *)D_001A4BE0)->p1250 != 0) {
            func_003C2880((S_4E8698o *)((H_4EAF18 *)D_001A4BE0)->p1250);
            ((H_4EAF18 *)D_001A4BE0)->p1250 = 0;
        }
        if (((H_4EAF18 *)D_001A4BE0)->p1254 != 0) {
            func_003C2880((S_4E8698o *)((H_4EAF18 *)D_001A4BE0)->p1254);
            ((H_4EAF18 *)D_001A4BE0)->p1254 = 0;
        }
    }
    if (((H_4EAF18 *)D_001A4BE0)->p1250 == 0 && !flag17) {
        if (D_L01_001DFB40 < 3) {
            ((H_4EAF18 *)D_001A4BE0)->w1278 = ((P_4EAF18 *)D_00142660)->h4C;
            D_001D4C40[1] = ((P_4EAF18 *)D_00142660)->h4C;
        } else {
            ((H_4EAF18 *)D_001A4BE0)->w1278 = D_001D4C40[1];
        }
        if (((H_4EAF18 *)D_001A4BE0)->w1278 != 0) {
            m5 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[((H_4EAF18 *)D_001A4BE0)->w1278]].class_a, 0x80);
            if (m5 != 0) {
                m5->draw_dist = 0x20;
                m5->drawn = 1;
                m5->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
                m5->update = 0;
                if (m5->cls != 0 && ((C_4EAF18 *)m5->cls)->metal != 0) {
                    m5->b63 = 0x10;
                }
                ((H_4EAF18 *)D_001A4BE0)->p1250 = (u8 *)m5;
                ((H_4EAF18 *)D_001A4BE0)->w1274 = 2;
            }
            m6 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[((H_4EAF18 *)D_001A4BE0)->w1278]].class_b, 0x80);
            if (m6 != 0) {
                m6->draw_dist = 0x20;
                m6->drawn = 1;
                m6->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
                m6->update = 0;
                if (m6->cls != 0 && ((C_4EAF18 *)m6->cls)->metal != 0) {
                    m6->b63 = 0x10;
                }
                ((H_4EAF18 *)D_001A4BE0)->p1254 = (u8 *)m6;
                ((H_4EAF18 *)D_001A4BE0)->w1274 = 2;
            }
        }
    }

    if (((H_4EAF18 *)D_001A4BE0)->p1340 == 0 && D_00142CA5[0] != 0) {
        m7 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[5]].class_a, 0x80);
        ((H_4EAF18 *)D_001A4BE0)->w1368 = 5;
        if (m7 != 0) {
            m7->draw_dist = 0x20;
            m7->drawn = 1;
            m7->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            if (m7->cls != 0 && ((C_4EAF18 *)m7->cls)->metal != 0) {
                m7->b63 = 0x10;
            }
            ((H_4EAF18 *)D_001A4BE0)->p1340 = (u8 *)m7;
            ((H_4EAF18 *)D_001A4BE0)->w1364 = 2;
        }
    }

    if (((H_4EAF18 *)D_001A4BE0)->p1344 == 0 && D_00142CBA[0] != 0) {
        m8 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[0x1A]].class_a, 0x80);
        ((H_4EAF18 *)D_001A4BE0)->w1368 = 0x1A;
        if (m8 != 0) {
            m8->draw_dist = 0x20;
            m8->drawn = 1;
            m8->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            ((H_4EAF18 *)D_001A4BE0)->p1344 = (u8 *)m8;
            ((H_4EAF18 *)D_001A4BE0)->w1364 = 2;
        }
    }

    if (((H_4EAF18 *)D_001A4BE0)->p1348 == 0 && D_00142CC0[0] != 0) {
        m9 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[0x20]].class_a, 0x80);
        ((H_4EAF18 *)D_001A4BE0)->w1368 = 0x20;
        if (m9 != 0) {
            m9->draw_dist = 0x20;
            m9->drawn = 1;
            m9->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            ((H_4EAF18 *)D_001A4BE0)->p1348 = (u8 *)m9;
            ((H_4EAF18 *)D_001A4BE0)->w1364 = 2;
        }
    }

    if (((H_4EAF18 *)D_001A4BE0)->p1390 == 0 && D_00142CBE[0] != 0) {
        m10 = (M_4EAF18 *)func_003C24B0(((R_4EAF18 *)D_L01_002C5600)[D_001425C0[0x1E]].class_a, 0x80);
        ((H_4EAF18 *)D_001A4BE0)->w13B8 = 0x1E;
        if (m10 != 0) {
            m10->draw_dist = 0x20;
            m10->drawn = 1;
            m10->d38 = *(s64_4EAF18 *)(((H_4EAF18 *)D_001A4BE0)->hero_moby + 0x38);
            ((H_4EAF18 *)D_001A4BE0)->p1390 = (u8 *)m10;
            ((H_4EAF18 *)D_001A4BE0)->w13B4 = 2;
        }
    }
}
/* localdecomp:end func_L01_004EAF18 */

/* localdecomp:start func_L01_004EB918 */
f32 func_L01_004EB918(f32 a[][4], f32 b[][4]) {
    s32 i, j;
    f32 sum = 0.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            sum += fabs_asm(a[i][j] - b[i][j]);
        }
    }
    return sum;
}
/* localdecomp:end func_L01_004EB918 */

/* localdecomp:start func_L01_004EB978 */
#include "vu0.h"
typedef struct { Vec4 row[3]; } HandMtx_004EB978;
typedef struct {
    u8 pad0[0x1D8];
    s32 state_timer;
    u8 pad1DC[0x16E0 - 0x1DC];
    HandMtx_004EB978 history[16];
    u8 pad19E0[0x25C4 - 0x19E0];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x26FC - 0x25EA];
    s32 history_next;
    s32 history_count;
    s32 smoothing;
} H_004EB978;
extern u8 D_001A4BE0[];
/* level data read through $gp: 0x1DBD34 in level 01, elsewhere in some levels (0x1DBC74 in 19) */
__asm__(".extern D_L01_001DBD34_004EB978, 4");
extern s32 D_L01_001DBD34_004EB978;
extern void func_0038D590(void *, void *);
extern void func_L01_00448E10(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_004EB918(f32 a[][4], f32 b[][4]);
extern void func_003C48A8(Vec4 *, Vec4 *);
/* hero_hand_smooth: keeps the last 16 hand matrices (history_next, history_count) and, when enabled,
 * sets the held object's matrix (self + 0xF0) to the average of the last n (2 to 7, 3 while firing
 * early): each scored by its summed difference from the others, the outliers left out when only one
 * or two stand out. */
void func_L01_004EB978(u8 *self, void *matrix, s32 enabled) {
    Vec4 sum[4];
    f32 scores[16]; /* never cleared, as in retail */
    s32 i, j, k, n;
    s32 good, used;
    f32 best;

    func_0038D590(&((H_004EB978 *)D_001A4BE0)->history[((H_004EB978 *)D_001A4BE0)->history_next], matrix);
    func_L01_00448E10(&((H_004EB978 *)D_001A4BE0)->history[((H_004EB978 *)D_001A4BE0)->history_next]);
    ((H_004EB978 *)D_001A4BE0)->history_next = (((H_004EB978 *)D_001A4BE0)->history_next + 1) % 16;
    ((H_004EB978 *)D_001A4BE0)->history_count++;
    if (((H_004EB978 *)D_001A4BE0)->history_count > 16) {
        ((H_004EB978 *)D_001A4BE0)->history_count = 16;
    }
    if (!enabled) return;
    for (k = 2; k >= 0; k--) qzero(&sum[k]);
    if (((H_004EB978 *)D_001A4BE0)->state == 2) D_L01_001DBD34_004EB978 = 5;
    else D_L01_001DBD34_004EB978 = 7;
    if (((H_004EB978 *)D_001A4BE0)->smoothing < D_L01_001DBD34_004EB978) ((H_004EB978 *)D_001A4BE0)->smoothing++;
    else if (((H_004EB978 *)D_001A4BE0)->smoothing > D_L01_001DBD34_004EB978) ((H_004EB978 *)D_001A4BE0)->smoothing--;
    n = ((H_004EB978 *)D_001A4BE0)->smoothing;
    if (n < 2) n = 2;
    if (((H_004EB978 *)D_001A4BE0)->firing && ((H_004EB978 *)D_001A4BE0)->state_timer < 8 && n > 3) n = 3;
    if (((H_004EB978 *)D_001A4BE0)->history_count < n) return;
    good = 0;
    for (i = 0; i < n; i++) {
        s32 back = i - 15;
        s32 row = (((H_004EB978 *)D_001A4BE0)->history_next - back) % 16;
        for (j = 0; j < n; j++) {
            if (i != j) {
                s32 back2 = j - 15;
                s32 other = (((H_004EB978 *)D_001A4BE0)->history_next - back2) % 16;
                scores[i] += func_L01_004EB918((f32 (*)[4])&((H_004EB978 *)D_001A4BE0)->history[row], (f32 (*)[4])&((H_004EB978 *)D_001A4BE0)->history[other]);
            }
        }
    }
    best = 0.0f;
    for (i = 0; i < n; i++) if (scores[i] > best) best = scores[i];
    for (i = 0; i < n; i++) if (scores[i] > best * 0.2f) good++;
    used = 0;
    for (i = 0; i < n; i++) {
        if (!(scores[i] > best * 0.2f && good > 0 && good < 3)) {
            s32 back = i - 15;
            s32 row = (((H_004EB978 *)D_001A4BE0)->history_next - back) % 16;
            used++;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&sum[k], &sum[k], &((H_004EB978 *)D_001A4BE0)->history[row].row[k]);
            }
        }
    }
    for (k = 0; k < 3; k++) func_0038CE20(&sum[k], &sum[k], 1.0f / (f32)used);
    func_003C48A8(sum, (Vec4 *)(self + 0xF0));
}
/* localdecomp:end func_L01_004EB978 */

/* localdecomp:start func_L01_004EBDA8 */
extern u8 D_001A4BE0[];
extern u8 *D_001A71A0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5600[];
extern s32 D_L01_001D6694;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DBD30, 4");
extern s32 D_L01_001DBD30;
extern u8 D_L01_002F44F0[];
extern u8 D_L01_00251480[];
extern u8 D_L01_00251680[];
extern u8 D_L01_00251880[];
extern u8 D_L01_00251980[];
extern u8 D_L01_001DBD60[];
extern u8 D_L01_001DBD70[];
extern u8 D_L01_001DBD88[];
typedef int s64_X __attribute__((mode(DI)));
typedef struct H_4EBDA8_mtx {
    s128 row[4];
} H_4EBDA8_mtx;
extern H_4EBDA8_mtx D_001A5810[];
typedef struct H_4EBDA8_slot {
    s128 pos;
    s128 rot;
    u8 *moby[3];
    u8 *pack;
    u8 pad_30[0x3A - 0x30];
    u8 thrown;
    u8 pad_3B[0x48 - 0x3B];
    s32 item;
    u8 pad_4C[0x50 - 0x4C];
} H_4EBDA8_slot;
typedef struct H_4EBDA8_hero {
    u8 pad_0[0x80];
    s128 w80;
    s128 w90;
    u8 pad_A0[0xC30 - 0xA0];
    H_4EBDA8_mtx joint[16];
    u8 pad_1030[0x11E0 - 0x1030];
    H_4EBDA8_slot slot[7];
    u8 pad_1410[0x22C0 - 0x1410];
    s128 w22C0;
    u8 pad_22D0[0x25C0 - 0x22D0];
    u8 *moby;
} H_4EBDA8_hero;
typedef struct H_4EBDA8_row {
    u8 pad_0[0x0C];
    s32 attach;
    u8 pad_10[0x18 - 0x10];
    s32 hold;
    u8 pad_1C[0xF0 - 0x1C];
} H_4EBDA8_row;
typedef struct H_4EBDA8_moby {
    u8 pad_0[0x10];
    s128 pos;
    u8 pad_20[0x24 - 0x20];
    s32 w24;
    u8 pad_28[0x2C - 0x28];
    f32 scale;
    u8 pad_30[0x34 - 0x30];
    u16 h34;
    u8 pad_36[0x40 - 0x36];
    s32 w40;
    s32 w44;
    u8 pad_48[0x58 - 0x48];
    u8 *p58;
    u8 *p5C;
    u8 pad_60[0x78 - 0x60];
    s32 w78;
    u8 pad_7C[0xC0 - 0x7C];
    u8 pad_C0[0xF0 - 0xC0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} H_4EBDA8_moby;

extern void func_003C6FE0(u8 *);
extern void func_003C7C38(u8 *);
extern void func_003C7DD8(u8 *);
extern void func_0038D590(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_003C48A8(Vec4 *, Vec4 *);
/* retail passes k in a0 to these three (defined above without a parameter) */
extern s32 func_L01_004E9270_004EBDA8(s32) __asm__("func_L01_004E9270");
extern s32 func_L01_004E9298_004EBDA8(s32) __asm__("func_L01_004E9298");
extern s32 func_L01_004E92C0_004EBDA8(s32) __asm__("func_L01_004E92C0");
extern void func_003C2EC0(u8 *, s32, void *);
extern void *func_003C24B0(s32, s32);
extern void func_L01_00448E10(void *);
extern void func_L01_004E3268(void);
extern void func_L01_004E5520(void *, void *, s32, s32, s32);
extern void func_L01_004EB978(u8 *, void *, s32);

/* hero_place_item_mobys: puts each item slot's moby on its attach matrix (his joints), and
   the slot's own position and angles from it; the back's Clank and pack are made here.
   Ported from rac2's update_hero_item_mobys_pal (rac2 src/pal/levels/shared/L00_002B0860-cc-g8.c):
   random_range is its function-wide int, the 128-bit copies go through a qcopy helper at rac2's qcopy
   sites (a plain C copy here: retail's lq/sq are scheduled apart), the glow colour has its own local. */
static __inline__ void qcopy_4EBDA8(void *dst, const void *src) {
    *(s128 *)dst = *(const s128 *)src;
}

void func_L01_004EBDA8(s32 moby_arg)
{
    f32 vec[4];
    s128 scratch[4];
    f32 f;
    u8 *hero_moby;
    s32 k;
    s32 fp;
    s32 mode;
    f32 hundred;
    u8 *slot;
    H_4EBDA8_moby *moby;
    s32 mslot;
    s32 a, b, c;
    s32 random_range = 100;
    u8 *joint_mtx;
    u8 *pack;

    hero_moby = (u8 *)moby_arg;
    if (hero_moby == 0) {
        hero_moby = D_001A71A0[0];
    }
    hundred = 100.0f;
    for (k = 0; k < 7; k++) {
        mode = D_L01_001D6694;
        if (mode == 2 || mode == 6) {
            if (!((k == 2 && (*(H_4EBDA8_hero *)&D_001A4BE0).slot[2].item == 0x17) || k == 1 || k == 5 || k == 4)) {
                continue;
            }
        }
        joint_mtx = (u8 *)D_001A5810;
        for (fp = 0; fp < 3; fp++) {
            if (fp > 0 && !(k == 1 || k == 3 || k == 4)) {
                break;
            }
            slot = (u8 *)&D_001A4BE0 + k * 0x50;
            moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1200);
            if (fp == 1) {
                moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1204);
            } else if (fp == 2) {
                moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1208);
            }
            if (moby != 0) {
                *(s64_X *)((u8 *)moby + 0x38) = *(s64_X *)((*(H_4EBDA8_hero *)&D_001A4BE0).moby + 0x38);
                mslot = ((H_4EBDA8_row *)&D_L01_002C5600[D_001425C0[(*(H_4EBDA8_hero *)&D_001A4BE0).slot[k].item]])->attach;
                if (k == 1 && fp == 1) {
                    mslot = 3;
                }
                if ((*(H_4EBDA8_hero *)&D_001A4BE0).slot[k].thrown != 0) {
                    qcopy_4EBDA8(&(*(H_4EBDA8_hero *)&D_001A4BE0).slot[k].pos, &(*(H_4EBDA8_hero *)&D_001A4BE0).joint[mslot].row[3]);
                    func_003C48A8((Vec4 *)(H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), (Vec4 *)&(*(H_4EBDA8_hero *)&D_001A4BE0).slot[k].rot);
                    func_003C6FE0((u8 *)moby);
                    func_003C7C38((u8 *)moby);
                    moby->h34 &= ~4;
                } else {
                    qcopy_4EBDA8((u8 *)moby + 0x10, &(*(H_4EBDA8_hero *)&D_001A4BE0).joint[mslot].row[3]);
                    if (D_L01_001DBD30 == 0 || ((H_4EBDA8_row *)&D_L01_002C5600[D_001425C0[(*(H_4EBDA8_hero *)&D_001A4BE0).slot[k].item]])->hold == 0) {
                        if (k == 0) {
                            func_L01_004EB978((u8 *)moby, (H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), 0);
                        }
                        a = func_L01_004E9270_004EBDA8(k);
                        b = func_L01_004E9298_004EBDA8(k);
                        c = func_L01_004E92C0_004EBDA8(k);
                        if (!a && !b && !c) {
                            func_003C6FE0((u8 *)moby);
                        }
                        func_003C7C38((u8 *)moby);
                        func_0038D590((u8 *)moby + 0xC0, (H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx));
                        if (!a && !b && !c) {
                            func_L01_00448E10((u8 *)moby + 0xC0);
                        }
                        vec[0] = 1.0f;
                        vec[1] = 0.0f;
                        vec[2] = 0.0f;
                        func_0038D000(vec, vec, (u8 *)moby + 0xC0);
                        f = func_0038CED8(vec);
                        moby->rot_y = -func_0038D160(f, vec[2]);
                        moby->rot_z = func_0038D160(vec[0], vec[1]);
                        func_003C7DD8((u8 *)moby);
                        moby->h34 |= 6;
                        if (a) {
                            func_L01_004E5520(D_L01_002F44F0, D_L01_00251480, moby->w24, 0, (s32)hero_moby);
                            moby->w44 = 0;
                            moby->w40 = 0;
                            moby->p58 = D_L01_00251480;
                            moby->p5C = D_L01_00251480;
                        } else if (b) {
                            func_L01_004E5520(D_L01_001DBD60, D_L01_00251680, moby->w24, 0, (s32)hero_moby);
                            moby->w44 = 0;
                            moby->w40 = 0;
                            moby->p58 = D_L01_00251680;
                            moby->p5C = D_L01_00251680;
                        } else if (c) {
                            if (fp == 0) {
                                func_L01_004E5520(D_L01_001DBD70, D_L01_00251880, moby->w24, 0, (s32)hero_moby);
                                moby->p58 = D_L01_00251880;
                                moby->p5C = D_L01_00251880;
                            } else {
                                func_L01_004E5520(D_L01_001DBD88, D_L01_00251980, moby->w24, 0, (s32)hero_moby);
                                moby->p58 = D_L01_00251980;
                                moby->p5C = D_L01_00251980;
                            }
                            moby->w44 = 0;
                            moby->w40 = 0;
                        }
                    } else {
                        func_003C6FE0((u8 *)moby);
                        if (D_L01_001DBD30 == 0 || k != 0) {
                            func_003C48A8((Vec4 *)(H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), (Vec4 *)((u8 *)moby + 0xF0));
                        } else {
                            func_L01_004EB978((u8 *)moby, (H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), 1);
                        }
                        func_003C7C38((u8 *)moby);
                        func_003C7DD8((u8 *)moby);
                        moby->h34 |= 6;
                    }
                }
            }
            if (k == 3 && fp == 1 && moby != 0) {
                if ((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack == 0) {
                    (*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack = func_003C24B0(0x4B4, 0x80);
                    if ((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack == 0) {
                        continue;
                    }
                    ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack)->w78 = (s32)0x801432D7;
                    qcopy_4EBDA8((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack + 0x10, &(*(H_4EBDA8_hero *)&D_001A4BE0).w80);
                    qcopy_4EBDA8((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack + 0xF0, &(*(H_4EBDA8_hero *)&D_001A4BE0).w90);
                    *(u16 *)((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack + 0x32) = 0x40;
                    (*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack[0x31] = 1;
                    (*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack[0x30] = 0;
                    *(u16 *)((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack + 0x34) = 0;
                    ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack)->scale = ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack)->scale * 1.3f;
                    func_003C7C38((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack);
                    if ((*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack == 0) {
                        continue;
                    }
                }
                pack = (*(H_4EBDA8_hero *)&D_001A4BE0).slot[3].pack;
                if ((pack[0x34] ^ 1) & 1) {
                    func_003C2EC0((u8 *)moby, 8, scratch);
                    qcopy_4EBDA8(&(*(H_4EBDA8_hero *)&D_001A4BE0).w22C0, &scratch[3]);
                    func_L01_004E3268();
                    qcopy_4EBDA8(pack + 0x10, &scratch[3]);
                    func_0038D590(pack + 0xC0, scratch);
                    func_003C7C38(pack);
                    {
                        f32 s;
                        s32 red, green, blue, color_red, color;
                        s32 rem = D_L01_001DFB40 % random_range;
                    *(s64_X *)(pack + 0x38) = *(s64_X *)((*(H_4EBDA8_hero *)&D_001A4BE0).moby + 0x38);
                        s = func_0038D0B0((((f32)rem / hundred) * 2.0f) * 3.14159274f + (-3.14159274f));
                        color_red = (s32)(s * 90.0f);
                        green = (s32)(s * 50.0f);
                        blue = (s32)(s * 10.0f);
                        color = ((blue + 20) << 16) | 0x80000000;
                        red = color_red + 215;
                        if (red > 255)
                            red = 255;
                        *(u16 *)(pack + 0x34) |= 16;
                        ((H_4EBDA8_moby *)pack)->w78 = color | ((green + 50) << 8) | red;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EBDA8 */

/* localdecomp:start func_L01_004EC468 */


extern u8 D_001A4BE0[];
extern void func_003C2880(S_4E8698o *a0);

void func_L01_004EC468(s32 idx, s32 a1) {
    S_4E8698e *t;
    S_4E8698e *e;
    S_4E8698o *o;

    t = (S_4E8698e *)(D_001A4BE0 + idx * 80);
    t->w14 = a1;
    if (t->w24 != 3) {
        o = t->p0;
        t->w24 = 3;
        if (o != 0 && o->b20 != 254 && o->b20 != 253 && o->fn64 != 0) {
            o->fn64();
        }
    }
    e = (S_4E8698e *)(D_001A4BE0 + idx * 80);
    e->w24 = 0;
    e->w28 = 0;
    if (e->p0 != 0) {
        func_003C2880(e->p0);
        e->p0 = 0;
    }
    if (e->p4 != 0 && idx != 3) {
        func_003C2880(e->p4);
        e->p4 = 0;
    }
}
/* localdecomp:end func_L01_004EC468 */

/* localdecomp:start func_L01_004EC540 */
extern u8 D_001A4BE0[];
void func_L01_004EC540(s32 a0) {
    u8 *p;
    switch (a0) {
    case 0x13:
    case 0x27:
    case 0x3F:
    case 0x97:
        p = D_001A4BE0;
        *(s16 *)(p + 0x287C) = 3;
        *(s16 *)(p + 0x1FC) = 0x3A;
        break;
    }
}
/* localdecomp:end func_L01_004EC540 */

/* localdecomp:start func_L01_004EC598 */
extern u8 D_001A4BE0[];
extern s32 func_L01_00511A98(void);
s32 func_L01_004EC598(void) {
    u8 *p;
    u32 v;
    if (func_L01_00511A98() != 0) {
        return 0;
    }
    p = D_001A4BE0;
    if (p[9700] != 0) {
        return 0;
    }
    v = *(u32 *)(p + 9676);
    if (v < 3 || v == 4) {
        if (*(s16 *)(p + 872) != 0) {
            return 0;
        }
        return p[5238] == 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004EC598 */

/* localdecomp:start func_L01_004EC600 */
extern u8 D_001A4BE0[];
extern u8 *D_001D52FC;
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5600[];
extern s32 D_001D4C40[2];
extern s32 D_001D4C48[2];
extern u8 D_00142660[];
extern u8 D_00142A60[];
extern u8 D_00142CAD[];
extern u8 D_00142CAE[];
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L01_004E9308(void);
extern s32 func_L01_00513EF0(void);
extern s32 func_00381CB0(void);
extern s32 func_L01_004EC598(void);
extern void func_L01_004EC540(s32 a0);
extern void func_L01_004EAA80(void);
extern void func_L01_004E67C0(void);
extern s32 func_00382498();
extern s32 func_L01_0040E020(void *);
extern s32 func_0039AC08(s32);
extern void func_0039AA38(s32);
extern void func_L01_003415F8(s32);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* One of the hero's seven item slots (0 the hand, 1..6 the back, suit, boots and others) */
typedef struct {
    u8 *moby;
    u8 *back_moby;
    u8 pad8[0x19 - 0x8];
    u8 b19;
    u8 b1A;
    u8 pad1B;
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
    s32 held_frames;
    s32 hand_state;
    s32 item;
    u8 pad2C[0x50 - 0x2C];
} Slot_4EC600;
/* The hero's block seen from slot i's own place, D_001A4BE0 + i * 0x50 */
typedef struct {
    u8 pad0[0x1200];
    u8 *moby;
    u8 *back_moby;
    u8 pad1208[0x1219 - 0x1208];
    u8 b19;
    u8 b1A;
    u8 pad121B;
    u8 b1C;
    u8 b1D;
    u8 pad121E[2];
    s32 held_frames;
    s32 hand_state;
    s32 item;
} HS_4EC600;
typedef struct {
    u8 pad0[0x368];
    s16 h368;
    u8 pad36A[0x69C - 0x36A];
    s32 zip_found;
    u8 pad6A0[0xE70 - 0x6A0];
    u8 *hold_layer[2];
    u8 padE78[0x1180 - 0xE78];
    s32 idle_timer;
    u8 pad1184[0x1200 - 0x1184];
    Slot_4EC600 slot[7];
    u8 pad1430[0x1479 - 0x1430];
    u8 walk_slow_flag;
    u8 pad147A[0x1660 - 0x147A];
    f32 look_cam_range;
    u8 pad1664[0x25C4 - 0x1664];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E6 - 0x25D0];
    u8 wrench_request;
    u8 gun_request;
    u8 b25E8;
    u8 firing;
    u8 pad25EA[2];
    u8 hold_type;
    u8 no_firing;
    u8 pad25EE[0x25F8 - 0x25EE];
    s32 request[7];
    s32 item[7];
    s32 remembered[7];
    s32 restore[7];
    s32 pending_gadget;
    u8 pad266C[0x2878 - 0x266C];
    u8 b2878;
    u8 pad2879[0x2888 - 0x2879];
    s16 h2888;
    s16 h288A;
    s16 guise_timer;
    u8 pad288E[0x28C9 - 0x288E];
    u8 b28C9;
    u8 b28CA;
} H_4EC600;
typedef struct {
    u8 pad0[0x30];
    u8 wrench_out;
    u8 b31;
    u8 pad32[0x40 - 0x32];
    s16 h40;
    u8 pad42[0x4C - 0x42];
    s16 h4C;
} G_4EC600;
typedef struct {
    u8 pad0;
    u8 b1;
    u8 pad2[0x10 - 0x2];
    s32 gadget;
    u8 pad14[0x18 - 0x14];
    s32 hold_type;
    u8 pad1C[0x20 - 0x1C];
    s32 w20;
    u8 pad24[0xF0 - 0x24];
} Row_4EC600;
typedef struct {
    u8 pad0[0x1A0];
    s32 held;
    s32 pressed;
} Pad_4EC600;
typedef struct {
    u8 pad0[0x24];
    u8 *cls;
} Moby_4EC600;

/* hero_item_switch: brings out the item asked for in slot `slot`: Square the wrench, Circle the
   equipped gun, L2+R2 with the wrench out the gun when its lock-on mod is set; then the
   requests, the slot's change and the per-gun camera range. */
void func_L01_004EC600(s32 slot)
{
    s32 changed;
    s32 locked;
    s32 forced;
    s32 v;
    s32 req;
    s32 busy;
    s32 held;
    unsigned long flag_bits;

    if (slot == 0) {
        if (((H_4EC600 *)D_001A4BE0)->b25E8 != 0 && ((H_4EC600 *)D_001A4BE0)->slot[0].item != 9) {
            ((H_4EC600 *)D_001A4BE0)->gun_request = 0;
            ((H_4EC600 *)D_001A4BE0)->wrench_request = 1;
        }
    }
    if (slot == 0) {
        if (((H_4EC600 *)D_001A4BE0)->b25E8 != 0 && ((H_4EC600 *)D_001A4BE0)->slot[0].item == 9) {
            if (((H_4EC600 *)D_001A4BE0)->state == 0xB0) {
                ((H_4EC600 *)D_001A4BE0)->request[0] = 0;
            }
            if (((H_4EC600 *)D_001A4BE0)->request[0] == 0x16) {
                func_L01_003415F8(((Row_4EC600 *)D_L01_002C5600)[D_001425C0[0x16]].b1);
                ((H_4EC600 *)D_001A4BE0)->request[0] = 0;
            }
        }
    }
    if (((H_4EC600 *)D_001A4BE0)->no_firing != 0 && slot == 0
        && (((H_4EC600 *)D_001A4BE0)->wrench_request == 0 || ((H_4EC600 *)D_001A4BE0)->slot[0].item == 9)) {
        ((H_4EC600 *)D_001A4BE0)->wrench_request = 0;
    } else if (((H_4EC600 *)D_001A4BE0)->b28C9 != 0 && slot == 0
        && (((H_4EC600 *)D_001A4BE0)->wrench_request == 0 || ((H_4EC600 *)D_001A4BE0)->slot[0].item == 9)) {
        ((H_4EC600 *)D_001A4BE0)->wrench_request = 0;
    } else {
        changed = 0;
        /* Square: the wrench */
        if (func_L01_004606E8(0x80, 3, 0, 0) != 0 || ((H_4EC600 *)D_001A4BE0)->wrench_request != 0) {
            if (slot == 0 && ((H_4EC600 *)D_001A4BE0)->slot[0].item != 9 && ((H_4EC600 *)D_001A4BE0)->b28CA == 0) {
                if (((H_4EC600 *)D_001A4BE0)->wrench_request != 0) {
                    s32 gun = ((H_4EC600 *)D_001A4BE0)->slot[0].item;

                    if (gun != 0 && gun != 0x1E && gun != 0x16) {
                        ((H_4EC600 *)D_001A4BE0)->remembered[0] = gun;
                    }
                }
                ((H_4EC600 *)D_001A4BE0)->item[slot] = 9;
                changed = 1;
            }
        }
        ((H_4EC600 *)D_001A4BE0)->b28CA = 0;
        if (((H_4EC600 *)D_001A4BE0)->gun_request != 0) {
            s32 gun = ((H_4EC600 *)D_001A4BE0)->slot[0].item;

            if (gun != 0xB && ((H_4EC600 *)D_001A4BE0)->item[0] != 0xB) {
                if (gun != 0) {
                    ((H_4EC600 *)D_001A4BE0)->remembered[0] = gun;
                }
                ((H_4EC600 *)D_001A4BE0)->item[0] = 0xB;
                changed = 1;
            }
        }
        if (((H_4EC600 *)D_001A4BE0)->item[slot] == 9 && changed != 0 && ((H_4EC600 *)D_001A4BE0)->zip_found != 0
            && ((H_4EC600 *)D_001A4BE0)->slot[0].item != 0 && ((H_4EC600 *)D_001A4BE0)->slot[0].item != 9) {
            ((H_4EC600 *)D_001A4BE0)->remembered[0] = ((H_4EC600 *)D_001A4BE0)->slot[0].item;
        }
        /* Circle (or R1): the equipped gun; L2+R2 with the lock-on mod */
        if (slot == 0) {
            locked = 0;
            if (((H_4EC600 *)D_001A4BE0)->slot[0].item == 9 && D_001D4C40[0] != 0
                && (((flag_bits = D_00142A60[D_001D4C40[0]]) >> 5) & 1) == 1
                && (((Pad_4EC600 *)D_001D52FC)->held & 3) == 3) {
                if ((((Pad_4EC600 *)D_001D52FC)->pressed & 3) != 0) {
                    locked = 1;
                }
            }
            if ((((Pad_4EC600 *)D_001D52FC)->pressed & 0x20) != 0
                || ((((Pad_4EC600 *)D_001D52FC)->pressed & 8) != 0 && func_L01_00513EF0() != 0) || locked != 0) {
                if (((H_4EC600 *)D_001A4BE0)->b25E8 == 0 && ((H_4EC600 *)D_001A4BE0)->gun_request == 0
                    && ((H_4EC600 *)D_001A4BE0)->slot[0].item != D_001D4C40[slot] && D_001D4C40[slot] != 0) {
                    changed = 1;
                    ((H_4EC600 *)D_001A4BE0)->item[slot] = D_001D4C40[slot];
                }
            }
        }
        busy = 0;
        if (((G_4EC600 *)D_00142660)->h40 == 4 || func_00381CB0() > 0) {
            busy = 1;
        }
        if (slot == 1 && busy == 0) {
            if (((H_4EC600 *)D_001A4BE0)->state_type == 0xF && D_00142CAE[0] != 0
                && (D_001D4C40[1] != 0xE || ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item == 0)) {
                ((H_4EC600 *)D_001A4BE0)->request[1] = 0xE;
                if (((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item == 0) {
                    ((H_4EC600 *)D_001A4BE0)->remembered[slot] = 0xCC;
                } else {
                    ((H_4EC600 *)D_001A4BE0)->remembered[slot] = ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item;
                }
            }
            if (((H_4EC600 *)D_001A4BE0)->walk_slow_flag != 0 && D_00142CAD[0] != 0
                && (D_001D4C40[1] != 0xD || ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item == 0)) {
                ((H_4EC600 *)D_001A4BE0)->request[1] = 0xD;
                if (((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item != 0) {
                    ((H_4EC600 *)D_001A4BE0)->remembered[slot] = ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item;
                } else {
                    ((H_4EC600 *)D_001A4BE0)->remembered[slot] = 0xCC;
                }
            }
        }
        if (slot == 2) {
            u8 *moby = ((H_4EC600 *)D_001A4BE0)->slot[2].moby;

            if (moby != 0) {
                if (((H_4EC600 *)D_001A4BE0)->state_type == 0x11 || ((H_4EC600 *)D_001A4BE0)->state == 0x78
                    || ((H_4EC600 *)D_001A4BE0)->state == 0x6C || ((H_4EC600 *)D_001A4BE0)->state == 0x84
                    || ((H_4EC600 *)D_001A4BE0)->b2878 != 0) {
                    *(s16 *)(((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->moby + 0x7C) = 1;
                } else {
                    *(s16 *)(moby + 0x7C) = 0;
                }
            }
        }
        forced = 0;
        if (slot == 3) {
            if (func_L01_004E9308() != 0 || ((H_4EC600 *)D_001A4BE0)->state == 0x12) {
                if (D_001D4C48[1] != 4 && ((H_4EC600 *)D_001A4BE0)->slot[3].item != 4) {
                    ((H_4EC600 *)D_001A4BE0)->remembered[3] = ((H_4EC600 *)D_001A4BE0)->slot[3].item;
                    forced = 1;
                    ((H_4EC600 *)D_001A4BE0)->request[3] = 4;
                }
            } else if (((H_4EC600 *)D_001A4BE0)->slot[3].item == 4 && ((H_4EC600 *)D_001A4BE0)->remembered[3] != 0) {
                ((H_4EC600 *)D_001A4BE0)->restore[3] = 1;
            }
            if (((H_4EC600 *)D_001A4BE0)->state == 8 && D_001D4C40[slot] == 4) {
                if (((G_4EC600 *)D_00142660)->b31 != 0) {
                    ((H_4EC600 *)D_001A4BE0)->request[slot] = 3;
                } else {
                    ((H_4EC600 *)D_001A4BE0)->request[slot] = 2;
                }
            }
        }
        /* Put back the remembered item */
        if (((H_4EC600 *)D_001A4BE0)->restore[slot] != 0) {
            ((H_4EC600 *)D_001A4BE0)->restore[slot] = 0;
            v = ((H_4EC600 *)D_001A4BE0)->remembered[slot];
            if (v != 0 && v != ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->item) {
                s32 item = v;

                if (v == 0xCC) {
                    item = 0;
                }

                if (v != 9) {
                    D_001D4C40[slot] = item;
                }
                ((H_4EC600 *)D_001A4BE0)->item[slot] = item;
                ((H_4EC600 *)D_001A4BE0)->remembered[slot] = 0;
                if (slot == 0) {
                    ((Row_4EC600 *)D_L01_002C5600)[D_001425C0[((H_4EC600 *)D_001A4BE0)->item[0]]].w20 = 0x20;
                }
                changed = 1;
            }
        }
        if (((H_4EC600 *)D_001A4BE0)->request[slot] == 0x1E) {
            if (func_L01_004EC598() != 0) {
                if (((H_4EC600 *)D_001A4BE0)->guise_timer == 0) {
                    ((H_4EC600 *)D_001A4BE0)->h2888 = 1;
                    ((H_4EC600 *)D_001A4BE0)->guise_timer = 0x12;
                    ((H_4EC600 *)D_001A4BE0)->h288A = 1;
                }
                changed = 1;
            }
            ((H_4EC600 *)D_001A4BE0)->request[slot] = 0;
        }
        if (((H_4EC600 *)D_001A4BE0)->request[slot] == 0x16) {
            func_L01_003415F8(((Row_4EC600 *)D_L01_002C5600)[D_001425C0[0x16]].b1);
            ((H_4EC600 *)D_001A4BE0)->request[slot] = 0;
        }
        if (((H_4EC600 *)D_001A4BE0)->request[slot] != 0) {
            if (((H_4EC600 *)D_001A4BE0)->request[slot] != ((H_4EC600 *)D_001A4BE0)->item[slot]) {
                if (slot == 1
                    && (((H_4EC600 *)D_001A4BE0)->h368 == 0 || ((H_4EC600 *)D_001A4BE0)->request[1] == 0xD)
                    && ((H_4EC600 *)D_001A4BE0)->remembered[1] == 0) {
                    ((G_4EC600 *)D_00142660)->h4C = ((H_4EC600 *)D_001A4BE0)->request[1];
                    if (((G_4EC600 *)D_00142660)->h4C == 0xCC) {
                        ((G_4EC600 *)D_00142660)->h4C = 0;
                    }
                }
                req = ((H_4EC600 *)D_001A4BE0)->request[slot];
                if (req == 0xCC) {
                    ((H_4EC600 *)D_001A4BE0)->item[slot] = 0;
                    D_001D4C40[slot] = 0;
                } else {
                    ((H_4EC600 *)D_001A4BE0)->item[slot] = req;
                    if (forced == 0 || req != 4) {
                        D_001D4C40[slot] = req;
                    }
                    if (slot == 0) {
                        ((Row_4EC600 *)D_L01_002C5600)[D_001425C0[((H_4EC600 *)D_001A4BE0)->item[0]]].w20 = 0x20;
                    }
                }
                changed = 1;
            } else {
                ((H_4EC600 *)D_001A4BE0)->request[slot] = 0;
            }
        }
        if (((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b1C == 2) {
            changed = 0;
        }
        if (((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b1C == 1 && ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b19 == 0) {
            ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b19 = ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b1D;
        }
        if (func_L01_0040E020(&((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b19) == 0) {
            changed = 0;
        }
        /* A gadget waits until its class has streamed in */
        if (slot == 0) {
            if (changed != 0) {
                ((H_4EC600 *)D_001A4BE0)->pending_gadget = ((H_4EC600 *)D_001A4BE0)->item[slot];
                changed = 0;
            }
            if (((H_4EC600 *)D_001A4BE0)->pending_gadget != 0) {
                s32 gadget = ((Row_4EC600 *)D_L01_002C5600)[D_001425C0[((H_4EC600 *)D_001A4BE0)->pending_gadget]].gadget;

                if (func_0039AC08(gadget) == 0) {
                    func_0039AA38(gadget);
                } else {
                    changed = 1;
                    ((H_4EC600 *)D_001A4BE0)->item[slot] = ((H_4EC600 *)D_001A4BE0)->pending_gadget;
                    ((H_4EC600 *)D_001A4BE0)->pending_gadget = 0;
                }
            }
        }
        if (changed != 0) {
            ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->held_frames = 3;
            func_L01_004E67C0();
            ((H_4EC600 *)D_001A4BE0)->idle_timer = func_00382498(0x2A, 0x4B);
            func_L01_004EC540(((H_4EC600 *)D_001A4BE0)->item[slot]);
            if (((H_4EC600 *)D_001A4BE0)->firing != 0) {
                func_L01_004EAA80();
            }
            if (slot == 0) {
                if (((H_4EC600 *)D_001A4BE0)->item[0] == 9) {
                    ((G_4EC600 *)D_00142660)->wrench_out = 1;
                } else {
                    ((G_4EC600 *)D_00142660)->wrench_out = 0;
                    switch (((H_4EC600 *)D_001A4BE0)->item[0]) {
                    case 0x6F:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 120.0f;
                        break;
                    case 0x2F:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 33.0f;
                        break;
                    case 0x27:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 20.0f;
                        break;
                    case 0x37:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 20.0f;
                        break;
                    case 0x3F:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 80.0f;
                        break;
                    case 0x4F:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 80.0f;
                        break;
                    case 0x87:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 40.0f;
                        break;
                    case 0x97:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 60.0f;
                        break;
                    default:
                        ((H_4EC600 *)D_001A4BE0)->look_cam_range = 60.0f;
                        break;
                    }
                }
            }
            if (slot == 3) {
                if (((H_4EC600 *)D_001A4BE0)->slot[3].item == 3) {
                    ((G_4EC600 *)D_00142660)->b31 = 1;
                } else {
                    ((G_4EC600 *)D_00142660)->b31 = 0;
                }
            }
            ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->b1A = 0;
            ((H_4EC600 *)D_001A4BE0)->request[slot] = 0;
            ((H_4EC600 *)D_001A4BE0)->wrench_request = 0;
            ((H_4EC600 *)D_001A4BE0)->gun_request = 0;
            held = ((H_4EC600 *)D_001A4BE0)->item[slot];
            if (slot == 0
                && ((Row_4EC600 *)D_L01_002C5600)[D_001425C0[held]].hold_type
                       != ((H_4EC600 *)D_001A4BE0)->hold_type) {
                if (((H_4EC600 *)D_001A4BE0)->hold_layer[0] != 0) {
                    *(s32 *)(((H_4EC600 *)D_001A4BE0)->hold_layer[0] + 0x34) = 1;
                }
                if (((H_4EC600 *)D_001A4BE0)->hold_layer[1] != 0) {
                    *(s32 *)(((H_4EC600 *)D_001A4BE0)->hold_layer[1] + 0x34) = 1;
                }
            }
            if (((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->moby != 0
                && ((Moby_4EC600 *)((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->moby)->cls[0xC] >= 3) {
                func_003C3A10(((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->moby, 2, 0, 2);
            }
            if (((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->back_moby != 0 && slot != 3
                && ((Moby_4EC600 *)((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->back_moby)->cls[0xC] >= 3) {
                func_003C3A10(((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->back_moby, 2, 0, 2);
            }
            ((HS_4EC600 *)(D_001A4BE0 + slot * 0x50))->hand_state = 3;
        }
        if (slot == 2 && D_001D4C48[0] == 0 && ((H_4EC600 *)D_001A4BE0)->slot[2].moby == 0) {
            ((H_4EC600 *)D_001A4BE0)->request[2] = 0x17;
        }
    }
}
/* localdecomp:end func_L01_004EC600 */

/* localdecomp:start func_L01_004ED188 */
extern u8 D_001A4BE0[];
extern s32 D_L01_001DF948;
extern void func_L01_004EC600(s32);
extern void func_L01_004EC468(s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);

void func_L01_004ED188(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        u8 *base = D_001A4BE0;
        u8 *slot = base + i * 80;
        u8 *entry = *(u8 **)(slot + 0x1200);
        void (*callback)(u8 *);

        if (entry != 0) {
            switch (*(int *)(slot + 0x1224)) {
            case 2:
                ++*(int *)(slot + 0x1220);
                func_L01_004EC600(i);
                if ((entry[0x60] & 2) && entry[0x43] == 0
                    && (*(u8 **)(entry + 0x24))[0xC] >= 2)
                    func_003C3A10(entry, 1, 0, 2);
                break;
            case 3:
                ++slot[0x121B];
                if ((entry[0x60] & 2) || i == 1 || i == 0)
                    func_L01_004EC468(i, D_L01_001DF948 + 2);
                break;
            }
            {
                u8 *block = D_001A4BE0;

                if (*(int *)(block + 0x16B0) == 2 && i == 0
                    && *(int *)(block + 0x1228) != 9)
                    continue;
            }
            if (entry != 0 && entry[0x20] != 254 && entry[0x20] != 253 && i != 6) {
                callback = *(void (**)(u8 *))(entry + 0x64);
                if (callback != 0)
                    callback(entry);
            }
        } else {
            func_L01_004EC600(i);
        }
    }
}
/* localdecomp:end func_L01_004ED188 */

/* localdecomp:start func_L01_004ED328 */
extern u8 D_001A4BE0[];

extern s32 func_L01_004E9308(void);
extern void func_L01_004EAF18(void);
extern void func_L01_004EBDA8(s32);
extern void func_L01_005124D8(void);
extern void func_L01_004E3650(void);
extern void func_L01_004ED188(void);

void func_L01_004ED328(void) {
    if (func_L01_004E9308() != 0 || ((S_001A4BE0 *)&D_001A4BE0)[0].unk25C4 == 176) {
        ((S_001A4BE0 *)&D_001A4BE0)[0].unk25E8 = 1;
        ((S_001A4BE0 *)&D_001A4BE0)[0].unk25ED = 1;
    }
    if (func_L01_004E9308() != 0 || ((S_001A4BE0 *)&D_001A4BE0)[0].unk25C4 == 49 || ((S_001A4BE0 *)&D_001A4BE0)[0].unk25CC == 3 ||
        ((S_001A4BE0 *)&D_001A4BE0)[0].unk25C4 == 18 || ((S_001A4BE0 *)&D_001A4BE0)[0].unk25C4 == 135 ||
        ((S_001A4BE0 *)&D_001A4BE0)[0].unk25C4 == 176) {
        ((S_001A4BE0 *)&D_001A4BE0)[0].unk25EF = 1;
    } else {
        ((S_001A4BE0 *)&D_001A4BE0)[0].unk25EF = 0;
    }
    func_L01_004EAF18();
    func_L01_004EBDA8(((S_001A4BE0 *)&D_001A4BE0)[0].unk25C0);
    func_L01_005124D8();
    func_L01_004E3650();
    func_L01_004ED188();
}
/* localdecomp:end func_L01_004ED328 */

/* localdecomp:start func_L01_004ED3F8 */
extern u8 D_001A4BE0[];
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern s32 D_001D4BA0;
__asm__(".extern D_L01_001DBD58, 4");
extern f32 D_L01_001DBD58;
extern void func_L01_0044E740(void *);
extern void func_L01_005108C0(s32);
extern void func_L01_004436F4(void *);
extern void func_L01_004E2ED0(void);
extern void func_L01_00425FE0(s32);
extern void func_L01_0050FDD8(s32, s32);
extern void func_00393348(s32, s32, void *, void *, void *, s32, s32);
extern void func_00394F48(void);
extern void func_00394F90(void);
extern void func_00395478(void);
extern void func_L01_004EAA80(void);
extern void func_L01_004ED188(void);
extern void func_L01_004ED658_004ED3F8(s32);
extern void func_L01_004E1560(void);
extern void func_L01_004E04E8(void);
extern void func_L01_004EE068(s32);
extern void func_L01_0050FED0(void);
extern void func_L01_0041C828(s32);
extern void func_L01_005003D0(s32, s32);

/* The hero's block at D_001A4BE0, as far as hero_set_character uses it (hero.h has the rest) */
typedef struct H_4ED3F8 {
    u8 pad_0[0xBF4];
    u8 *unk_BF4;
    u8 *hero_moby_c18;             /* 0xBF8: the hero's moby */
    u8 pad_BFC[4];
    f32 anim_rate;                 /* 0xC00 */
    f32 anim_key_rate;             /* 0xC04 */
    u8 pad_C08[0x16CC - 0xC08];
    f32 look_eye_height;           /* 0x16CC */
    u8 pad_16D0[0x1A50 - 0x16D0];
    s32 unk_1A50;
    u8 pad_1A54[0x1A58 - 0x1A54];
    s32 unk_1A58;
    u8 pad_1A5C[0x1B90 - 0x1A5C];
    u8 blk_1B90[0x1CE0 - 0x1B90];  /* passed as an address */
    u8 blk_1CE0[0x25C0 - 0x1CE0];  /* passed as an address */
    u8 *hero_moby;                 /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    u8 pad_25C8[0x25E4 - 0x25C8];
    u8 critter_mode;               /* 0x25E4: 1 while he plays Clank */
    u8 unk_25E5;
    u8 unk_25E6;
    u8 pad_25E7[0x2850 - 0x25E7];
    s32 health;                    /* 0x2850 */
    s32 unk_2854;
    u16 unk_2858;
} H_4ED3F8;

/* hero_set_character: makes the hero play Ratchet (0) or Clank (1): critter mode, the moby, the look height and the animation rates */
void func_L01_004ED3F8(s32 character, s32 arg1, u8 *moby) {
    H_4ED3F8 *hero = (H_4ED3F8 *)&D_001A4BE0;
    u16 flags;
    s32 health;
    u16 prev;

    if (hero->critter_mode == character) {
        return;
    }
    if (hero->critter_mode != 0) {
        func_L01_004ED658_004ED3F8(0);
    }
    flags = *(u16 *)(moby + 0x34) & 0xFFBE;
    *(u16 *)(moby + 0x34) = flags;
    func_L01_004EAA80();
    hero->unk_25E6 = 1;
    func_L01_004ED188();
    hero->hero_moby = hero->hero_moby_c18;
    func_L01_0044E740(hero->blk_1B90);
    func_L01_0044E740(hero->blk_1CE0);
    *(s32 *)(hero->hero_moby + 0x9C) = -1;
    func_L01_005108C0(1);
    func_L01_004E1560();
    func_L01_004E04E8();
    hero->critter_mode = character;
    hero->unk_BF4 = moby;
    hero->hero_moby = moby;
    if ((u8)character == 2) {
        hero->look_eye_height = D_L01_001DBD58;
    }
    if (hero->critter_mode == 1) {
        hero->look_eye_height = 1.1f;
        if (*(u32 *)(D_001D52FC + 0x1A0) & 0x10) {
            func_00393348(0x23, 0, (void *)func_00394F48, (void *)func_00394F90, (void *)func_00395478, 0, 0);
            func_L01_0041C828(3);
        }
    }
    hero = (H_4ED3F8 *)&D_001A4BE0;
    func_L01_004EE068(1);
    *(u16 *)(hero->hero_moby + 0x34) |= 6;
    hero->anim_rate = 1.0f;
    hero->anim_key_rate = 1.0f;
    func_L01_0050FED0();
    func_L01_004436F4(hero->hero_moby);
    func_L01_004E2ED0();
    if (character == 1) {
        prev = *(u16 *)&hero->health;
        health = hero->unk_2854;
        hero->unk_2858 = prev;
        hero->health = health;
        if (health >= 5) {
            hero->health = 4;
        }
        hero->unk_1A50 = 0;
        hero->unk_1A58 = 0;
        if (D_001D545C == 0x17 && D_001D4BA0 != character) {
            func_L01_00425FE0(1);
        }
        func_L01_0050FDD8(0x14, 0);
    }
    func_L01_005003D0(arg1, 2);
}
/* localdecomp:end func_L01_004ED3F8 */

/* localdecomp:start func_L01_004ED5F8 */
#include "vu0.h"
void func_L01_004ED5F8(void) {
    extern void func_L01_004EE838(void);
    extern u8 D_001A4CF0[];
    u8 *p = D_001A4CF0;
    u8 *hero;
    qzero(p);
    func_L01_004EE838();
    hero=p-0x110;
    qzero(p-0x20);
    qzero(p);
    qzero(p+0x10);
    qzero(p+0x20);
    qzero(p+0x50);
    qzero(p-0x70);
    qzero(p-0x10);
    *(s32 *)(hero+0x1A4)=0;
    *(s32 *)(hero+0x178)=0;
    *(s32 *)(hero+0x170)=0;
}
/* localdecomp:end func_L01_004ED5F8 */

/* localdecomp:start func_L01_004ED658 */
extern void func_003C2880(S_4E8698o *a0);
extern u8 D_001A4BE0[];



extern s32 D_L01_001D6694;
extern u8 func_00393BE8[];
extern u8 func_00393C40[];
extern u8 func_00394620[];
extern u8 D_L01_00252880[];
extern u8 D_L01_00252E80[8];
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern void func_L01_004E04E8(void);
extern void func_00393348(s32, s32, void *, void *, void *, s32, s32);
extern void func_L01_0041C828(s32);
extern void func_L01_004E1560(void);
extern void func_L01_0050FED0(void);
extern s32 func_L01_004DFCC8(M004E9888 *, s32, s32, void *);
extern void func_L01_005003D0(s32, s32);

void func_L01_004ED658(void) {
    M004E9888 *m;

    if ((*(P004E9888 *)&D_001A4BE0).b9700 == 1) {
        (*(P004E9888 *)&D_001A4BE0).w10324 = (*(P004E9888 *)&D_001A4BE0).w10320;
        (*(P004E9888 *)&D_001A4BE0).w10320 = (*(P004E9888 *)&D_001A4BE0).h10328;
        if ((*(P004E9888 *)&D_001A4BE0).m6688) {
            ((void (*)(M004E9888 *))func_003C2880)((*(P004E9888 *)&D_001A4BE0).m6688);
            (*(P004E9888 *)&D_001A4BE0).m6688 = 0;
        }
        if ((*(P004E9888 *)&D_001A4BE0).m6692) {
            ((void (*)(M004E9888 *))func_003C2880)((*(P004E9888 *)&D_001A4BE0).m6692);
            (*(P004E9888 *)&D_001A4BE0).m6692 = 0;
        }
        if ((*(P004E9888 *)&D_001A4BE0).m6736) {
            ((void (*)(M004E9888 *))func_003C2880)((*(P004E9888 *)&D_001A4BE0).m6736);
            (*(P004E9888 *)&D_001A4BE0).m6736 = 0;
        }
        if ((*(P004E9888 *)&D_001A4BE0).m6744) {
            ((void (*)(M004E9888 *))func_003C2880)((*(P004E9888 *)&D_001A4BE0).m6744);
            (*(P004E9888 *)&D_001A4BE0).m6744 = 0;
        }
        if ((*(P004E9888 *)&D_001A4BE0).w6672) {
            func_L01_00439D70((*(P004E9888 *)&D_001A4BE0).m9664, &(*(P004E9888 *)&D_001A4BE0).w6672);
        }
    }
    func_L01_004E04E8();
    (*(P004E9888 *)&D_001A4BE0).b9700 = 0;
    func_00393348(35, 0, func_00393BE8, func_00393C40, func_00394620, 0, 0);
    func_L01_0041C828(3);
    if ((*(P004E9888 *)&D_001A4BE0).m3060) {
        (*(P004E9888 *)&D_001A4BE0).m3060->h52 &= 0xFFF9;
    }
    (*(P004E9888 *)&D_001A4BE0).m3060 = 0;
    if ((*(P004E9888 *)&D_001A4BE0).m3068) {
        ((void (*)(M004E9888 *))func_003C2880)((*(P004E9888 *)&D_001A4BE0).m3068);
        (*(P004E9888 *)&D_001A4BE0).m3068 = 0;
    }
    func_L01_004E1560();
    (*(P004E9888 *)&D_001A4BE0).m9664 = (*(P004E9888 *)&D_001A4BE0).m3064;
    (*(P004E9888 *)&D_001A4BE0).m3064->pos = (*(P004E9888 *)&D_001A4BE0).q128;
    (*(P004E9888 *)&D_001A4BE0).m9664->w156 = 0;
    (*(P004E9888 *)&D_001A4BE0).f3076 = 1.0f;
    func_L01_0050FED0();
    m = (*(P004E9888 *)&D_001A4BE0).m9664;
    if (m->b66 != 255) {
        (*(P004E9888 *)&D_001A4BE0).m9664->w88 = func_L01_004DFCC8(m, m->b66, m->b64, D_L01_00252880);
    }
    m = (*(P004E9888 *)&D_001A4BE0).m9664;
    (*(P004E9888 *)&D_001A4BE0).m9664->w92 = func_L01_004DFCC8(m, m->b67, m->b65, D_L01_00252E80);
    if ((*(P004E9888 *)&D_001A4BE0).w9668 != 101 || (D_L01_001D6694 != 2 && D_L01_001D6694 != 6)) {
        func_L01_005003D0(0, 1);
    }
}
/* localdecomp:end func_L01_004ED658 */

/* localdecomp:start func_L01_004ED838 */
extern void func_L01_005116A8(s32, s32);
extern void func_L01_00511618(s32, s32, f32);
extern void func_L01_00511588(s32, s32);
extern void func_L01_00511508(s32, s32, f32);
void func_L01_004ED838(s32 a0, s32 a1, f32 f12, f32 f13) {
    if (a1 != 0) {
        func_L01_005116A8(a0, a0);
        func_L01_00511618(a0, a0, f13);
    } else {
        func_L01_00511588(a0, a0);
        func_L01_00511508(a0, a0, f13);
    }
}
/* localdecomp:end func_L01_004ED838 */

/* localdecomp:start func_L01_004ED8A8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x60];
    vu0_v4 vel;
    u8 pad100[0x10];
    vu0_v4 vel2;
    u8 pad120[0xBC];
    s16 timer;
    u8 pad1DE[0x3E];
    s16 timer2;
    u8 pad21E[0x16];
    s32 blocked;
    u8 pad238[0x3F6];
    s16 f62E;
    u8 pad630[0x34];
    u8 *f664;
    u8 pad668[0xE11];
    u8 grounded;
    u8 pad147A[0x236];
    s32 camera;
    u8 pad16B4[0xF0C];
    u8 *target;
    s32 mode;
    s32 pad25C8;
    s32 state;
    u8 pad25D0[0x14];
    u8 form;
    u8 pad25E5[0x223];
    u8 *interacted;
    u8 pad280C[0x44];
    s32 active;
} Hero_004ED8A8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 direction;
    u8 *target;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 amount;
    u32 flags30;
    s32 pad34;
    u8 *owner;
    s32 pad3C;
} Contact_004ED8A8;

extern Hero_004ED8A8 D_001A4BE0_004ED8A8;
extern s32 D_L01_001D6694_004ED8A8;
extern Contact_004ED8A8 D_L01_001EEC80_004ED8A8[];
extern u8 D_00142660_004ED8A8[];
extern s16 D_001426A0_004ED8A8 __attribute__((section(".data")));
extern s32 func_L01_0041A4F0_004ED8A8(void);
extern f32 func_L01_004C93D8_004ED8A8(void);
extern f32 func_L01_004C9360_004ED8A8(f32);
extern f32 func_L01_004DFE88_004ED8A8(s32);
extern void func_L01_004E1560_004ED8A8(void);
extern void func_L01_005110E8_004ED8A8(void *, s32, f32, f32, f32);
extern void func_L01_005003D0_004ED8A8(s32, s32);
extern u8 *func_L01_00447490_004ED8A8(void *, s32, s32);
extern void func_L01_004DFEA0_004ED8A8(s32);
extern void func_L01_003F1F20_004ED8A8(s32, s32);
extern void func_L01_004F4E70_004ED8A8(s32, s32);
extern void func_L01_004ED838_004ED8A8(void *, s32, f32, f32);
extern void func_L01_00511618_004ED8A8(void *, void *, f32);

s32 func_L01_004ED8A8(s32 apply) {
    Contact_004ED8A8 *c;
    vu0_v4 move;
    u8 *other;
    s32 n;
    s32 hit;
    f32 rate;

    if (D_001A4BE0_004ED8A8.state == 20 || D_001A4BE0_004ED8A8.state == 7) {
        return 0;
    }
    if (D_001A4BE0_004ED8A8.mode == 0x74) {
        return 0;
    }
    if (D_001A4BE0_004ED8A8.mode == 0x31) {
        return 0;
    }
    if (D_001A4BE0_004ED8A8.timer != 0) {
        return 0;
    }
    if (D_L01_001D6694_004ED8A8 != 0) {
        return 0;
    }
    D_001A4BE0_004ED8A8.interacted = 0;
    if (D_001A4BE0_004ED8A8.target[0xA8] == 0xFF) {
        return 0;
    }
    c = &D_L01_001EEC80_004ED8A8[D_001A4BE0_004ED8A8.target[0xA8]];
    if (c->owner != D_001A4BE0_004ED8A8.target) {
        return 0;
    }
    if (!(c->flags & 9)) {
        return 0;
    }
    if (D_001A4BE0_004ED8A8.blocked != 0) {
        return 0;
    }
    if (c->amount != 0.0f && func_L01_0041A4F0_004ED8A8() != 0 && D_001A4BE0_004ED8A8.form != 5) {
        D_00142660_004ED8A8[0x5A] = 0;
        D_00142660_004ED8A8[0x5B] = 0;
    }
    if (func_L01_004C93D8_004ED8A8() != 0.0f && D_001A4BE0_004ED8A8.form == 0 && !(c->flags & 0x20000000)) {
        c->amount = func_L01_004C9360_004ED8A8(c->amount);
        if (c->amount == 0.0f) {
            return 0;
        }
    }
    if ((c->flags & 0x20000000) && D_001A4BE0_004ED8A8.form == 0) {
        n = D_001426A0_004ED8A8;
        if (n > 4) {
            n = 4;
        }
        if (n < 0) {
            n = 0;
        }
        c->amount /= func_L01_004DFE88_004ED8A8(n);
    }
    D_001A4BE0_004ED8A8.interacted = c->target;
    if (D_001A4BE0_004ED8A8.state == 15) {
        D_001A4BE0_004ED8A8.f664 = (u8 *)c;
        D_001A4BE0_004ED8A8.f62E = 1;
        return 0;
    }
    if (apply) {
        func_L01_004E1560_004ED8A8();
        hit = 0;
        if (c->flags30 & 1) {
            move = c->direction;
            if (c->direction.w == 5627.9248046875f) {
                hit = 1;
            }
        } else if (c->target) {
            vec_sub_ba(&move, &D_001A4BE0_004ED8A8.pos, c->target + 0x10);
        } else {
            func_L01_005110E8_004ED8A8(&move, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (D_001A4BE0_004ED8A8.form) {
        case 0:
            other = D_001A4BE0_004ED8A8.interacted;
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 || *(s16 *)(other + 0xAA) == 0x1C5F)) {
                func_L01_005003D0_004ED8A8(0x82, 1);
                return 1;
            }
            if ((D_001A4BE0_004ED8A8.mode == 1 || D_001A4BE0_004ED8A8.mode == 0x1D || D_001A4BE0_004ED8A8.camera == 2) && !(c->flags & 8)) {
                other = func_L01_00447490_004ED8A8(D_001A4BE0_004ED8A8.target, 1, 0);
                if (other) {
                    func_L01_004DFEA0_004ED8A8(*(f32 *)(other + 0x2C));
                }
                if (D_001A4BE0_004ED8A8.active == 0) {
                    func_L01_005003D0_004ED8A8(0x16, 1);
                } else {
                    func_L01_003F1F20_004ED8A8(0x12, 0);
                }
                D_001A4BE0_004ED8A8.timer = 0x40;
                if (D_001A4BE0_004ED8A8.timer2 == 0) {
                    D_001A4BE0_004ED8A8.timer2 = 15;
                }
                func_L01_004F4E70_004ED8A8(20, 0);
                return 0;
            }
            if (D_001A4BE0_004ED8A8.state == 18) {
                func_L01_005003D0_004ED8A8(0x77, 1);
            } else if (D_001A4BE0_004ED8A8.state == 17) {
                func_L01_005003D0_004ED8A8(0x78, 1);
            } else if (c->flags & 8) {
                func_L01_005003D0_004ED8A8(0x91, 1);
            } else {
                func_L01_005003D0_004ED8A8(0x16, 1);
            }
            if (D_001A4BE0_004ED8A8.mode == 0x91) {
                qzero(&move);
            } else {
                rate = 0.066000007f;
                if (D_001A4BE0_004ED8A8.grounded) {
                    rate = 0.0f;
                }
                func_L01_004ED838_004ED8A8(&move, hit, rate, 0.034000002f);
                if (hit && c->kind == 4) {
                    func_L01_00511618_004ED8A8(&move, &move, 2.0f);
                }
            }
            break;
        case 1:
            func_L01_005003D0_004ED8A8(0x42, 1);
            func_L01_004ED838_004ED8A8(&move, hit, 0.060000002f, 0.060000002f);
            break;
        case 3:
            func_L01_005003D0_004ED8A8(0x55, 1);
            func_L01_004ED838_004ED8A8(&move, hit, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&D_001A4BE0_004ED8A8.vel, &D_001A4BE0_004ED8A8.vel, &move);
        vec_add_ba(&D_001A4BE0_004ED8A8.vel2, &D_001A4BE0_004ED8A8.vel2, &move);
    } else if (D_001A4BE0_004ED8A8.timer == 0) {
        other = func_L01_00447490_004ED8A8(D_001A4BE0_004ED8A8.target, 1, 0);
        if (other) {
            func_L01_004DFEA0_004ED8A8(*(f32 *)(other + 0x2C));
        } else {
            func_L01_004DFEA0_004ED8A8(1);
        }
        D_001A4BE0_004ED8A8.timer = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L01_004ED8A8 */

/* localdecomp:start func_L01_004EDE10 */
typedef struct {
    u8 pad0[0x234];
    s32 f234;
    u8 pad238[0x25C4 - 0x238];
    s32 state;
    u8 pad25C8[0x25F2 - 0x25C8];
    u8 respawn;
    u8 pad25F3[0x25F7 - 0x25F3];
    u8 area; /* 0xFF for none */
    u8 pad25F8[0x28C9 - 0x25F8];
    u8 f28C9;
    u8 pad28CA[0x28CC - 0x28CA];
    S_4E8698o *f28CC;
} Hero_4EDE10;
typedef struct {
    u8 pad0[0x40];
    u16 h40;
    u8 pad42[0x5A - 0x42];
    u8 b5A;
    u8 b5B;
    u8 pad5C[0x78 - 0x5C];
    u16 h78;
} Stats_4EDE10;
extern u8 D_001A4BE0[];
extern s32 D_00143D70[];
extern s32 D_001D4CA0;
extern s32 D_001D545C;
extern s32 D_L01_001DFB40;        /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 D_001BBC40[][16];
extern s32 D_001C5290[][16];
extern s32 D_001D4CA8[] __attribute__((section(".sdata"))); /* deaths per area: small data to the compiler (one `la`) */
extern u8 D_00142660[];
extern void func_L01_0041A7D0(void);
extern void func_0038A238(s32);
extern void func_L01_00425A08(s32 restore);
extern void func_003C2880(S_4E8698o *a0);
extern s32 func_L01_0041A4F0(void);

/* hero_death_done: counts the death in the stats and asks the level to bring him back */
void func_L01_004EDE10(void) {
    s32 from;
    u8 area;

    D_00143D70[D_001D545C]++;
    D_001D4CA0++;
    func_L01_0041A7D0();
    if (((Hero_4EDE10 *)D_001A4BE0)->area != 0xFF) {
        if (((Hero_4EDE10 *)D_001A4BE0)->state == 0x79 || ((Hero_4EDE10 *)D_001A4BE0)->state == 0x7E) {
            from = 1500;
        } else {
            from = 750;
        }
        if (D_L01_001DFB40 >= from) {
            area = ((Hero_4EDE10 *)D_001A4BE0)->area;
            if (!(D_001BBC40[D_001D545C][area] & 0x80)) {
                D_001C5290[D_001D545C][area & 0xF]++;
            }
        }
        D_001D4CA8[((Hero_4EDE10 *)D_001A4BE0)->area & 0xF]++;
    }
    func_0038A238(13);
    if (((Hero_4EDE10 *)D_001A4BE0)->f234 != 0) {
        ((Stats_4EDE10 *)D_00142660)->h40 = ((Stats_4EDE10 *)D_00142660)->h78;
        func_L01_00425A08(0);
        ((Hero_4EDE10 *)D_001A4BE0)->f28C9 = 0;
        if (((Hero_4EDE10 *)D_001A4BE0)->f28CC != 0) {
            func_003C2880(((Hero_4EDE10 *)D_001A4BE0)->f28CC);
            ((Hero_4EDE10 *)D_001A4BE0)->f28CC = 0;
        }
    }
    if (func_L01_0041A4F0() != 0) {
        ((Stats_4EDE10 *)D_00142660)->b5A = 0;
        ((Stats_4EDE10 *)D_00142660)->b5B = 0;
    }
    ((Hero_4EDE10 *)D_001A4BE0)->respawn = 1;
}
/* localdecomp:end func_L01_004EDE10 */

/* localdecomp:start func_L01_004EDFA8 */
s32 func_L01_004EDFA8(S4EA *p) {
    if (p == 0) return 0;
    return p->t == 0x47;
}
/* localdecomp:end func_L01_004EDFA8 */

/* localdecomp:start func_L01_004EDFC8 */
extern u8 D_001A4BE0[];
extern u8 D_L01_001E2DC0[];
extern f32 D_L01_001E2A58[];
extern f32 func_L01_004F4E20(void *, s32);
extern f32 func_0038DBA0(f32 a, f32 b);
extern u8 *D_001D52FC;

s32 func_L01_004EDFC8(f32 a) {
    f32 f;

    if ((*(u32 *)(D_001D52FC + 416) & 3) != 0 ||
        ((*(G_004EAFF8 *)&D_001A4BE0).f16B0 != 0 && (*(func_004EA708_P *)&D_001A4BE0).h5172 != 0)) {
        if ((*(func_004EA708_P *)&D_001A4BE0).b9716 != 0) {
            f = func_L01_004F4E20(D_L01_001E2DC0, 0);
            f = fabs_asm(f);
        } else {
            f = func_0038DBA0((*(func_004EA708_P *)&D_001A4BE0).f152, D_L01_001E2A58[0]);
        }
        if (f < a) {
            return 0;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004EDFC8 */

/* localdecomp:start func_L01_004EE068 */
extern u8 D_001A4BE0[];
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);

void func_L01_004EE068(s32 a0) {
    switch ((*(Cap_004EE068 *)&D_001A4BE0).vehicle_mode) {
    case 0:
        (*(Cap_004EE068 *)&D_001A4BE0).top_target = 0.8f;
        (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = 0.7f;
        (*(Cap_004EE068 *)&D_001A4BE0).radius_target = 0.45f;
        break;
    case 1:
        (*(Cap_004EE068 *)&D_001A4BE0).top_target = 0.55f;
        (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = 0.45f;
        (*(Cap_004EE068 *)&D_001A4BE0).radius_target = 0.25f;
        break;
    case 3:
        (*(Cap_004EE068 *)&D_001A4BE0).top_target = 0.8f;
        (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = 0.6f;
        (*(Cap_004EE068 *)&D_001A4BE0).radius_target = 0.45f;
        break;
    }
    if ((*(Cap_004EE068 *)&D_001A4BE0).control_mode == 4) {
        if ((*(Cap_004EE068 *)&D_001A4BE0).f47C < (*(Cap_004EE068 *)&D_001A4BE0).f1B8 &&
            !(*(Cap_004EE068 *)&D_001A4BE0).f46E)
            (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = (*(Cap_004EE068 *)&D_001A4BE0).f488;
    } else if ((*(Cap_004EE068 *)&D_001A4BE0).move_state == 6) {
        (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = 0.5f;
    } else if ((*(Cap_004EE068 *)&D_001A4BE0).move_state == 4) {
        (*(Cap_004EE068 *)&D_001A4BE0).top_target = 0.3500000238418579f;
    } else if ((u32)((*(Cap_004EE068 *)&D_001A4BE0).control_mode - 17) < 2) {
        (*(Cap_004EE068 *)&D_001A4BE0).top_target = 0.0f;
        (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = 0.0f;
    } else if ((*(Cap_004EE068 *)&D_001A4BE0).f1474 && (*(Cap_004EE068 *)&D_001A4BE0).f360) {
        (*(Cap_004EE068 *)&D_001A4BE0).top_target = 0.8f;
        (*(Cap_004EE068 *)&D_001A4BE0).bottom_target = 0.9f;
    } else if ((*(Cap_004EE068 *)&D_001A4BE0).move_state == 129) {
        (*(Cap_004EE068 *)&D_001A4BE0).radius_target = 0.8f;
    } else if ((*(Cap_004EE068 *)&D_001A4BE0).move_state == 80) {
        (*(Cap_004EE068 *)&D_001A4BE0).radius_target = 0.5f;
    }
    if (a0 != 0) {
        (*(Cap_004EE068 *)&D_001A4BE0).top = (*(Cap_004EE068 *)&D_001A4BE0).top_target;
        (*(Cap_004EE068 *)&D_001A4BE0).bottom = (*(Cap_004EE068 *)&D_001A4BE0).bottom_target;
        (*(Cap_004EE068 *)&D_001A4BE0).radius = (*(Cap_004EE068 *)&D_001A4BE0).radius_target;
    }
    if (!(*(Cap_004EE068 *)&D_001A4BE0).wall_hit ||
        (*(Cap_004EE068 *)&D_001A4BE0).prev_control_mode == 18 ||
        (*(Cap_004EE068 *)&D_001A4BE0).f25E0 == 18 ||
        ((*(Cap_004EE068 *)&D_001A4BE0).vehicle_mode == 0 && (*(Cap_004EE068 *)&D_001A4BE0).bottom < 0.53f) ||
        (*(Cap_004EE068 *)&D_001A4BE0).control_mode == 17 ||
        (*(Cap_004EE068 *)&D_001A4BE0).f1476 ||
        func_0038CF38(&(*(Cap_004EE068 *)&D_001A4BE0).v260, &(*(Cap_004EE068 *)&D_001A4BE0).v80) >
            (*(Cap_004EE068 *)&D_001A4BE0).radius * 0.5f) {
        func_003C4138(&(*(Cap_004EE068 *)&D_001A4BE0).top, (*(Cap_004EE068 *)&D_001A4BE0).top_target, 0.024f);
        func_003C4138(&(*(Cap_004EE068 *)&D_001A4BE0).bottom, (*(Cap_004EE068 *)&D_001A4BE0).bottom_target, 0.024f);
        func_L01_004482A0(&(*(Cap_004EE068 *)&D_001A4BE0).radius, &(*(Cap_004EE068 *)&D_001A4BE0).radius_vel,
                          (*(Cap_004EE068 *)&D_001A4BE0).radius_target, 0.0288000014f, 0.43200004f, 0.08000000566f);
    }
}
/* localdecomp:end func_L01_004EE068 */

/* localdecomp:start func_L01_004EE388 */
extern u8 D_001A4BE0[];
extern void func_L01_004EEDD0(f32 gain, f32 damping, f32 cap, s32 a);
void func_L01_004EE388(void) {
    u8 *h = D_001A4BE0;
    *(f32 *)(h + 0x1A0) = D_L01_001E2A40.x18;
    *(s128 *)(h + 0x190) = *(s128 *)((u8 *)&D_L01_001E2A40 + 0x380);
    *(f32 *)(h + 0x1A4) = *(f32 *)(h + 0x143C);
    func_L01_004EEDD0(0.060480002f, 0.36f, 0.38397247f, 0);
    *(f32 *)(h + 0x143C) = *(f32 *)(h + 0x1A4);
}
/* localdecomp:end func_L01_004EE388 */

/* localdecomp:start func_L01_004EE400 */
extern u8 D_001A4BE0[];
extern s32 func_0038CB00(void *a0);
extern void func_L01_004EE388(void);
void func_L01_004EE400(void) {
    u8 *h = D_001A4BE0;
    u8 *g;
    f32 scale;
    *(s128 *)(h + 0x1420) = *(s128 *)(h + 0x190);
    *(f32 *)(h + 0x1438) = *(f32 *)(h + 0x1A0);
    func_0038CB00(h + 0x144C);
    func_0038CB00(h + 0x144E);
    scale = 1.0f;
    if (*(u8 *)(h + 0x25E4) == 0) {
        if (*(u8 *)(h + 0x1437) == 0) {
            *(s16 *)(h + 0x144E) = 3;
            if (*(s16 *)(h + 0x144C) != 0) {
                scale = 0.0f;
            }
        } else if (*(u8 *)(h + 0x1437) == 1) {
            *(s16 *)(h + 0x144C) = 3;
            if (*(s16 *)(h + 0x144E) != 0) {
                scale = (3.0f - (f32)*(s16 *)(h + 0x144E)) / 3.0f;
            }
        }
    }
    g = D_001A4BE0;
    *(f32 *)(g + 0x1B4) *= scale;
    func_L01_004EE388();
    *(f32 *)(g + 0x1A8) = 0.0f;
    *(f32 *)(g + 0x1A4) = 0.0f;
}
/* localdecomp:end func_L01_004EE400 */

/* localdecomp:start func_L01_004EE4E0 */
extern u8 D_001A4BE0[];


extern u8 D_001A6EC0[];
extern u8 D_001A6014[];
extern u8 *D_001D52FC;
extern s32 func_L01_00513EF0(void);
extern s32 func_0038CB00(void *a0);
extern u8 func_L01_00510E40(void);
extern f32 func_L01_004EE780(void);
extern f32 func_0038CED8(void *a0);
extern f32 func_0038D160(f32 a, f32 b);
extern void **func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern void func_L01_004F5E98(void);
extern void func_0038D328(void *a0, void *a1);
extern void func_0038D2A0(void *a0);
extern void func_0038D5B0(void *a0, void *a1);
extern void func_L01_004EE068(s32 a0);
extern void func_L01_004FE668(void);
extern void func_L01_004FE920(void);

void func_L01_004EE4E0(void) {
    void **prof;
    s32 pad;
    u8 *pl;
    func_004EA708_P *q;
    s32 t;

    *(s128 *)D_001A6EC0 = *(s128 *)(D_001A6EC0 - 8800);
    if ((*(u32 *)(D_001D52FC + 416) & 3) && func_L01_00513EF0() == 0) {
        q = (func_004EA708_P *)(D_001A6EC0 - 8928);
        if (q->h5172 <= 0) {
            q->h5172 = 1;
        }
    } else {
        func_0038CB00(D_001A6014);
    }
    if ((*(func_004EA708_P *)&D_001A4BE0).w9668 == 16) {
        (*(func_004EA708_P *)&D_001A4BE0).h5172 = 0;
    }
    (*(func_004EA708_P *)&D_001A4BE0).b9716 = func_L01_00510E40();
    (*(func_004EA708_P *)&D_001A4BE0).w656 = 0;
    (*(func_004EA708_P *)&D_001A4BE0).f8800 = *(f32 *)(D_001D52FC + 264);
    (*(func_004EA708_P *)&D_001A4BE0).f8804 = -*(f32 *)(D_001D52FC + 268);
    (*(func_004EA708_P *)&D_001A4BE0).f10300 = func_L01_004EE780();
    if (func_0038CED8(&(*(func_004EA708_P *)&D_001A4BE0).f8800) < 0.25f) {
        pl = D_001D52FC;
        t = ((*(s32 *)(pl + 432) >> 13) & 1) - ((*(s32 *)(pl + 432) >> 15) & 1);
        (*(func_004EA708_P *)&D_001A4BE0).f8800 = (f32)t;
        t = (*(s32 *)(pl + 432) >> 14) & 1;
        (*(func_004EA708_P *)&D_001A4BE0).f8804 = (f32)((*(s32 *)(pl + 432) & 0x1000) ? 1 - t : -t);
    }
    (*(func_004EA708_P *)&D_001A4BE0).f10296 = func_L01_004EE780();
    (*(func_004EA708_P *)&D_001A4BE0).f10304 = func_0038D160((*(func_004EA708_P *)&D_001A4BE0).f8800, (*(func_004EA708_P *)&D_001A4BE0).f8804);
    prof = func_L01_0043B568(7791, 0, 12);
    if (prof != 0) {
        ((void (*)(void))prof[1])();
    }
    func_L01_004F5E98();
    (*(func_004EA708_P *)&D_001A4BE0).fhist[(*(func_004EA708_P *)&D_001A4BE0).w9964] = (*(func_004EA708_P *)&D_001A4BE0).f152;
    (*(func_004EA708_P *)&D_001A4BE0).w9964 = ((*(func_004EA708_P *)&D_001A4BE0).w9964 + 1) % 32;
    if (++(*(func_004EA708_P *)&D_001A4BE0).w9968 > 32) {
        (*(func_004EA708_P *)&D_001A4BE0).w9968 = 32;
    }
    (*(func_004EA708_P *)&D_001A4BE0).hist[(*(func_004EA708_P *)&D_001A4BE0).w9972] = (*(func_004EA708_P *)&D_001A4BE0).v128;
    (*(func_004EA708_P *)&D_001A4BE0).w9972 = ((*(func_004EA708_P *)&D_001A4BE0).w9972 + 1) % 32;
    if (++(*(func_004EA708_P *)&D_001A4BE0).w9976 > 32) {
        (*(func_004EA708_P *)&D_001A4BE0).w9976 = 32;
    }
    func_0038D328(&(*(func_004EA708_P *)&D_001A4BE0), (*(func_004EA708_P *)&D_001A4BE0).v144);
    func_0038D2A0((*(func_004EA708_P *)&D_001A4BE0).v64);
    func_0038D5B0((*(func_004EA708_P *)&D_001A4BE0).v64, &(*(func_004EA708_P *)&D_001A4BE0));
    func_L01_004EE068(0);
    func_L01_004FE668();
    func_L01_004FE920();
    if (prof != 0) {
        ((void (*)(void))prof[2])();
    }
}
/* localdecomp:end func_L01_004EE4E0 */

/* localdecomp:start func_L01_004EE780 */
extern u8 D_001A4BE0[];
extern f32 func_0038CEA8(void *);
f32 func_L01_004EE780(void) {
    u8 *p = D_001A4BE0;
    f32 a = fabs_asm(*(f32 *)(p + 8800));
    f32 b = fabs_asm(*(f32 *)(p + 8804));
    f32 m;
    f32 r;

    if (b < a) m = a; else m = b;
    r = (m + func_0038CEA8(p + 8800)) * 0.5f;
    if (1.0f < r) r = 1.0f;
    return r;
}
/* localdecomp:end func_L01_004EE780 */

/* localdecomp:start func_L01_004EE7F8 */
int func_L01_004EE7F8(f32 value)
{
    Interval_004EE7F8 *root = (Interval_004EE7F8 *)D_001A4BE0;
    if (value < root->plane) {
        if (root->plane - value <= root->depth)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004EE7F8 */

/* localdecomp:start func_L01_004EE838 */
extern u8 D_001A4BE0[];
void func_L01_004EE838(void) {
    (*(S_004EAA60 *)&D_001A4BE0).a = 0;
    (*(S_004EAA60 *)&D_001A4BE0).b = 0;
}
/* localdecomp:end func_L01_004EE838 */

/* localdecomp:start func_L01_004EE850 */
extern u8 D_001A4BE0[];
extern S_4E56A8q D_L01_001E2A40;
extern f32 func_0038CED8(void *a0);
extern f32 func_0038D160(f32 a, f32 b);
extern f32 func_0038DBA0(f32 a, f32 b);
extern f32 func_0038DAB8(f32 a, f32 b);
extern f32 func_L01_00510CE8(void);
extern void func_L01_0040E408(void *a0, void *a1, f32 len);
extern void func_0038D000(void *a0, void *a1, void *a2);
extern void func_L01_00511508(s32, s32, f32);
extern void func_0038CF68(void *, s32, float);
extern s32 func_L01_004606E8(s32, s32, s32, s32);

typedef struct H_4EE850 {
    u8 pad0[0x98];
    f32 f152;
    u8 pad9C[0x190 - 0x9C];
    S_4E56A8vec move;
    f32 move_angle;
    u8 pad1A4[0x1B0 - 0x1A4];
    f32 target_speed;
    u8 pad1B4[0x1434 - 0x1B4];
    s16 h5172;
    u8 strafe_back;
    u8 strafe_side;
    u8 pad1438[0x16B0 - 0x1438];
    s32 f16B0;
    u8 pad16B4[0x2260 - 0x16B4];
    f32 stick_x;
    f32 stick_y;
    u8 pad2268[0x25C0 - 0x2268];
    u8 *res25C0;
    u8 pad25C4[0x25F4 - 0x25C4];
    u8 strafing;
    u8 pad25F5[0x2838 - 0x25F5];
    f32 stick_mag;
} H_4EE850;

/* hero_stick_move: turns the stick into the move angle (0x1A0), the target speed (0x1B0) and
 * the move vector (0x190), and while strafing sorts it into a side. mode 1 zeroes an axis
 * under 0.12 while the other is over 0.7. */
void func_L01_004EE850(f32 max_speed, s32 mode) {
    S_4E56A8vec stick;
    S_4E56A8vec one;
    f32 len;
    f32 angle;
    s32 side;
    f32 a;
    f32 nx;
    f32 zero;
    f32 oy;
    f32 ox;

    stick.x = (*(H_4EE850 *)&D_001A4BE0).stick_x;
    stick.y = -(*(H_4EE850 *)&D_001A4BE0).stick_y;
    if (mode == 1) {
        if (fabs_asm(stick.y) > 0.7f && fabs_asm(stick.x) < 0.12f) {
            stick.x = 0.0f;
        }
        if (fabs_asm(stick.x) > 0.7f && fabs_asm(stick.y) < 0.12f) {
            stick.y = 0.0f;
        }
    }
    len = func_0038CED8(&stick);
    if (1.0f < len) {
        func_L01_0040E408(&stick, &stick, len);
    }
    if (stick.x == 0.0f && stick.y == 0.0f) {
        (*(H_4EE850 *)&D_001A4BE0).target_speed = 0.0f;
        if ((*(H_4EE850 *)&D_001A4BE0).strafing) {
            (*(H_4EE850 *)&D_001A4BE0).move_angle = func_L01_00510CE8();
        } else {
            (*(H_4EE850 *)&D_001A4BE0).move_angle = (*(H_4EE850 *)&D_001A4BE0).f152;
        }
        *(s128 *)&one = 0;
        one.x = 1.0f;
        func_0038D000(&(*(H_4EE850 *)&D_001A4BE0).move, &one,
                      (*(H_4EE850 *)&D_001A4BE0).res25C0 + 0xC0);
        return;
    }
    angle = func_0038D160(-stick.y, -stick.x);
    (*(H_4EE850 *)&D_001A4BE0).move_angle = angle;
    if ((*(H_4EE850 *)&D_001A4BE0).h5172 != 0 ||
        ((*(H_4EE850 *)&D_001A4BE0).f16B0 == 1 && func_L01_004606E8(40, 2, 0, 0) != 0)) {
        side = 2;
        a = func_0038D160(stick.x, stick.y);
        if (func_0038DBA0(a, 1.5707964f) < 0.78539819f) {
            side = 3;
        } else if (func_0038DBA0(a, 0.0f) < 0.78539819f) {
            side = 1;
        } else if (func_0038DBA0(a, 3.1415927f) < 0.78539819f) {
            side = 0;
        }
        (*(H_4EE850 *)&D_001A4BE0).strafe_side = side;
        if (side == 3 && 0.15f < (*(H_4EE850 *)&D_001A4BE0).stick_mag) {
            (*(H_4EE850 *)&D_001A4BE0).strafe_back = 1;
        } else {
            (*(H_4EE850 *)&D_001A4BE0).strafe_back = 0;
        }
    }
    zero = 0.0f;
    (*(H_4EE850 *)&D_001A4BE0).move_angle =
        func_0038DAB8((*(H_4EE850 *)&D_001A4BE0).move_angle, D_L01_001E2A40.x18);
    ox = stick.x;
    oy = stick.y;
    stick.y = -ox;
    stick.x = -oy;
    stick.w = zero;
    stick.z = zero;
    func_0038D000(&(*(H_4EE850 *)&D_001A4BE0).move, &stick, (u8 *)&D_L01_001E2A40 + 0x380);
    func_L01_00511508((s32)&(*(H_4EE850 *)&D_001A4BE0).move,
                      (s32)&(*(H_4EE850 *)&D_001A4BE0).move, zero);
    func_0038CF68(&(*(H_4EE850 *)&D_001A4BE0).move, (s32)&(*(H_4EE850 *)&D_001A4BE0).move, 1.0f);
    (*(H_4EE850 *)&D_001A4BE0).target_speed = max_speed * func_0038CED8(&stick);
}
/* localdecomp:end func_L01_004EE850 */

/* localdecomp:start func_L01_004EEBA8 */
extern u8 D_001A4BE0[];
extern s32 D_001D545C;
extern f32 D_L01_001DBE18;
extern void func_L01_004EE850(f32 max_speed, s32 mode);
void func_L01_004EEBA8(void) {
    u8 *h;
    func_L01_004EE850(1.0f, 0);
    h = D_001A4BE0;
    if (0.0f < *(f32 *)(h + 0x1B0)) {
        *(f32 *)(h + 0x1B0) = D_L01_001DBE18 * 0.020000001f * *(f32 *)(h + 0x2838);
    }
    if (D_001D545C == 0x15 && *(u8 *)(h + 0x1479) != 0) {
        *(f32 *)(h + 0x1B0) *= 0.85f;
    }
    h = D_001A4BE0;
    if (*(s32 *)(h + 0x25C4) == 0x75) {
        *(f32 *)(h + 0x1B0) *= 0.8f;
        if (*(f32 *)(h + 0x1B0) < 0.050000004f) {
            *(f32 *)(h + 0x1B0) = 0.050000004f;
        }
    }
}
/* localdecomp:end func_L01_004EEBA8 */

/* localdecomp:start func_L01_004EEC98 */
extern void func_0038D328(void *a0, void *a1);

extern Vec4 D_001A4C70[4];
extern void func_0038D640(Vec4 *, Vec4 *, Vec4 *);
extern void func_003C48A8(Vec4 *, Vec4 *);

void func_L01_004EEC98(f32 x, f32 y, f32 z) {
    Vec4 v;
    Vec4 m1[4];
    Vec4 m2[4];

    v.f[0] = x;
    v.f[1] = y;
    v.f[2] = z;
    ((void (*)(Vec4 *, Vec4 *))func_0038D328)(m1, &v);
    ((void (*)(Vec4 *, Vec4 *))func_0038D328)(m2, D_001A4C70);
    func_0038D640(m2, m2, m1);
    func_003C48A8(m2, D_001A4C70);
}
/* localdecomp:end func_L01_004EEC98 */

/* localdecomp:start func_L01_004EED18 */

extern u8 D_001A4D70[];

extern void func_0038D028(Vec4 *out, void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_L01_00448728(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);
extern void func_L01_004EEC98(f32 a, f32 b, f32 c);

void func_L01_004EED18(void *arg, f32 a, f32 b, f32 c) {
    Vec4 v;
    f32 out;
    f32 angle;
    u8 *base = D_001A4D70;
    f32 zero = 0.0f;
    func_0038D028(&v, base, base - 336);
    angle = func_0038D160(v.f[0], v.f[1]);
    out = zero;
    *(f32 *)(base + 24) = func_L01_00448728(&out, base + 20, arg, angle, a, b, c);
    func_L01_004EEC98(zero, zero, out);
}
/* localdecomp:end func_L01_004EED18 */

/* localdecomp:start func_L01_004EEDD0 */
extern f32 func_L01_00448728(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);
extern void func_L01_004EED18(void *arg, f32 a, f32 b, f32 c);
extern u8 D_001A4BE0[];
extern s32 func_L01_004606E8(s32, s32, s32, s32);


void func_L01_004EEDD0(f32 x, f32 y, f32 z, s32 a) {
    G_004EAFF8 *g;
    G_004EAFF8 *h;
    h = &(*(G_004EAFF8 *)&D_001A4BE0);
    if (h->f16B0 == 1) {
        if (h->f25E9 != 0 || func_L01_004606E8(40, 2, 0, 0) != 0) {
            x *= 3.0f;
            z *= 3.0f;
        }
    }
    g = &(*(G_004EAFF8 *)&D_001A4BE0);
    if (g->f25F4 != 0) {
        ((void (*)(f32, f32, f32, s32))func_L01_004EED18)(x, y, z, a);
    } else {
        g->f1A8 = ((f32 (*)(void *, void *, f32, f32, f32, f32, s32))func_L01_00448728)(g->f98, g->f1A4, g->f1A0, x, y, z, a);
    }
}
/* localdecomp:end func_L01_004EEDD0 */

LINKER_REMNANT("asm/levels", func_L01_004EEEB8);

/* localdecomp:start func_L01_004EEEC0 */
extern u8 D_001A4BE0[];
extern void func_L01_004EEDD0(f32 x, f32 y, f32 z, s32 a);

void func_L01_004EEEC0(void)
{
    float speed = ((MovementView_004EEEC0 *)D_001A4BE0)->speed;
    float first;
    float second;
    float third;
    if (speed == 1.0f) {
        first = 0.0316800028f;
    } else {
        first = speed * 0.0288000014f;
        if (first > 0.0316800028f)
            first = 0.0316800028f;
        if (first < 0.0144000007f)
            first = 0.0144000007f;
    }
    if (((MovementView_004EEEC0 *)D_001A4BE0)->speed == 1.0f) {
        third = 0.111701079f;
    } else {
        third = speed * 0.0767944903f;
        if (third > 0.111701079f)
            third = 0.111701079f;
        if (third < 0.038397245f)
            third = 0.038397245f;
    }
    second = 0.388800025f;
    if (((MovementView_004EEEC0 *)D_001A4BE0)->alternate) {
        first = 0.050400004f;
        third = 0.233874128f;
    }
    switch (func_L01_004E9238(0)) {
    case 16:
    case 17:
    case 39:
    case 47:
        if (((MovementView_004EEEC0 *)D_001A4BE0)->special && !((MovementView_004EEEC0 *)D_001A4BE0)->alternate) {
            if (speed > 0.95f) {
                first = 0.0244800021f;
                second = 0.259200007f;
                third = 0.174532936f;
            } else {
                first = speed * 0.01296f;
                second = 0.216000021f;
                third = speed * 0.094247788f;
            }
        }
        break;
    default:
        break;
    }
    func_L01_004EEDD0(first, second, third, 0);
}
/* localdecomp:end func_L01_004EEEC0 */

/* localdecomp:start func_L01_004EF128 */
extern u8 D_001A4BE0[];
extern f32 func_003C4138(f32 *, f32, f32);
void func_L01_004EF128(f32 accel, f32 decel) {
    u8 *h = D_001A4BE0;
    if (*(f32 *)(h + 0x1B4) < *(f32 *)(h + 0x1B0)) {
        func_003C4138((f32 *)(h + 0x1B4), *(f32 *)(h + 0x1B0), accel);
    } else {
        func_003C4138((f32 *)(h + 0x1B4), *(f32 *)(h + 0x1B0), decel);
    }
}
/* localdecomp:end func_L01_004EF128 */

/* localdecomp:start func_L01_004EF178 */
extern u8 D_001A4BE0[];
extern char D_001A4CD0[];
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_00382760(void *, f32, f32, f32);
void func_L01_004EF178(f32 yaw) {
    u8 *h = D_001A4BE0;
    Vec4 out;
    f32 ang = *(f32 *)(h + 0x98);
    f32 speed;
    if (yaw <= 3.1415927f) {
        ang = yaw;
    }
    speed = *(f32 *)(h + 0x1B4);
    if (*(u8 *)(h + 0x25F4)) {
        Vec4 v;
        f32 z = 0.0f;
        v.f[0] = func_0038D098(z) * speed;
        v.f[1] = func_0038D0B0(z) * speed;
        v.f[2] = z;
        func_0038D028(&v, &v, h);
        out.q = v.q;
    } else {
        func_00382760(&out, speed, ang, *(f32 *)(h + 0x344));
    }
    *(u128_t *)D_001A4CD0 = out.q;
}
/* localdecomp:end func_L01_004EF178 */

/* localdecomp:start func_L01_004EF238 */
extern char D_001A4CD0[];
extern void func_0038CF68(void *, s32, float);
void func_L01_004EF238(s32 a0) {
    char *p = D_001A4CD0;
    func_0038CF68(p, a0, *(float *)(p + 196));
}
/* localdecomp:end func_L01_004EF238 */

/* localdecomp:start func_L01_004EF268 */
#include "vu0.h"
extern u8 D_001A4BE0[];
void func_L01_004EF268(void) {
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    Vec4 v;
    u8 *h = D_001A4BE0;
    f32 dot;
    if (*(s16 *)(h + 0x36E) != 0 &&
        *(f32 *)(h + 0x33C) < 0.15f &&
        *(f32 *)(h + 0x118) > 0.0f &&
        h[0x2A7] != 0 &&
        *(f32 *)(h + 0x258) > 0.0f) {
        f32 len = func_0038CED8(h + 0x250);
        if (func_0038D160(*(f32 *)(h + 0x258), len) >= 0.87266463f) {
            v.q = *(u128_t *)(h + 0x250);
            v.f[2] = 0.0f;
            func_0012FE98(&v, &v);
            dot = -*(f32 *)(h + 0xF0) * v.f[0] - *(f32 *)(h + 0xF4) * v.f[1];
            if (dot > 0.0f) {
                func_0038CE20(&v, &v, dot);
                vec_add_ab(h + 0xF0, h + 0xF0, &v);
                *(f32 *)(h + 0xF8) -= 0.0432f;
            }
        }
    }
}

/* localdecomp:end func_L01_004EF268 */
