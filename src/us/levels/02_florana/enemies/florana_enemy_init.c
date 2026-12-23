#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_0034C308 (src/levels/02_florana/L02_003484D8.c) */
#include "vu0.h"
typedef struct FloranaVec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) FloranaVec4;
typedef struct FloranaEnemyMoby FloranaEnemyMoby;
typedef struct FloranaEnemyVars FloranaEnemyVars;
typedef struct FloranaEnemyMobyClass {
    u8 pad0[0x10];
    s32 i010;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} FloranaEnemyMobyClass;
struct FloranaEnemyMoby {
     u8 pad0[0x10];
     FloranaVec4 pos;
     u8 b020;
     u8 pad21[3];
     FloranaEnemyMobyClass *p024;
     u8 pad28[0x34 - 0x28];
     union { u16 H; u8 b; } u34;
     u8 pad36[0x42 - 0x36];
     u8 b042;
     u8 b043;
     u8 pad44[0x60 - 0x44];
     u8 b060;
     u8 pad61[0x68 - 0x61];
     FloranaEnemyVars *pv;
     u8 pad6C[0x94 - 0x6C];
     u8 b094;
     u8 b095;
     u8 pad96[2];
     s32 i098;
     u8 pad9C[0xA8 - 0x9C];
     u8 bA8;
     u8 padA9;
     u16 HAA;
     u8 padAC[0xBC - 0xAC];
     u8 bBC;
     u8 padBD[3];
     FloranaVec4 vC0;
     FloranaVec4 vD0;
     FloranaVec4 vE0;
     s32 iF0;
     s32 iF4;
     f32 fF8;
     u8 padFC[4];
};
struct FloranaEnemyVars {
     u8 pad0[0x40];
     f32 f040;
     u8 b044;
     u8 pad45[0x5F - 0x45];
     u8 b05F;
     u8 pad60[0x78 - 0x60];
     f32 f078;
     f32 f07C;
     f32 f080;
     u8 pad84[0x98 - 0x84];
     f32 f098;
     u8 pad9C[0xA4 - 0x9C];
     f32 f0A4;
     s32 i0A8;
     u8 padAC[0x120 - 0xAC];
     f32 f120;
     u8 pad124[0x160 - 0x124];
     u8 x160[0x17B - 0x160];
     u8 b17B;
     u8 pad17C[0x220 - 0x17C];
     FloranaVec4 v220;
     FloranaEnemyMoby *m230;
     s16 h234;
     u8 pad236[0x2D0 - 0x236];
     s32 i2D0;
     u8 pad2D4[2];
     s16 h2D6;
     s32 i2D8;
     s32 i2DC;
     FloranaEnemyMoby *m2E0;
     u8 pad2E4[0x958 - 0x2E4];
     f32 f958;
     u8 pad95C[0x9D8 - 0x95C];
     f32 f9D8;
     u8 pad9DC[0x9F0 - 0x9DC];
     FloranaVec4 v9F0;
     FloranaVec4 vA00;
     FloranaVec4 vA10;
     s32 iA20;
     u8 xA24[8];
     s32 iA2C;
     s32 iA30;
     u8 padA34[4];
     s32 iA38;
     f32 fA3C;
     u8 padA40[4];
     s32 iA44;
     s32 iA48;
     s32 iA4C;
     s32 iA50;
     s32 iA54;
     s32 iA58;
     s32 iA5C;
     s32 iA60;
     s32 iA64;
     s32 iA68;
     u8 padA6C[4];
     s32 iA70;
     s32 iA74;
     s32 iA78;
     u8 padA7C[4];
     FloranaVec4 vA80;
     FloranaVec4 vA90;
     FloranaVec4 vAA0;
     u8 padAB0[0x10];
     s32 iAC0;
     u8 padAC4[0xAD0 - 0xAC4];
     FloranaEnemyMoby *mAD0;
     u8 padAD4[0xAF0 - 0xAD4];
     FloranaVec4 vAF0;
     s32 iB00;
     s32 iB04;
     s32 iB08;
     s32 iB0C;
     u8 padB10[4];
     u8 *pB14;
     s32 iB18;
     s32 iB1C;
     u8 padB20[4];
     s32 iB24;
};
extern FloranaEnemyMoby *moby_array_base_l02_us;
extern f32 D_L02_001DCFB0_0034B348;
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
s32 florana_enemy_init(void *);
void moby_attach_to_joint(void *, void *, s32, s32);

/* localdecomp:start func_L02_0034B348 */
typedef struct S_0034C308 {
    u8 pad0[0x30];
    /* 0x030 */ f32 f30;
    /* 0x034 */ s16 h34;
    u8 pad36[0x3];
    /* 0x039 */ u8 b39;
    u8 pad3A[0x4];
    /* 0x03E */ u8 b3E;
    /* 0x03F */ u8 b3F;
    /* 0x040 */ f32 f40;
    u8 pad44[0x14];
    /* 0x058 */ u8 b58;
    u8 pad59[0x1];
    /* 0x05A */ u8 b5A;
    u8 pad5B[0x15];
    /* 0x070 */ f32 f70;
    /* 0x074 */ f32 f74;
    /* 0x078 */ f32 f78;
    /* 0x07C */ f32 f7C;
    /* 0x080 */ f32 f80;
    u8 pad84[0x18];
    /* 0x09C */ f32 f9C;
    /* 0x0A0 */ f32 fA0;
    /* 0x0A4 */ f32 fA4;
    u8 padA8[0x4];
    /* 0x0AC */ s32 iAC;
    u8 padB0[0x8];
    /* 0x0B8 */ void *pB8;
    /* 0x0BC */ void *pBC;
    u8 padC0[0xB0];
    /* 0x170 */ u8 b170;
    /* 0x171 */ u8 b171;
    /* 0x172 */ u8 b172;
    u8 pad173[0x3];
    /* 0x176 */ u8 b176;
    u8 pad177[0x5];
    /* 0x17C */ f32 f17C;
    /* 0x180 */ f32 f180;
    /* 0x184 */ f32 f184;
    /* 0x188 */ f32 f188;
    /* 0x18C */ f32 f18C;
    /* 0x190 */ f32 f190;
    /* 0x194 */ f32 f194;
    u8 pad198[0x4];
    /* 0x19C */ f32 f19C;
    u8 pad1A0[0x8];
    /* 0x1A8 */ u8 b1A8;
    u8 pad1A9[0x23];
    /* 0x1CC */ u8 b1CC;
    /* 0x1CD */ u8 b1CD;
    u8 pad1CE[0x4];
    /* 0x1D2 */ u8 b1D2;
    /* 0x1D3 */ u8 b1D3;
    u8 pad1D4[0x4];
    /* 0x1D8 */ u8 b1D8;
    /* 0x1D9 */ u8 b1D9;
    /* 0x1DA */ u8 b1DA;
    /* 0x1DB */ u8 b1DB;
    u8 pad1DC[0x104];
    /* 0x2E0 */ u8 *m2E0;
    u8 pad2E4[0x60C];
    /* 0x8F0 */ u8 x8F0[0x80];
    /* 0x970 */ u8 x970[0x10];
    u8 pad980[0x80];
    /* 0xA00 */ vu0_v4 vA00;
    u8 padA10[0x20];
    /* 0xA30 */ s32 iA30;
    /* 0xA34 */ s32 iA34;
    u8 padA38[0x1C];
    /* 0xA54 */ s32 iA54;
    /* 0xA58 */ s32 iA58;
    u8 padA5C[0x4];
    /* 0xA60 */ s32 iA60;
    u8 padA64[0x10];
    /* 0xA74 */ s32 iA74;
    /* 0xA78 */ s32 iA78;
    u8 padA7C[0x94];
    /* 0xB10 */ s32 iB10;
    /* 0xB14 */ u8 *pB14;
    u8 padB18[0x8];
    /* 0xB20 */ s32 iB20;
} S_0034C308;

extern void *func_003BCFB0(s32, s32);
extern void moby_follow_parent(void *, void *);
extern u8 coll_hit_point_florana_us[];
__asm__(".extern D_L02_001E80E0, 16");
__asm__(".extern D_L02_001DCFB0_0034B348, 4");

s32 florana_enemy_init(void *arg) {
    u8 *o = arg;
    S_0034C308 *p = *(S_0034C308 **)(o + 0x68);
    vu0_v4 v;
    f32 a;

    if (func_0037E1D8(2) != 0) *(u16 *)(o + 0x34) |= 0x8000;
    if (p->iB10 != -1) {
        p->pB14 = (u8 *)moby_array_base_l02_us + (p->iB10 << 8);
        *(u16 *)(p->pB14 + 0x34) |= 0x41;
        *(u16 *)(p->pB14 + 0x34) &= 0xEFFF;
        *(s32 *)(p->pB14 + 0x98) = 0;
        moby_sounds_stop(p->pB14, 1);
    }
    p->vA00 = *(vu0_v4 *)(o + 0x10);
    p->b170 = 0x1E;
    p->b1A8 = 3;
    p->b171 = 0x18;
    p->b172 = 0x18;
    p->b176 = 0x1A;
    p->b1D2 = 9;
    a = 1.0f;
    p->f190 = 0.5f;
    p->f194 = 0.75f;
    p->f19C = 0.15f;
    p->b1D8 = 2;
    p->b1DB = 0x16;
    p->b1CC = 8;
    p->b1D3 = 0x10;
    p->b1CD = 0x10;
    p->f17C = 0.25f;
    p->f184 = 0.0069444445f;
    p->f188 = 0.009722223f;
    p->f18C = 0.00055555557f;
    p->f70 = 0.6f;
    p->f74 = 0.25f;
    p->f78 = 0.4f;
    p->fA4 = 0.1f;
    p->f80 = 1.4835298f;
    p->fA0 = 0.34906584f;
    p->f9C = 0.0027222224f;
    p->pB8 = p->x970;
    p->pBC = p->x8F0;
    p->f180 = 0.016666668f;
    p->b1D9 = 0;
    p->b1DA = 0;
    p->f7C = a;
    p->iAC = p->iB20;
    walker_set_params(o, 0.011111111f, D_L02_001DCFB0_0034B348 * 0.016666668f, 0.0069813174f, 0.20943953f);
    p->b58 = 0x14;
    p->b5A = 0xE;
    *(u16 *)(o + 0x7C) = 1 << func_0037E1D8(3);
    if (p->h34 == 0) {
        p->h34 = 4;
        p->f30 = 4.0f;
    }
    p->f40 = a;
    p->b39 = 1;
    p->b3F = 0;
    p->b3E = 1;
    p->m2E0 = func_003BCFB0(0x175C, 0x80);
    moby_follow_parent(p->m2E0, o);
    *(void **)(p->m2E0 + 0xB8) = o;
    moby_attach_to_joint(o, p->m2E0, 0, 0);
    *(u16 *)(p->m2E0 + 0x32) = *(u16 *)(o + 0x32);
    moby_set_state(o, 4, 0);
    if (o[0x43] != 5) func_003BE4F0(o, 5, func_0037E208(0, 10), 0);
    if (p->iA30 != -1) {
        p->iA34 = 1;
        if (p->iA74 == -1) p->iA78 = 0;
    }
    if (p->iA34 != 0) {
        s32 r;
        moby_set_state(o, 1, -1);
        r = func_0037E208(1, 4) * 3;
        if (o[0x43] != 0x1C) func_003BE4F0(o, 0x1C, r, func_0037E208(0, 10));
    }
    if (p->iA54 != -1) {
        moby_set_state(o, 5, -1);
        if (o[0x43] != 5) func_003BE4F0(o, 5, func_0037E208(0, 10), 0);
    }
    if (p->iA60 != 0) {
        if (o[0x43] != 0xD) func_003BE4F0(o, 0xD, 0, 0);
        moby_set_state(o, 0x17, -1);
        func_00388830(&v, o + 0xE0, -1.0f);
        vec_add_ab(&v, &v, o + 0x10);
        if (func_003CE740(o + 0x10, &v, 0, o, 0) != 0) *(vu0_v4 *)(o + 0x10) = *(vu0_v4 *)coll_hit_point_florana_us;
    }
    if (p->iA58 != 0) {
        *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(o + 0x98) = 0;
        moby_sounds_stop(o, 1);
        moby_set_state(o, 0x1A, -1);
    }
    return 0;
}
/* localdecomp:end func_L02_0034B348 */
