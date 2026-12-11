#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
    u8 pad8[8];
    void (*f10)(u8 *);
} Tbl_003A5118;
typedef struct {
    u8 pad0[576];
    s32 f240;
    u8 pad244[284];
    s32 ids[10];
    u8 pad388[32];
    s32 f3A8;
} Vars_003A5118;
typedef struct {
    u8 pad0[104];
    Vars_003A5118 *vars;
} Obj_003A5118;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    u8 p10[0x30];
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    u8 p50[0x18];
    s32 x68;
    s32 x6C;
    u8 p70[0x64];
    s32 xD4;
} S_3A68C0;
typedef struct {
    u8 p0[0xB2];
    u16 xB2;
} O_3A68C0;
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} T_3A68C0;
typedef struct {
    u8 pad0[150];
    u16 timer;
} Obj003A7510;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128_3A7C18 __attribute__((mode(TI)));
typedef struct {
    s128_3A7C18 q0;
    u8 *parent;
    f32 f14;
    int f18;
    f32 f1C;
    f32 f20;
} V_3A7C18;
typedef int u128_003A9A80 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x64];
    u8 *w64;
} Moby_003A9A80;
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
typedef struct {
    int x0;
    int x4;
    u8 pad[0x10];
} S_3A9AC0a;
typedef struct {
    int x0;
    int x4;
    u8 pad[0x28];
} S_3A9AC0b;
typedef struct {
    u8 pad[0x24];
    int n;
    S_3A9AC0b *p;
    u8 pad2[4];
} S_3A9AC0c;
typedef struct {
    u8 pad[8];
    int n8;
    S_3A9AC0a *pC;
    u8 pad2[0x34 - 0x10];
    int n34;
    S_3A9AC0c *p38;
} S_3A9AC0d;
typedef struct {
    u8 pad[0xD0];
    u8 bD0;
    u8 pad2[0xDC - 0xD1];
    S_3A9AC0m *mDC;
} S_3A9AC0e;
typedef struct {
    u8 pad[0x64];
    S_3A9AC0m *m;
    S_3A9AC0d *d;
    u8 pad2[0xBA0 - 0x6C];
    u8 xBA0[0xC48 - 0xBA0];
    int xC48;
    u8 pad3[0xD1C - 0xC4C];
    int xD1C;
} S_3A9AC0o;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_003AB448;

typedef struct {
    u8 pad0[0x60];
    s32 group;
} G_003AADB8;

/* localdecomp:start func_L01_003A4970 */
#include "vu0.h"
#define MU8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define MU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define MS32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MF32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define MPTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } Grp_003A4970;
typedef struct { s32 count; u8 p4[0x1C]; Grp_003A4970 recs[1]; } Hdr_003A4970;
typedef struct { u8 b[0x30]; vu0_v4 pos; u8 b40[0x40]; } Rec_003A4970;
typedef union { u8 b[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; f32 f[0x100]; u8 *ptr[0x100]; } V_003A4970;
typedef struct { void (*f0)(u8 *, void *); } Tbl_003A4970;
extern u8 D_001426E0[];
extern u8 D_001A30B0[];
extern s32 D_001D545C;
extern u8 D_L01_001D66B0[8];
extern Hdr_003A4970 *D_L01_001DFC4C;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0100;
extern u8 *D_L01_0021F6C0[];
extern s32 D_L01_001DE2B8;
__asm__(".extern D_L01_001DE2B8, 4");
extern s32 func_L01_003A62F8(u8 *);
extern void func_L01_003A6898(Obj_003A5118 *, s32);
extern void func_L01_003A6990(void *);
extern void func_L01_003A6AC0(u8 *);
extern u8 *func_L01_003A8CF0(u8 *, Vec4 *, Vec4 *, f32);
extern u8 *func_L01_003A93A0(u8 *, s128_3A7C18 *, s128_3A7C18 *, int, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0038CAD0(s32 *);
extern s32 func_0038CB00(s32 *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(u8 *, Vec4 *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern Tbl_003A5118 *func_L01_0043B548(s32, s32);
extern f32 *func_00382348(u8 *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(S_3A9AC0m *, int, int);
extern f32 func_003C3BE8(f32, f32, f32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_00446058(void *, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(u8 *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(void *, s32);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_004AA7E8(S_3A9AC0m *, int);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);

#define GRP(i) (&D_L01_001DFC4C->recs[i])

void func_L01_003A4970(u8 *m) {
    V_003A4970 *pv = (V_003A4970 *)MPTR(m, 0x68);
    s32 color;
    s32 st;
    s32 h;
    s32 flag;
    u8 *p;
    f32 *r;
    s32 *path;
    f32 d;
    f32 a;
    f32 rr;
    s32 id;
    s32 i;
    u8 *e;
    s32 k;
    vu0_v4 *dst;
    vu0_v4 *pos;
    Tbl_003A4970 *t;
    S_3A9AC0e *ee;
    s32 *ids;
    s32 j;
    u8 *o;

    if (func_L01_003A62F8(m) != 0) {
        func_L01_003A6898((Obj_003A5118 *)m, 1);
        return;
    }
    if (D_001426E0[0x7C] != 0 && pv->i[0x3C4 / 4] == 0) {
        if (func_L01_00446058(m, 0x1F08, 0x18AD) != 0) {
            MS16(m, 0xAA) = 0x18AD;
            pv->i[0x3C4 / 4] = 1;
        }
    } else if ((D_001D545C == 0xD || D_001D545C == 0x10 || D_001D545C == 0x1D || D_001D545C == 0xC || D_001D545C == 0x45) && pv->i[0x3C4 / 4] == 0 && D_001426E0[0x7C] == 0) {
        pv->i[0x3C4 / 4] = 1;
        func_L01_00446058(m, 0x1EDA, 0x18AD);
        MS16(m, 0xAA) = 0x18AD;
    }
    color = 1;
    if (pv->b[0x5F] != 0) color = 0x10001;
    if (pv->i[0x38C / 4] == -1 || (ee = (S_3A9AC0e *)(D_001A30B0 + pv->i[0x38C / 4] * 0x80), (u8 *)ee->mDC != m) || ee->bD0 == 0) {
        pv->i[0x38C / 4] = func_003A52A0(1, 4, m);
    }
    switch (MU8(m, 0x95)) {
    case 0:
        if (func_L01_004561E0(m) != 0 && pv->h[0x2E6 / 2] == 0) {
            pv->h[0x2E6 / 2] = (func_00382498(0, 0x1E) * 5 + 2) / 6;
        }
        if (pv->i[0x344 / 4] != 0) {
            MS32(m, 0x98) = 0;
            MU16(m, 0x34) = (MU16(m, 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8((S_3A9AC0m *)m, 1);
        }
        flag = 0;
        h = pv->i[0x39C / 4];
        if (h == -1) {
            flag = 1;
        } else {
            p = D_L01_001E001C + h * 0x100;
            r = func_00382348(p);
            if (p == 0 || MU8(p, 0x20) == 0xFE || MU8(p, 0x20) == 0xFD || (r != 0 && *r <= 0.0f)) {
                flag = 1;
            }
        }
        if (pv->i[0x3A4 / 4] != 0xFF && func_L01_00445AD0(pv->i[0x3A4 / 4], -1, 1) != 0) {
            flag = 0;
        }
        if (pv->h[0x234 / 2] == 1 && func_0038CB00((s32 *)&pv->b[0x2E6]) != 0 && flag != 0) {
            if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
            func_L01_004450F0((S_3A9AC0m *)m, 6, 3);
            if (pv->i[0x344 / 4] != 0) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xE, -1);
            } else if (pv->i[0x2FC / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 8, -1);
            } else if (pv->i[0x348 / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 9, -1);
            } else if (pv->i[0x34C / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 9, -1);
            } else if (pv->i[0x314 / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xA, -1);
            } else if (pv->i[0x3A0 / 4] != -1 && D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n != 0) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xB, -1);
            }
        } else if (pv->i[0x2E8 / 4] != 0 && pv->h[0x2E6 / 2] <= 0) {
            func_L01_004450F0((S_3A9AC0m *)m, 4, 2);
            pv->i[0x2E8 / 4] = 0;
            if (pv->i[0x2E0 / 4] < 0xFA) {
                pv->i[0x2E0 / 4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pv->h[0x234 / 2] == 1) {
            if (pv->i[0x314 / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xA, -1);
                if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
            } else if (pv->i[0x3A0 / 4] != -1 && D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n != 0) {
                if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                func_L01_004450F0((S_3A9AC0m *)m, 0xB, -1);
            } else {
                if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                func_L01_004450F0((S_3A9AC0m *)m, 6, 3);
            }
        }
        break;
    case 2:
        if (pv->h[0x234 / 2] == 1) {
            if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
            func_L01_004450F0((S_3A9AC0m *)m, 6, 3);
        } else if (pv->i[0x2E0 / 4] == 0) {
            func_L01_004450F0((S_3A9AC0m *)m, 1, 0);
        }
        break;
    case 3:
        if (pv->h[0x234 / 2] != 1 && func_L01_004561E0(m) == 0 && MU8(m, 0x20) != 8) {
            func_L01_004450F0((S_3A9AC0m *)m, 5, 2);
            if (MU8(m, 0x43) != 0) func_003C3A10(m, 0, 0, 8);
            pv->i[0x2E0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 4:
        k = func_L01_00454370(m, &pv->b[0x160]);
        if ((k & 1) || pv->f[0x30 / 4] <= 0.0f) {
            h = pv->i[0x38C / 4];
            if (h != -1) {
                S_3A9AC0e *e4 = (S_3A9AC0e *)(D_001A30B0 + h * 128);
                if ((u8 *)e4->mDC == m && e4->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pv->i[0x38C / 4] = -1;
            func_003A52A0(2, 0, m);
            func_L01_003A6990(m);
            func_L01_003303B8(m + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_003A6898((Obj_003A5118 *)m, 1);
            return;
        }
        if (k & 2) {
            if (pv->h[0x234 / 2] == 1) {
                if (pv->i[0x314 / 4] == -1) {
                    if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                    func_L01_004450F0((S_3A9AC0m *)m, 6, 3);
                } else if (pv->i[0x3A0 / 4] != -1 && D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n != 0) {
                    if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                    func_L01_004450F0((S_3A9AC0m *)m, 0xB, -1);
                } else {
                    func_L01_004450F0((S_3A9AC0m *)m, 0xA, -1);
                    if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                }
            } else {
                if (MU8(m, 0x43) != 0) func_003C3A10(m, 0, 0, 8);
                func_L01_004450F0((S_3A9AC0m *)m, 4, 2);
                pv->i[0x2E0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    switch (MU8(m, 0x20)) {
    case 1:
        func_L01_0045AA10(m, MF32(m, 0xF8));
        k = MU8(m, 0x60);
        k &= 2;
        if (k && (pv->i[0x310 / 4] == 0 || pv->i[0x300 / 4] != -1)) {
            func_L01_004450F0((S_3A9AC0m *)m, 2, -1);
            if (MU8(m, 0x43) != 0) func_003C3A10(m, 0, 0, 8);
            if (pv->i[0x300 / 4] != -1) {
                path = (s32 *)D_L01_0021F6C0[pv->i[0x300 / 4]];
                d = func_0038CF38(m + 0x10, (u8 *)path + 0x10);
                if (func_0038CF38(m + 0x10, (u8 *)path + *path * 0x10) < d) {
                    func_L01_0045C150(m, path, 0, *path - 1);
                } else {
                    func_L01_0045C150(m, path, *path - 1, 0);
                }
                func_L01_004450F0((S_3A9AC0m *)m, 3, -1);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(m) != 0) {
            pv->i[0xA8 / 4] |= 0x400;
            func_L01_0045BD78(m, 0.00240000011f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (func_L01_0045BDE8(m, pv->i[0x300 / 4]) != 0) {
            if (MU8(m, 0x43) != 1) func_003C3A10(m, 1, 0, 0xC);
            func_L01_004450F0((S_3A9AC0m *)m, 1, -1);
        }
        break;
    case 2:
        k = func_L01_004561B8(m);
        dst = (vu0_v4 *)(&pv->b[0x330]);
        if (k != 0) {
            a = func_00382538();
            rr = func_003824E0(9.0f, 11.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_0038D098(a) * rr;
            pv->f[0x334 / 4] = func_0038D0B0(a) * rr;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x304 / 4] != -1 && func_L01_00456500(dst, pv->i[0x304 / 4]) == 0) {
                *(vu0_q *)(&pv->b[0x330]) = *(vu0_q *)(&pv->b[0x320]);
            }
            pv->i[0x30C / 4] = func_00382498(0x2BC, 0x33E);
            func_L01_0045BD78(m, 0.00120000006f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        func_L01_0045A898(m, dst, MF32(m, 0xF8));
        func_L01_00448890(m + 0xF8, func_0038D160(pv->f[0x330 / 4] - MF32(m, 0x10), pv->f[0x334 / 4] - MF32(m, 0x14)),
            &pv->b[0x308], 0.00251327432f, 0.00125663716f, 0.0349065885f, 0);
        if (pv->f[0x398 / 4] >= 0.0f) {
            func_003C41A0(m + 0x18, &pv->b[0x308], func_003C3D30(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4],
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (func_0038CF38(m + 0x10, dst) < 0.75f) {
            a = func_00382538();
            rr = func_003824E0(9.0f, 11.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_0038D098(a) * rr;
            pv->f[0x334 / 4] = func_0038D0B0(a) * rr;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x304 / 4] != -1 && func_L01_00456500(dst, pv->i[0x304 / 4]) == 0) {
                *(vu0_q *)(&pv->b[0x330]) = *(vu0_q *)(&pv->b[0x320]);
            }
        }
        if (func_0038CAD0((s32 *)&pv->b[0x30C]) != 0) {
            if (MU8(m, 0x43) != 1) func_003C3A10(m, 1, 0, 0xC);
            func_L01_004450F0((S_3A9AC0m *)m, 1, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(m) != 0) {
            func_L01_0045BD78(m, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        func_L01_0045A748(m, &pv->b[0x320]);
        if (func_0038CF38(m + 0x10, &pv->b[0x320]) < 0.75f) {
            func_L01_004450F0((S_3A9AC0m *)m, 1, -1);
            if (MU8(m, 0x43) != 1) func_003C3A10(m, 1, 0, 8);
        }
        break;
    case 8:
        if (func_L01_004561B8(m) != 0) {
            func_L01_0045BD78(m, 0.00720000034f, pv->f[0x390 / 4] * 0.0200000014f, 0.0100530973f, 0.251327425f);
            path = (s32 *)D_L01_0021F6C0[pv->i[0x2FC / 4]];
            d = func_0038CF38(m + 0x10, (u8 *)path + 0x10);
            if (func_0038CF38(m + 0x10, (u8 *)path + *path * 0x10) < d) {
                func_L01_0045C150(m, path, 0, 0);
            } else {
                func_L01_0045C150(m, path, *path - 1, 0);
            }
            pv->i[0xA8 / 4] |= 0x400;
        }
        if (func_L01_0045BDE8(m, pv->i[0x2FC / 4]) != 0 || func_0038CF38(m + 0x10, &pv->b[0x220]) < 5.0f) {
            func_L01_004450F0((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x300 / 4] != -1) func_L01_004450F0((S_3A9AC0m *)m, 3, 1);
            if (pv->i[0x314 / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xA, -1);
            } else if (pv->i[0x3A0 / 4] != -1 && D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n != 0) {
                if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                func_L01_004450F0((S_3A9AC0m *)m, 0xB, -1);
            }
            pv->i[0xA8 / 4] &= ~0x400;
        }
        break;
    case 11:
        if (func_L01_004561B8(m) != 0) {
            func_L01_0045BD78(m, 0.00240000011f, 0.160000011f, 0.0111701079f, 0.314159274f);
            *(vu0_q *)(&pv->b[0x3B0]) = *(vu0_q *)(D_L01_001E0100 + (D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].list[0] << 7) + 0x30);
            for (i = 0; i < D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n; i++) {
                e = D_L01_001E0100 + D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].list[i] * 0x80;
                d = func_0038CF38(e + 0x30, &pv->b[0x220]);
                if ((func_0038CF38(&pv->b[0x3B0], &pv->b[0x220]) < d || func_0038CF38(m + 0x10, &pv->b[0x3B0]) < 2.0f)
                    && 2.0f < func_0038CF38(m + 0x10, e + 0x30)) {
                    *(vu0_q *)(&pv->b[0x3B0]) = *(vu0_q *)(e + 0x30);
                }
            }
        }
        if (pv->f[0x398 / 4] >= 0.0f) {
            func_003C41A0(m + 0x18, &pv->b[0x308], func_003C3D30(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4],
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (func_0038CF38(m + 0x10, &pv->b[0x3B0]) < 1.0f) {
            func_L01_0045BD10(m, func_0038D160(pv->f[0x220 / 4] - MF32(m, 0x10), pv->f[0x224 / 4] - MF32(m, 0x14)));
            if (func_0038DBA0(MF32(m, 0xF8), func_0038D160(pv->f[0x220 / 4] - MF32(m, 0x10), pv->f[0x224 / 4] - MF32(m, 0x14))) < 0.279252678f) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xC, -1);
                if (MU8(m, 0x43) != 3) func_003C3A10(m, 3, 0, 8);
            }
        } else {
            func_L01_0045A748(m, &pv->b[0x3B0]);
        }
        break;
    case 9:
        id = pv->i[0x348 / 4];
        if (id == -1) id = pv->i[0x34C / 4];
        if (func_L01_004561B8(m) != 0) {
            func_L01_0045BD78(m, 0.00720000034f, 0.160000011f, 0.0100530973f, 0.251327425f);
            path = (s32 *)D_L01_0021F6C0[id];
            d = func_0038CF38(m + 0x10, (u8 *)path + 0x10);
            if (func_0038CF38(m + 0x10, (u8 *)path + *path * 0x10) < d) {
                func_L01_0045C150(m, path, 0, 0);
            } else {
                func_L01_0045C150(m, path, *path - 1, 0);
            }
            pv->i[0xA8 / 4] |= 0x400;
        }
        if (func_L01_0045BDE8(m, id) != 0) {
            func_L01_004450F0((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x300 / 4] != -1) func_L01_004450F0((S_3A9AC0m *)m, 3, 1);
            if (pv->i[0x314 / 4] != -1) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xA, -1);
            } else if (pv->i[0x3A0 / 4] != -1 && D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n != 0) {
                if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 8);
                func_L01_004450F0((S_3A9AC0m *)m, 0xB, -1);
            }
            pv->i[0xA8 / 4] &= ~0x400;
        }
        if (pv->i[0x358 / 4] != -1 && func_0038CAD0((s32 *)&pv->b[0x358]) != 0) {
            j = pv->i[0x348 / 4];
            if (j == -1) {
                k = pv->i[0x388 / 4];
                if (k < 10) {
                    ids = (s32 *)&pv->b[0x360];
                    if (*(s32 *)((u8 *)ids + (k << 2)) != j) {
                        Vec4 at;
                        Vec4 tmp;
                        t = (Tbl_003A4970 *)func_L01_0043B548(0x16BD, 4);
                        o = D_L01_001E001C + *(s32 *)((u8 *)ids + (pv->i[0x388 / 4] << 2)) * 0x100;
                        tmp.q = 0;
                        tmp.f[0] = MF32(m, 0x10);
                        tmp.f[1] = MF32(m, 0x14);
                        tmp.f[2] = MF32(m, 0x18);
                        tmp.f[3] = MF32(m, 0x1C);
                        at = tmp;
                        t->f0(o, &at);
                        *(s32 *)((u8 *)ids + (pv->i[0x388 / 4] << 2)) = j;
                    }
                    pv->i[0x388 / 4]++;
                }
            }
            pv->i[0x358 / 4] = pv->i[0x35C / 4];
        } else if (pv->i[0x350 / 4] != -1 && func_00382380(m + 0x10, pv->i[0x350 / 4], 0) != 0) {
            pv->i[0x358 / 4] = pv->i[0x35C / 4];
        } else if (pv->i[0x354 / 4] != -1 && func_00382380(m + 0x10, pv->i[0x354 / 4], 0) != 0) {
            pv->i[0x358 / 4] = -1;
        }
        break;
    case 10: {
        Rec_003A4970 rec;
        f32 z;
        rec = *(Rec_003A4970 *)(D_L01_001E0100 + pv->i[0x314 / 4] * 0x80);
        if (func_0038CF38(m + 0x10, &rec.pos) < 0.5f) {
            func_L01_0045BD10(m, func_0038D160(pv->f[0x220 / 4] - MF32(m, 0x10), pv->f[0x224 / 4] - MF32(m, 0x14)));
            if (func_0038DBA0(MF32(m, 0xF8), func_0038D160(pv->f[0x220 / 4] - MF32(m, 0x10), pv->f[0x224 / 4] - MF32(m, 0x14))) < 0.314159274f) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xC, -1);
                if (MU8(m, 0x43) != 3) func_003C3A10(m, 3, 0, 8);
            }
        } else {
            func_L01_0045A748(m, &rec.pos);
            if (pv->f[0x398 / 4] >= 0.0f) {
                func_003C41A0(m + 0x18, &pv->b[0x308], func_003C3D30(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4], 0.0100530973f, 0.0100530973f, 0.251327425f);
            } else {
                func_003C41A0(m + 0x18, &pv->b[0x308], rec.pos.z, 0.0100530973f, 0.0100530973f, 0.251327425f);
            }
        }
        break;
    }
    case 6:
        if (func_L01_004561B8(m) != 0) {
            func_L01_0045BD78(m, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        func_L01_0045A748(m, &pv->b[0x220]);
        if (pv->f[0x398 / 4] >= 0.0f) {
            func_003C41A0(m + 0x18, &pv->b[0x308], func_003C3D30(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4],
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (func_0038CF38(m + 0x10, &pv->b[0x220]) < 12.0f) {
            func_L01_004450F0((S_3A9AC0m *)m, 0xC, -1);
            if (MU8(m, 0x43) != 3) func_003C3A10(m, 3, 0, 8);
        }
        break;
    case 7:
        if (func_L01_004561B8(m) != 0) {
            func_L01_0045BD78(m, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        func_L01_0045A748(m, &pv->b[0x220]);
        if (func_0038CF38(m + 0x10, &pv->b[0x220]) < 8.0f) {
            func_L01_004450F0((S_3A9AC0m *)m, 0xC, -1);
            if (MU8(m, 0x43) != 3) func_003C3A10(m, 3, 0, 8);
        }
        break;
    case 12:
        if (func_L01_004561B8(m) != 0) {
            pv->i[0x394 / 4] = 4;
        }
        if (pv->i[0x314 / 4] != -1) {
            Rec_003A4970 rec2;
            rec2 = *(Rec_003A4970 *)(D_L01_001E0100 + pv->i[0x314 / 4] * 0x80);
            func_003C41A0(m + 0x18, &pv->b[0x308], rec2.pos.z, 0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        func_L01_0045BD10(m, func_0038D160(pv->f[0x220 / 4] - MF32(m, 0x10), pv->f[0x224 / 4] - MF32(m, 0x14)));
        if (func_L01_0044E1B8(m, 0.0f) != 0 && MU8(m, 0x42) == 3) {
            vu0_v4 at2;
            vu0_v4 dir;
            if (!(pv->i[0x394 / 4] & 1)) {
                func_003C2F58(m, 1, &at2);
                vec_sub_ba(&dir, &pv->b[0x220], &at2);
                func_0038CF68((u8 *)&dir, (Vec4 *)&dir, 0.300000012f);
                func_L01_003A8CF0(m, (Vec4 *)&at2, (Vec4 *)D_L01_001D66B0, 1.0f);
                func_L01_003A93A0(m, (s128_3A7C18 *)&dir, (s128_3A7C18 *)&at2, color, pv->b[0x44]);
            } else {
                func_003C2F58(m, 0, &at2);
                vec_sub_ba(&dir, &pv->b[0x220], &at2);
                func_0038CF68((u8 *)&dir, (Vec4 *)&dir, 0.300000012f);
                func_L01_003A8CF0(m, (Vec4 *)&at2, (Vec4 *)D_L01_001D66B0, 1.0f);
                func_L01_003A93A0(m, (s128_3A7C18 *)&dir, (s128_3A7C18 *)&at2, color, pv->b[0x44]);
            }
            pv->i[0x394 / 4]--;
        }
        if ((MU8(m, 0x60) & 2) && pv->i[0x394 / 4] == 0 && pv->i[0x314 / 4] == -1) {
            pv->h[0x2E6 / 2] = func_00382498(0x2D, 0x4B);
            if (MU8(m, 0x43) != 2) func_003C3A10(m, 2, 0, 2);
            func_L01_004450F0((S_3A9AC0m *)m, 0xD, -1);
        }
        break;
    case 13:
        if (func_L01_004561B8(m) != 0) {
            pv->h[0x2E6 / 2] = func_00382498(0x2D, 0x4B);
        }
        if (func_0038CB00((s32 *)&pv->b[0x2E6]) != 0) {
            if (MU8(m, 0x43) != 0) func_003C3A10(m, 0, 0, 4);
            func_L01_004450F0((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x3A0 / 4] != -1 && D_L01_001DFC4C->recs[pv->i[0x3A0 / 4]].n != 0) {
                func_L01_004450F0((S_3A9AC0m *)m, 0xB, -1);
            }
        }
        break;
    case 14:
        if (func_L01_004561B8(m) != 0) {
            u16 n = D_L01_001DE2B8;
            o = MPTR(m, 0x24);
            MU16(m, 0x34) &= 0xFFBE;
            MU16(m, 0x34) |= MU16(o, 0x44) & 0x1000;
            MS32(m, 0x98) = MS32(o, 0x10);
            pv->h[0x2E4 / 2] = n;
        }
        if (pv->h[0x2E4 / 2] == 0) {
            pv->i[0x344 / 4] = 0;
            func_L01_004450F0((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x34C / 4] != -1) func_L01_004450F0((S_3A9AC0m *)m, 9, -1);
        } else {
            MF32(m, 0x18) = func_003C3BE8(pv->f[0x328 / 4] + 10.0f, pv->f[0x328 / 4], (f32)pv->h[0x2E4 / 2] / (f32)D_L01_001DE2B8);
        }
        break;
    }
    func_L01_003A6AC0(m);
}
/* localdecomp:end func_L01_003A4970 */

/* localdecomp:start func_L01_003A62F8 */
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define L(p, o) (*(unsigned long *)((u8 *)(p) + (o)))

extern s32 func_L01_003A65F0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_003A6BB0(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_003A6990(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 D_L01_001E2A40[];
extern s32 D_001D545C;
extern s32 D_L01_001DFB40;

s32 func_L01_003A62F8(u8 *m) {
    u8 *v = *(u8 **)(m + 104);

    if (B(m, 32) == 0) {
        if (func_L01_003A65F0(m) != 0) {
            return 1;
        }
    }
    if (B(m, 49) != 0) {
        if (func_L01_0040E548(D_L01_001E2A40, m + 16) < 576.0f) {
            func_L01_004472C0(m);
            B(m, 111) = 22;
        }
    }
    if (B(v, 62) != 2) {
        if (func_L01_00452FB0(m, v + 352, 0, 0, 0) != 0) {
            func_003A52A0(3, 0, m);
            func_L01_003A6BB0(m);
        }
        func_L01_00452860(m, v + 48, 0);
        if (B(v, 94) == 0) {
            goto rest;
        }
        func_003A52A0(3, 0, m);
    }
    func_L01_003A6990(m);
    return 1;
rest:
    if ((L(m, 48) & 0x104100000000L) != 0x4100000000L || W(m, 152) != 0) {
        if (0.0f < F(v, 48)) {
            if (B(v, 95) != 0) {
                func_L01_00456BD0(m, 5);
            } else if (D_001D545C != 9 || (u8)(B(m, 149) - 3) < 2) {
                func_L01_00456BD0(m, 3);
            }
        }
    }
    if ((H(m, 178) + 8) % 8 != D_L01_001DFB40 % 8) {
        return 0;
    }
    if (B(v, 95) != 0) {
        if (B(m, 149) == 0) {
            func_L01_00456C98(m, W(v, 720), 0, 0, 0, 0, 3, 0, F(v, 724), 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(m, W(v, 728), 0, 0, 0, 0, 3, 0, F(v, 732), 10.0f, 1.0f, 0, 0);
        }
    } else {
        if (B(m, 149) == 0) {
            func_L01_00456C98(m, W(v, 720), 0, 0, 0, 0, 1, W(v, 960) != 0, F(v, 724), 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(m, W(v, 728), 0, 0, 0, 0, 1, W(v, 960) != 0, F(v, 732), 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003A62F8 */

/* localdecomp:start func_L01_003A65F0 */
typedef int Q_003A65F0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[0x2];
    u8 f38;
    u8 f39;
    u8 pad3A[0x4];
    u8 f3E;
    u8 f3F;
    f32 f40;
    u8 pad44[0x14];
    u8 f58;
    u8 pad59[0x1];
    u8 f5A;
    u8 pad5B[0x3];
    u8 f5E;
    u8 f5F;
    u8 pad60[0x10];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0x4];
    s32 fA8;
    u8 padAC[0xC4];
    u8 f170;
    u8 f171;
    u8 f172;
    u8 pad173[0x1D];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 f1A8;
    u8 pad1A9[0x2E];
    u8 f1D7;
    u8 f1D8;
    u8 f1D9;
    u8 f1DA;
    u8 f1DB;
    u8 pad1DC[0x64];
    s32 f240;
    u8 pad244[0xA];
    u8 f24E;
    u8 f24F;
    u8 pad250[0x90];
    s32 f2E0;
    s16 f2E4;
    u8 pad2E6[0x2];
    s32 f2E8;
    f32 f2EC;
    u8 pad2F0[0x10];
    s32 f300;
    u8 pad304[0x4];
    s32 f308;
    s32 f30C;
    s32 f310;
    u8 pad314[0x8];
    s32 f31C;
    Q_003A65F0 f320;
    u8 pad330[0x28];
    s32 f358;
    u8 pad35C[0x2C];
    s32 f388;
    u8 pad38C[0x1C];
    s32 f3A8;
    f32 f3AC;
} Vars_003A65F0;
s32 func_L01_003A65F0(void *arg) {
    extern f32 func_00382538(void);
    extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
    extern Tbl_003A5118 *func_L01_0043B548(s32, s32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_003A6F80(Obj_003A5118 *);
    extern void func_L01_004450F0(S_3A9AC0m *, int, int);
    u8 *m = arg;
    Vars_003A65F0 *v = *(Vars_003A65F0 **)(m + 0x68);
    Tbl_003A5118 *t;
    *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
    v->f320 = *(Q_003A65F0 *)(m + 0x10);
    v->f3AC = *(f32 *)(m + 0xF8);
    v->f2EC = func_00382538();
    v->f170 = 0x11;
    v->f19C = 0.15f;
    v->f1D7 = 1;
    v->f1DA = 0;
    v->f1A8 = 4;
    v->f171 = 4;
    v->f172 = 4;
    v->fA8 |= 4;
    v->f190 = 0.5f;
    v->f194 = 0.5f;
    v->f1D8 = 2;
    v->f1D9 = 2;
    v->f1DB = 255;
    v->f70 = 1.1f;
    v->f74 = 0.05f;
    v->f78 = 0.5f;
    v->f7C = 1.0f;
    v->f80 = 0.7853981852531433f;
    v->fA0 = 0.3490658402442932f;
    v->f9C = 0.003920000046491623f;
    func_L01_0045BD78(m, 0.002400000113993883f, 0.1600000113248825f, 0.010053097270429134f, 0.25132742524147034f);
    v->f58 = 20;
    v->f5A = 14;
    if (v->f34 == 0) {
        v->f34 = 4;
        v->f30 = 4.0f;
    }
    v->f40 = 0.75f;
    v->f38 = 1;
    v->f3E = 1;
    v->f39 = 0;
    v->f3F = 0;
    v->f31C = 0;
    v->f358 = -1;
    v->f388 = 0;
    v->f5E = 0;
    v->f5F = 0;
    v->f2E0 = 0;
    v->f2E4 = 0;
    v->f2E8 = 0;
    v->f308 = 0;
    v->f30C = 0;
    if (v->f240 > 0) {
        t = func_L01_0043B548(0x19E1, 0x6C);
        v->f240 = -1;
        if (m[0x43]) func_003C3A10(m, 0, 0, 0);
        v->f24E = 15;
        v->f24F = 5;
        t->f0(m);
    } else if (v->f3A8) {
        func_L01_003A6F80((Obj_003A5118 *)m);
    } else {
        func_L01_004450F0((S_3A9AC0m *)m, 2, 0);
        if (m[0x43]) func_003C3A10(m, 0, 0, 0);
        if (v->f310) func_L01_004450F0((S_3A9AC0m *)m, 1, -1);
        if (v->f300 != -1) func_L01_004450F0((S_3A9AC0m *)m, 3, -1);
    }
    return 0;
}
/* localdecomp:end func_L01_003A65F0 */

/* localdecomp:start func_L01_003A6898 */
extern u8 *D_L01_001E001C;
extern Tbl_003A5118 *func_L01_0043B548(s32, s32);
extern void func_L01_003A6F80(Obj_003A5118 *);
extern void func_003C2880(Obj_003A5118 *);
void func_L01_003A6898(Obj_003A5118 *o, s32 flag) {
    Vars_003A5118 *v;
    Tbl_003A5118 *t;
    s32 i;
    v = o->vars;
    if (v->f240 != 0) {
        t = func_L01_0043B548(6625, 108);
        for (i = 0; i < 10; i++) {
            if (v->ids[i] != -1) {
                t->f10(D_L01_001E001C + v->ids[i] * 256);
                v->ids[i] = -1;
            }
        }
        t->f0(o);
        if (flag != 0) {
            t->f4(o);
        }
    } else if (v->f3A8 != 0) {
        func_L01_003A6F80(o);
    } else {
        func_003C2880(o);
    }
}
/* localdecomp:end func_L01_003A6898 */

LINKER_REMNANT("asm/levels", func_L01_003A6988);

/* localdecomp:start func_L01_003A6990 */
extern s32 D_001D545C;
extern s32 D_L01_001D67B4;
extern s32 D_L01_001D67C0;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
void func_L01_003A6990(void *obj) {
    extern void func_L01_00459C50(s32);
    extern void func_L01_00452310(void *, f32, f32, s32, f32, void *, s32, s32, f32, f32, s32, f32, f32, s32, s32);
    extern void func_L01_004443E8(void *, s32, s32);
    u8 *v = *(u8 **)((u8 *)obj + 0x68);
    if (D_001D545C == 12 && *(u8 **)(v + 0x48) != 0 && v[0x47] == 9) {
        if (++D_L01_001D67B4 >= 20) func_L01_00459C50(15);
    } else if (D_001D545C == 18 && *(u8 **)(v + 0x48) != 0 && *(s16 *)(*(u8 **)(v + 0x48) + 0xAA) == 0x185E) {
        if (++D_L01_001D67C0 >= 20) func_L01_00459C50(21);
    }
    if (v[0x5E] == 0) {
        func_L01_00452310(obj, -1.0f, 3.0f, 0x3FFF, 6.0f, D_L01_001D66B0, 2, 20, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
    }
    func_L01_004443E8(obj, 0, 3);
}
/* localdecomp:end func_L01_003A6990 */

/* localdecomp:start func_L01_003A6AC0 */
extern f32 D_L01_001DE2EC;
__asm__(".extern D_L01_001DE2EC, 4");
extern f32 D_L01_001DE2F0;
__asm__(".extern D_L01_001DE2F0, 4");
extern f32 D_L01_001DE2F4;
__asm__(".extern D_L01_001DE2F4, 4");
extern f32 D_L01_001DE2F8;
__asm__(".extern D_L01_001DE2F8, 4");
extern f32 D_L01_001DE2FC;
__asm__(".extern D_L01_001DE2FC, 4");
void func_L01_003A6AC0(u8 *obj) {
    extern s32 func_0038CAD0(s32 *);
    extern s32 func_0038CB00(s32 *);
    extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
    extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
    extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
    u8 *v = *(u8 **)(obj + 0x68);
    func_0038CAD0((s32 *)(v + 0x2E0));
    func_0038CB00((s32 *)(v + 0x2E4));
    if (*(u16 *)(obj + 0x96) < 0xFFFF) ++*(u16 *)(obj + 0x96);
    func_L01_00451DF8(obj, v + 0x250, 4, 1, 2.5f);
    func_L01_0044EAE0(obj, v + 0x2EC, v + 0x2F0, D_L01_001DE2EC, D_L01_001DE2F0 * 0.017453292f * 0.020000001415610313f, -1.0f);
    func_L01_0044EBA0(obj, v + 0x2F4, v + 0x2F8, D_L01_001DE2FC * 0.017453292f, D_L01_001DE2F4 * 0.017453292f * 0.020000001415610313f, D_L01_001DE2F8 * 0.017453292f * 0.020000001415610313f);
}
/* localdecomp:end func_L01_003A6AC0 */

/* localdecomp:start func_L01_003A6BB0 */
extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
extern s32 D_L01_001E0058;

void func_L01_003A6BB0(void *obj) {
    u8 *a0 = obj;
    u16 *p;
    u8 *m;

    if (a0[0x21] == 0xFF) {
        return;
    }
    p = D_L01_0021DE20[a0[0x21]];
    while (a0[0x21] != 0xFF && a0[0x21] <= D_L01_001E0058 && p != 0 &&
           ((s16)p[-1] >= 0 || p == D_L01_0021DE20[a0[0x21]])) {
        m = D_L01_001E001C + ((*p & 0x7FFF) << 8);
        if (m == 0) {
            return;
        }
        if (*(s16 *)(m + 0xAA) == *(s16 *)(a0 + 0xAA)) {
            *(s32 *)(*(u8 **)(m + 0x68) + 0x2E8) = 1;
        }
        p++;
    }
}
/* localdecomp:end func_L01_003A6BB0 */




/* localdecomp:start func_L14_0035F870 */
__asm__(".extern D_L14_001DF71C, 16");
extern u8 *D_L14_001DF71C;
__asm__(".extern D_L14_001DF758, 4");
extern s32 D_L14_001DF758;
extern u16 *D_L14_0021CCE0[];

void func_L14_0035F870(u8 *a0) {
    u16 *p;
    u8 *e;

    if (a0[0x21] == 0xFF) {
        return;
    }
    p = D_L14_0021CCE0[a0[0x21]];
    while (a0[0x21] != 0xFF && a0[0x21] <= D_L14_001DF758 && p != 0 &&
           ((s16)p[-1] >= 0 || p == D_L14_0021CCE0[a0[0x21]])) {
        e = D_L14_001DF71C + ((*p & 0x7FFF) << 8);
        if (e == 0) {
            break;
        }
        if (*(s16 *)(e + 0xAA) == *(s16 *)(a0 + 0xAA)) {
            *(s32 *)(*(u8 **)(e + 0x68) + 0x2E0) = 1;
        }
        p++;
    }
}
/* localdecomp:end func_L14_0035F870 */

/* localdecomp:start func_L02_0034C938 */
__asm__(".extern D_L02_001DE99C, 16");
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE9D8, 4");
extern s32 D_L02_001DE9D8;
extern u16 *D_L02_0021B460[];

void func_L02_0034C938(u8 *a0) {
    u16 *p;
    u8 *e;

    if (a0[0x21] == 0xFF) {
        return;
    }
    p = D_L02_0021B460[a0[0x21]];
    while (a0[0x21] != 0xFF && a0[0x21] <= D_L02_001DE9D8 && p != 0 &&
           ((s16)p[-1] >= 0 || p == D_L02_0021B460[a0[0x21]])) {
        e = D_L02_001DE99C + ((*p & 0x7FFF) << 8);
        if (e == 0) {
            break;
        }
        if (*(s16 *)(e + 0xAA) == *(s16 *)(a0 + 0xAA)) {
            *(s32 *)(*(u8 **)(e + 0x68) + 0x2D8) = 1;
        }
        p++;
    }
}
/* localdecomp:end func_L02_0034C938 */

/* localdecomp:start func_L01_003A6C68 */
void func_L01_003A6C68(u8 *arg0, u8 *arg1) {
    extern void func_003C3A10(void *, s32, s32, s32);
    u8 *src = *(u8 **)(arg1 + 0x68);
    u8 *dst = *(u8 **)(arg0 + 0x68);
    s32 i;
    s32 *p;
    s32 empty;
    *(s32 *)(dst + 0x2D0) = *(s32 *)(src + 0);
    if (*(f32 *)(src + 4) > 0.0f) *(f32 *)(dst + 0x2D4) = *(f32 *)(src + 4);
    *(s32 *)(dst + 0x2D8) = *(s32 *)(src + 8);
    if (*(f32 *)(src + 0xC) > 0.0f) *(f32 *)(dst + 0x2DC) = *(f32 *)(src + 0xC);
    *(s32 *)(dst + 0x2FC) = *(s32 *)(src + 0x10);
    *(s32 *)(dst + 0x300) = *(s32 *)(src + 0x14);
    *(s32 *)(dst + 0x304) = *(s32 *)(src + 0x18);
    *(s32 *)(dst + 0x310) = *(s32 *)(src + 0x1C);
    *(s32 *)(dst + 0x314) = *(s32 *)(src + 0x20);
    *(s32 *)(dst + 0x344) = *(s32 *)(src + 0x30);
    *(s32 *)(dst + 0x348) = *(s32 *)(src + 0x34);
    *(s32 *)(dst + 0x34C) = *(s32 *)(src + 0x38);
    *(s32 *)(dst + 0x350) = *(s32 *)(src + 0x40);
    *(s32 *)(dst + 0x354) = *(s32 *)(src + 0x44);
    *(s32 *)(dst + 0x35C) = *(s32 *)(src + 0x48);
    *(s32 *)(dst + 0x3A0) = *(s32 *)(src + 0x68);
    *(s32 *)(dst + 0x3C0) = *(s32 *)(src + 0x88);
    *(s32 *)(dst + 0x318) = -1;
    p = (s32 *)(dst + 0x384);
    empty = -1;
    i = 9;
    do {
        *p = empty;
        i--;
        p--;
    } while (i >= 0);
    if (arg0[0x43] != 0) func_003C3A10(arg0, 0, 0, 0);
}
/* localdecomp:end func_L01_003A6C68 */

/* localdecomp:start func_L01_003A6D78 */
f32 func_L01_003A6D78(void) {
    return 2.0f;
}
/* localdecomp:end func_L01_003A6D78 */

/* localdecomp:start func_L01_003A6D88 */
extern void func_L01_003A6898_003A6D88(Obj_003A5118 *o, s32 flag);
extern void func_L01_003A6D88(void *p);
extern void func_L01_003A6D88(void *);

 
void func_L01_003A6D88(void *p) {
    ((void (*)(void *, s32))func_L01_003A6898_003A6D88)(p, 0);
}
/* localdecomp:end func_L01_003A6D88 */

/* localdecomp:start func_L01_003A6DA8 */
__asm__(".extern D_L01_001E0058, 4");
typedef struct {
    u8 p0[0x318];
    s32 f318;
    u8 p31C[0x44];
    s32 arr[10];
} P_003A6DA8;
void func_L01_003A6DA8(u8 *obj, u8 *parent, s32 group) {
    P_003A6DA8 *v = *(P_003A6DA8 **)(obj + 0x68);
    v->f318 = parent != 0 ? (parent - D_L01_001E001C) >> 8 : -1;
    if (group != 255) {
        u16 *p;
        u8 *m;
        s32 i;
        p = D_L01_0021DE20[group];
        i = 0;
        while (((u16)group & 0xFF) != 0xFF && group <= D_L01_001E0058 && p != 0 &&
               ((s16)p[-1] >= 0 || p == D_L01_0021DE20[group])) {
            m = D_L01_001E001C + ((*p & 0x7FFF) << 8);
            if (m == 0) return;
            v->arr[i] = (m - D_L01_001E001C) >> 8;
            i++;
            *(u16 *)(m + 0x34) |= 2;
            p++;
        }
    } else {
        s32 j;
        s32 *a = &v->arr[9];
        for (j = 0; j < 10; j++) {
            *a-- = -1;
        }
    }
}
/* localdecomp:end func_L01_003A6DA8 */

/* localdecomp:start func_L01_003A6EB0 */
#include "vu0.h"
void func_L01_003A6EB0(S_3A9AC0m *obj) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_004450F0(S_3A9AC0m *, int, int);
    u8 *m = (u8 *)obj;
    u8 *v = *(u8 **)(m + 0x68);
    u8 *model;
    s32 value;
    v[0x5E] = 0;
    v[0x60] = 0;
    v[0x5F] = 0;
    qzero(m + 0xF0);
    model = *(u8 **)(m + 0x24);
    *(f32 *)(m + 0x2C) = *(f32 *)(model + 0x24);
    *(u128_t *)(m + 0x10) = *(u128_t *)(v + 0x320);
    *(f32 *)(m + 0xF8) = *(f32 *)(v + 0x3AC);
    *(u16 *)(m + 0x34) &= 0xFFBE;
    *(u16 *)(m + 0x34) |= *(u16 *)(model + 0x44) & 0x1000;
    value = *(s32 *)(model + 0x10);
    *(u16 *)(m + 0x34) &= 0xFFFD;
    *(s32 *)(m + 0x98) = value;
    if (m[0x43] != 2) func_003C3A10(obj, 2, 0, 8);
    func_L01_004450F0(obj, 6, 3);
    if (*(s32 *)(v + 0x2FC) != -1) func_L01_004450F0(obj, 8, -1);
}
/* localdecomp:end func_L01_003A6EB0 */

/* localdecomp:start func_L01_003A6F80 */
void func_L01_003A6F80(Obj_003A5118 *obj) {
    extern f32 *func_00382348(u8 *);
    extern u8 *func_L01_00448FF0(void *);
    extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
    extern void func_L01_004AA7E8(S_3A9AC0m *, int);
    extern s32 func_L01_004AA710(void *, s32);
    extern void func_003A4F28(int);
    extern void func_L01_004450F0(S_3A9AC0m *, int, int);
    u8 *o = (u8 *)obj;
    f32 *hp;
    u8 *v;
    s32 i = 0;
    o[0x7F] = 0;
    hp = func_00382348(o);
    *hp = (f32)*(s16 *)((u8 *)hp + 4);
    v = func_L01_00448FF0(o);
    *(s16 *)(v + 0x38) = 0;
    v[7] = 0;
    v[9] = 0;
    v[8] = 0;
    ((s32 (*)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32))func_L01_00456C98)(o, -1, 0, 0, 0, 0, 3, 0, 0.0f, 0.0f, 1.0f, 0, 0);
    o[0xA8] = 255;
    ((S_3A9AC0m *)o)->h34 |= 0x43;
    ((S_3A9AC0m *)o)->h34 &= 0xEFFF;
    ((S_3A9AC0m *)o)->x98 = 0;
    func_L01_004AA7E8((S_3A9AC0m *)o, 1);
    do {
        if (func_L01_004AA710(o, i) != 0) func_003A4F28(i);
        i++;
    } while (i < 52);
    func_L01_004450F0((S_3A9AC0m *)o, 16, 6);
}
/* localdecomp:end func_L01_003A6F80 */

/* localdecomp:start func_L01_003A7080 */
long func_L01_003A7080(u8 *p) {
    long result = 0;
    if (p[0x95] == 6) {
        s32 active = p[0x20] == 16;
        result = active;
    }
    return result;
}
/* localdecomp:end func_L01_003A7080 */

/* localdecomp:start func_L01_003A70A8 */
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern u8 D_00142A60[];
typedef struct { u8 x0; u8 x1; u8 pad2[0x6A]; f32 f6C; u8 pad70[0x80]; } Row_003A70A8;
extern Row_003A70A8 D_L01_002C5600[];
extern u8 D_L01_002BAE80[];
extern u8 *D_001D52FC;
extern s32 D_L01_001D6694;
extern s32 D_L01_001E2100;
extern s32 D_L01_001E2104;
extern s32 D_L01_001E2120;
extern u8 D_L01_001DAFF0;
extern u8 D_L01_001E29C0[];
extern u8 D_L01_001E29E0[];
extern s32 D_L01_001DE360;
__asm__(".extern D_L01_001DE360, 4");
extern s32 D_L01_001DE340;
__asm__(".extern D_L01_001DE340, 4");
extern u8 D_L01_001DE300[8];
__asm__(".extern D_L01_001DE300, 8");
extern u8 D_L01_001DE310[8];
__asm__(".extern D_L01_001DE310, 8");

static __inline__ u8 *hero_003A70A8(void) {
    return D_001A4BE0;
}

void func_L01_003A70A8(u8 *obj) {
    extern void func_L01_005003D0(s32, s32);
    extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
    extern void func_0038D000(void *, void *, void *);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern u8 *func_L01_00450BB0(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void func_L01_004CB128(void *, void *, s32);
    extern void func_L01_003F6F20(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_L01_004CB1F0(f32, f32);
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern void func_L01_0035BF48(u8 *, void *, void *, s32, s32, f32, f32);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_003A78E8(u8 *);
    extern void func_L01_003A7B38(u8 *);
    extern void func_L01_004EAA80(void);
    extern s32 func_L01_005119E0(s32);
    extern void func_L01_003F2278(s32, s32);
    extern s32 func_L01_003F1FC0(s32, s32);
    u128_t a, b, c;
    u8 *v = *(u8 **)(obj + 0x68);
    u8 *target;
    u8 *p10;
    s32 t;
    f32 d;
    f32 ang;
    f32 w;
    f32 f13;

    if (obj[0x20] == 0) {
        obj[0x30] = 0xFF;
        D_L01_001E2104 = 0;
        *(s32 *)(v + 0x58) = -1;
        obj[0x20] = 1;
    }
    if (D_L01_002C5600[D_001425C0[0x2F]].x1 >= 2) D_00142A60[0x2F] |= 0x20;
    if (D_L01_002C5600[D_001425C0[0x2F]].x1 >= 3) D_00142A60[0x2F] |= 2;
    t = D_L01_002C5600[D_001425C0[0x2F]].x1;
    if (t == 2) {
        *(s16 *)(obj + 0x7C) = 3;
    } else if (t == 1) {
        *(s16 *)(obj + 0x7C) = 1;
    }
    if (*(s32 *)(hero_003A70A8() + 0x25C4) == 1) func_L01_005003D0(0x1D, 1);
    if (obj[0x42] == obj[0x43] && (obj[0x60] & 2)) {
        func_L01_00444F38(obj, 1, 0, 2, 0);
    }
    func_0038D000(&a, D_L01_001DE300, obj + 0xC0);
    vec_add_ab(&a, &a, obj + 0x10);
    *(u128_t *)(v + 0x10) = a;
    func_0038D000(&b, D_L01_001DE310, obj + 0xC0);
    vec_add_ab(&b, &b, obj + 0x10);
    *(u128_t *)(v + 0x20) = b;
    p10 = v + 0x10;
    func_0038CF68(v + 0x40, (Vec4 *)(obj + 0xD0), -20.0f);
    func_0038CF68(v + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 1.0f);
    if (D_L01_001DAFF0 != 0) {
        target = func_L01_00450BB0(p10, v + 0x30, 0.34906584f, 0.17453292f, 50.0f, 0.78539819f, 0.78539819f, 0);
    } else {
        target = func_L01_00450BB0(p10, v + 0x30, 0.052359879f, 0.10471976f, 35.0f, 0.78539819f, 0.78539819f, 0);
    }
    if (*(u8 **)(hero_003A70A8() + 0x1430) != 0) {
        *(u8 **)(hero_003A70A8() + 0xBD8) = *(u8 **)(hero_003A70A8() + 0x1430);
        target = *(u8 **)(hero_003A70A8() + 0x1430);
    }
    if (target != 0) {
        func_L01_004CB128(&c, target, 0);
        vec_sub_ba(v + 0x30, &c, v + 0x10);
        func_0038CF68(v + 0x30, (Vec4 *)(v + 0x30), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        if (*(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D && *(s32 *)(hero_003A70A8() + 0x16B0) == 0) {
            d = func_0038CF00(D_L01_001E29C0, &c) / 150.0f;
            ang = func_0038DAB8(*(f32 *)(v + 0x5C), 0.034906585f);
            *(f32 *)(v + 0x5C) = ang;
            w = fabs_asm(0.9f - d * 0.65f);
            func_L01_003F6F20(0, obj, 0xFF0FFF0F, &c, 0x26, -1, 4, w, -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            *(u8 **)(hero_003A70A8() + 0xBD8) = target;
        }
    }
    if (*(s16 *)(hero_003A70A8() + 0x2874) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D &&
        (*(s32 *)(hero_003A70A8() + 0x16B0) == 0 || *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        func_0038CF68(v + 0x30, (Vec4 *)(obj + 0xD0), -20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) == 0)) {
        func_0038CF68(v + 0x30, (Vec4 *)D_L01_001E29E0, 20.0f);
        vec_add_ba(v, v + 0x30, &a);
        func_L01_003F6F20(0, obj, func_L01_004CB1F0(0.99f, 150.0f), 0, 0x56, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        *(u8 **)(hero_003A70A8() + 0xBD8) = target;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        func_L01_004CB128(&c, target, 0);
        vec_sub_ba(v + 0x30, &c, v + 0x10);
        func_0038CF68(v + 0x30, (Vec4 *)(v + 0x30), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (target == 0) {
        func_0038CF68(v + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    }
    if ((hero_003A70A8()[0x25ED] == 0 && D_L01_001D6694 == 0 && *(s32 *)(hero_003A70A8() + 0x1220) >= 0x13 &&
         (*(s32 *)(D_001D52FC + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0) ||
        ((*(s32 *)(D_001D52FC + 0x1A0) & 8) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D)) {
        /* the same two statements in a do { } while (0) block as the matched twin
           func_L01_00322F80 (src/levels/shared/L01_00322F80.c); rac2 precedent for the block as a
           scheduler barrier: src/core/00124568.c cd_shutdown */
        do {
            D_L01_001E2104 = D_L01_001E2104 + 1;
            *(s32 *)(v + 0x54) = 0x11;
        } while (0);
        if (func_0038CAD0(&D_L01_001E2100) != 0) {
            if (func_L01_005118D0(-1, 1) != 0) {
                func_L01_004EA7D8(-1);
                D_L01_001E2120 = 1;
                *(s32 *)(v + 0x58) = func_L01_003F2058(D_L01_002BAE80, 0);
                func_0038CF68((u8 *)&c, (Vec4 *)(v + 0x30), func_003824E0(60.0f, 80.0f) * 0.020000001f);
                func_003A52A0(3, 0, obj);
                f13 = 0.75f;
                if (target != 0) f13 = 0.0f;
                if (D_L01_001DE360 != 0) {
                    func_L01_0035BF48(obj, v + 0x20, &c, 0x10000, D_L01_001DE340, (D_L01_002C5600 + D_001425C0[0x2F])->f6C, f13);
                    D_L01_001DE360 = 0;
                } else {
                    func_L01_0035BF48(obj, v + 0x10, &c, 0x10000, D_L01_001DE340, (D_L01_002C5600 + D_001425C0[0x2F])->f6C, f13);
                    D_L01_001DE360 = 1;
                }
                D_L01_001E2100 = 12;
                func_L01_00404A10(func_L01_003A7B38, obj);
                func_L01_003A78E8(obj);
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 || D_L01_001E2120 == 1) {
                func_003A52A0(4, 0, obj);
                D_L01_001E2120 = 0;
            }
        }
    } else {
        s32 n;
        func_L01_004EAA80();
        n = *(s32 *)(v + 0x54);
        D_L01_001E2100 = 0;
        if (n <= 0) D_L01_001E2104 = 0;
    }
    if (!((*(s32 *)(D_001D52FC + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 && func_L01_005119E0(-1) != 0 &&
          hero_003A70A8()[0x25E9] != 0)) {
        if (*(s32 *)(v + 0x58) < 0) return;
        func_L01_003F2278(*(s32 *)(v + 0x58), 0);
        *(s32 *)(v + 0x58) = -1;
    }
    if (*(s32 *)(v + 0x58) > 0) {
        if (func_L01_003F1FC0(*(s32 *)(v + 0x58) - 1, 0) == 0) {
            *(s32 *)(v + 0x58) = -1;
        }
    }
}
/* localdecomp:end func_L01_003A70A8 */

/* localdecomp:start func_L01_003A78E8 */
#include "vu0.h"
typedef int Q_003A78E8 __attribute__((mode(TI)));
typedef union { Q_003A78E8 q; f32 f[4]; } V_003A78E8;
__asm__(".extern D_L01_001DE360_003A78E8, 4");
extern s32 D_L01_001DE360_003A78E8;
__asm__(".extern D_L01_001DE340, 4");
extern s32 D_L01_001DE340;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221098[];
void func_L01_003A78E8(u8 *obj) {
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    V_003A78E8 pos, offset, step, point;
    f32 spread, scale;
    s32 i, r;
    u8 *p;
    u8 *v = *(u8 **)(obj + 0x68);
    if (D_L01_001DE360_003A78E8) pos.q = *(Q_003A78E8 *)(v + 0x10);
    else pos.q = *(Q_003A78E8 *)(v + 0x20);
    func_0038CE20(&offset, obj + 0xD0, -0.1f);
    vec_add_ba(&pos, &pos, &offset);
    func_0038CE20(&step, obj + 0xE0, 0.15f);
    vec_add_ab(&pos, &pos, &step);
    func_0038CE20(&step, obj + 0xE0, -0.033333335f);
    if (D_L01_001DE340) { spread = 0.15f; scale = 0.2f; }
    else { scale = 0.175f; spread = 0.1f; }
    for (i = 0; i < 9; i++) {
        point.f[0] = pos.f[0] + func_L01_00443A18(0.0f, spread);
        point.f[1] = pos.f[1] + func_L01_00443A18(0.0f, spread);
        point.f[2] = pos.f[2] + func_L01_00443A18(0.0f, spread);
        r = func_00382468(255);
        func_L01_0046FB40(&point, D_L01_001D66B0, 3, 0x808080, r, 127, 127, scale * 210000.0f, scale * 210000.0f, 0.0f, 1);
        p = func_L01_0046FB40(&pos, D_L01_001D66B0, 3, 0x203080, r, 16, 16, 262500.0f, 262500.0f, 0.0f, 1);
        if (p) p[2] = *D_L01_00221098[0xD4 / 4];
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L01_003A78E8 */

/* localdecomp:start func_L01_003A7B38 */
typedef struct {
    u8 pad_0[0x10];
    u8 muzzle_a[0x10];         /* 0x10: the muzzle when the flag is set */
    u8 muzzle_b[0x10];         /* 0x20: the muzzle otherwise */
    u8 pad_30[0x54 - 0x30];
    s32 timer;                 /* 0x54: the draw waits while it runs */
} N60Vars_3A7B38;
typedef struct {
    u8 pad_0[0x68];
    N60Vars_3A7B38 *vars;
} N60Moby_3A7B38;

extern s32 D_L01_001DE360;
__asm__(".extern D_L01_001DE360, 4");
extern s32 func_0038CAD0(s32 *);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32 a, f32 b);
extern void func_003D9508(void *p, s32 a, s32 b, s32 c, f32 d, f32 e, f32 f);

/* n60_muzzle_draw: the N60's muzzle for the frame of a shot: additive billboards of textures 49
   (twice, random rolls) and 11 (pushed 0.08 toward the camera), then a star of 65 at a roll of
   30-60 degrees */
void func_L01_003A7B38(N60Moby_3A7B38 *gun) {
    N60Vars_3A7B38 *vars = gun->vars;
    if (func_0038CAD0(&vars->timer))
        return;
    if (D_L01_001DE360) {
        func_003D9508(vars->muzzle_a, 0x31, 0x3F204090, 1, 0.6f, 0.0f, func_00382538());
        func_003D9508(vars->muzzle_a, 0x31, 0x3F204090, 1, 0.6f, 0.0f, func_00382538());
        func_003D9508(vars->muzzle_a, 0xB, 0x3F204090, 1, 0.6f, 0.0799999982118f, 0.0f);
        func_003D9508(vars->muzzle_a, 0x41, 0x3F909090, 1, 0.75f, 0.0f,
                      func_003824E0(30.0f, 60.0f) * 0.01745329238474369f);
    } else {
        func_003D9508(vars->muzzle_b, 0x31, 0x3F204090, 1, 0.6f, 0.0f, func_00382538());
        func_003D9508(vars->muzzle_b, 0x31, 0x3F204090, 1, 0.6f, 0.0f, func_00382538());
        func_003D9508(vars->muzzle_b, 0xB, 0x3F204090, 1, 0.6f, 0.0799999982118f, 0.0f);
        func_003D9508(vars->muzzle_b, 0x41, 0x3F909090, 1, 0.75f, 0.0f,
                      func_003824E0(30.0f, 60.0f) * 0.01745329238474369f);
    }
}
/* localdecomp:end func_L01_003A7B38 */

LINKER_REMNANT("asm/levels", func_L01_003A7D50);

/* localdecomp:start func_L01_003A7D70 */
extern void func_L01_003A7DC0(u8 *, u8 *);
extern void func_L01_003A8288(u8 *, u8 *);

void func_L01_003A7D70(u8 *obj) {
    u8 *d = *(u8 **)(obj + 0x68);
    switch (obj[0x20]) {
    case 0:
        func_L01_003A7DC0(obj, d);
        break;
    case 1:
        func_L01_003A8288(obj, d);
        break;
    }
}
/* localdecomp:end func_L01_003A7D70 */

/* localdecomp:start func_L01_003A7DC0 */
#include "vu0.h"
/* functional: high. Needs the file's vu0.h/S_3A9AC0m context */
__asm__(".extern D_L01_001E001C_003A7DC0, 16");
__asm__(".extern D_001D545C_003A7DC0, 4");
extern u8 *D_L01_001E001C_003A7DC0;
extern s32 D_001D545C_003A7DC0;
extern u8 D_001BBC40[];
extern u8 D_001BBB18[];
void func_L01_003A7DC0(u8 *m, u8 *p)
{
    extern void func_0038D328(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038D308(void *, void *);
    extern void func_003C7C38_003A7DC0(u8 *);
    extern void func_L01_004450F0(S_3A9AC0m *, int, int);
    vu0_v4 t, v, origin;
    u8 *target;
    *(s32 *)(p+0x50)=-1;
    *(s32 *)(p+0x54)=-1;
    *(s32 *)(p+0x68)=0;
    *(s32 *)(p+0x6C)=0;
    *(s32 *)(p+0x60)=0;
    *(s32 *)(p+0x64)=0;
    func_0038D328(p+0x90,m+0xF0);
    target=D_L01_001E001C_003A7DC0+(*(s32 *)(p+8)<<8);
    *(vu0_q *)(p+0x70)=*(vu0_q *)(target+0x10);
    *(vu0_q *)(p+0x80)=*(vu0_q *)(target+0xF0);
    *(vu0_q *)(m+0x10)=*(vu0_q *)(target+0x10);
    *(vu0_q *)(m+0xF0)=*(vu0_q *)(target+0xF0);
    if(*(s32 *)(p+0xC)) {
        if ((m[0xB0]!=255 && (*(u8 *)((m[0xB0]+(D_001D545C_003A7DC0<<4))+(s32)D_001BBC40) & 0x80)) ||
            (*(s32 *)(p+0x5C)!=-1 && D_001BBB18[*(s32 *)(p+0x5C)+(D_001D545C_003A7DC0<<3)])) {
            *(s32 *)(p+0x68)=1;
            *(s32 *)(p+0)=-1;
            *(s32 *)(p+4)=-1;
            if(*(f32 *)(p+0x10)!=0 || *(f32 *)(p+0x14)!=0 || *(f32 *)(p+0x18)!=0) {
                func_0038CE20(&v,p+0x90,*(f32 *)(p+0x10));
                func_0038CE20(&t,p+0xA0,*(f32 *)(p+0x14));
                vec_add_ab(&v, &v, &t);
                func_0038CE20(&t,p+0xB0,*(f32 *)(p+0x18));
                __asm__("lqc2 $vf1, %3\n\tlqc2 $vf2, %0\n\tvadd.xyz $vf2, $vf2, $vf1\n\t"
                    "lqc2 $vf1, %4\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\t"
                    "lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %2"
                    : "+m"(v), "=m"(origin), "=m"(*(vu0_v4 *)(m+0x10))
                    : "m"(t), "m"(*(vu0_v4 *)(p+0x70)) : "vf1", "vf2");
                *(vu0_q *)(target+0x10)=*(vu0_q *)(m+0x10);
            }
            if(*(f32 *)(p+0x28)!=0 || *(f32 *)(p+0x2C)!=0 || *(f32 *)(p+0x30)!=0) {
                *(f32 *)(m+0xF0)=func_0038DAB8(*(f32 *)(p+0x80),*(f32 *)(p+0x28)*0.0174532924f);
                *(f32 *)(m+0xF4)=func_0038DAB8(*(f32 *)(p+0x84),*(f32 *)(p+0x2C)*0.0174532924f);
                *(f32 *)(m+0xF8)=func_0038DAB8(*(f32 *)(p+0x88),*(f32 *)(p+0x30)*0.0174532924f);
                func_0038D308(m+0xC0,m+0xF0);
                *(vu0_q *)(target+0xF0)=*(vu0_q *)(m+0xF0);
                func_0038D308(target+0xC0,target+0xF0);
            }
            func_003C7C38_003A7DC0(target);
        }
    }
    func_L01_004450F0((S_3A9AC0m *)m,1,-1);
}
/* localdecomp:end func_L01_003A7DC0 */

/* localdecomp:start func_L01_003A8048 */
extern s32 func_L01_00456250(void *);
extern s32 func_0038CAD0(s32 *);
extern void func_L01_004AADE8(s32, s32, void *, s32);
extern u8 *D_L01_001E001C;
extern s32 D_001D545C;
extern s32 D_L01_001DE370;
extern T_3A68C0 D_L01_00237800;
extern u8 D_001BBE90[];

s32 func_L01_003A8048(O_3A68C0 *o, S_3A68C0 *p) {
    s32 ok = 1;
    if (p->x0 != -1) {
        if (!func_L01_00456250(D_L01_001E001C + (p->x0 << 8))) ok = 0;
    }
    if (p->x4 != -1) {
        if (!func_L01_00456250(D_L01_001E001C + (p->x4 << 8))) ok = 0;
    }
    if (p->xD4) {
        u16 h = o->xB2;
        s32 b;
        if (D_L01_00237800.x464[(s16)h] || (b = D_001BBE90[((s16)h >> 1) + (D_001D545C << 10)], (h & 1) ? (b >> 4) & 7 : b & 7)) ok = 1;
    }
    if (p->x68 != ok) {
        if (p->x6C == 0) p->x6C = D_L01_001DE370;
        if (func_0038CAD0(&p->x6C)) {
            s32 a, f;
            p->x68 = ok;
            if (p->xC && ok) {
                p->x0 = -1;
                p->x4 = -1;
            }
            if (ok) {
                a = p->x40;
                if (a < 0) goto done;
                f = p->x48;
            } else {
                a = p->x44;
                if (a < 0) goto done;
                f = p->x4C;
            }
            if (f == 0) func_L01_004AADE8(a, 0, D_L01_001E001C + (p->x8 << 8), 0);
        }
    } else {
        p->x6C = 0;
    }
done:
    if (p->xD4 && ok) {
        u16 h = o->xB2;
        if (h & 1) {
            u8 *q = &D_001BBE90[((s16)h >> 1) + (D_001D545C << 10)];
            if (((*q >> 4) & 7) != 7) *q += 16;
        } else {
            u8 *q = &D_001BBE90[((s16)h >> 1) + (D_001D545C << 10)];
            if ((*q & 7) != 7) *q += 1;
        }
    }
    return p->x68;
}
/* localdecomp:end func_L01_003A8048 */

/* localdecomp:start func_L01_003A8288 */
extern u8 *D_L01_001E001C;
extern u8 D_001A30B0[];
static __inline__ void stop_003A8288(s32 id, u8 *moby) {
    extern void func_003A4F28(int);
    if (id != -1) {
        u8 *entry = D_001A30B0 + (id << 7);
        if (*(u8 **)(entry + 0xDC) == moby && entry[0xD0]) func_003A4F28(id);
    }
}
void func_L01_003A8288(u8 *object, u8 *state) {
    extern s32 func_L01_003A8048(O_3A68C0 *o, S_3A68C0 *p);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_003C4360(f32 *, f32, f32, f32, f32);
    extern void func_0038CF68(u8 *, Vec4 *, f32);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038D308(void *, void *);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_003C7C38(void *);
    extern s32 func_L01_004AA710(void *, s32);
    Vec4 vectors[5];
    u8 *moby;
    Vec4 *origin, *position;
    s32 rotate, changed;
    f32 distance;
    vectors[0].q = *(u128_t *)(object + 0x10);
    vectors[1].q = *(u128_t *)(object + 0xF0);
    func_L01_003A8048((O_3A68C0 *)object, (S_3A68C0 *)state);
    moby = D_L01_001E001C + (*(s32 *)(state + 8) << 8);
    if (*(f32 *)(state + 0x10) != 0.0f || *(f32 *)(state + 0x14) != 0.0f || *(f32 *)(state + 0x18) != 0.0f) {
        rotate = 1;
        if (*(f32 *)(state + 0x28) == 0.0f && *(f32 *)(state + 0x2C) == 0.0f) {
            rotate = 0;
            if (*(f32 *)(state + 0x30) != 0.0f) rotate = 1;
        }
        origin = (Vec4 *)(state + 0x70);
        vectors[2].q = origin->q;
        if (*(s32 *)(state + 0x68)) {
            func_0038CE20(&vectors[4], state + 0x90, *(f32 *)(state + 0x10));
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            func_0038CE20(&vectors[4], state + 0xA0, *(f32 *)(state + 0x14));
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            func_0038CE20(&vectors[4], state + 0xB0, *(f32 *)(state + 0x18));
            vec_add_ab(&vectors[2], &vectors[2], &vectors[4]);
        }
        position = (Vec4 *)(object + 0x10);
        vec_sub_ba(&vectors[4], &vectors[2], position);
        distance = func_0038CEA8(&vectors[4]);
        func_003C4360((f32 *)(state + 0x60), distance, *(f32 *)(state + 0x20) * 0.0004000000189989805f, *(f32 *)(state + 0x24) * 0.0004000000189989805f, *(f32 *)(state + 0x1C) * 0.020000001415610313f);
        func_0038CF68((u8 *)&vectors[4], &vectors[4], *(f32 *)(state + 0x60));
        vec_add_ab(position, position, &vectors[4]);
        if (rotate) {
            f32 length, fraction;
            vectors[4].f[0] = *(f32 *)(state + 0x10);
            vectors[4].f[1] = *(f32 *)(state + 0x14);
            vectors[4].f[2] = *(f32 *)(state + 0x18);
            length = func_0038CEA8(&vectors[4]);
            fraction = func_0038CF00(position, origin) / length;
            *(f32 *)(object + 0xF0) = func_0038DAB8(*(f32 *)(state + 0x80), *(f32 *)(state + 0x28) * fraction * 0.01745329238474369f);
            *(f32 *)(object + 0xF4) = func_0038DAB8(*(f32 *)(state + 0x84), *(f32 *)(state + 0x2C) * fraction * 0.01745329238474369f);
            *(f32 *)(object + 0xF8) = func_0038DAB8(*(f32 *)(state + 0x88), *(f32 *)(state + 0x30) * fraction * 0.01745329238474369f);
            func_0038D308(object + 0xC0, object + 0xF0);
        }
    } else {
        rotate = 1;
        vectors[3].q = *(u128_t *)(state + 0x80);
        if (*(s32 *)(state + 0x68)) {
            vectors[3].f[0] += *(f32 *)(state + 0x28);
            vectors[3].f[1] += *(f32 *)(state + 0x2C);
            vectors[3].f[2] += *(f32 *)(state + 0x30);
        }
    }
    changed = 0;
    if (rotate && func_L01_0040E548(&vectors[1], object + 0xF0) > 3.0461741573617473e-08f) changed = 1;
    else if (func_L01_0040E548(&vectors[0], object + 0x10) > 1.0000001111620804e-06f) changed = 1;
    if (changed) {
        if (*(s16 *)(moby + 0xAA) == 0x1C28 && !*(s32 *)(state + 0x58)) {
            s32 id = *(s32 *)(state + 0xD0);
            u8 *entry;
            if (id == -1 || (entry = D_001A30B0 + (id << 7), *(u8 **)(entry + 0xDC) != moby) || !entry[0xD0]) {
                *(s32 *)(state + 0xD0) = func_003A52A0(0, 4, moby);
            }
        }
        *(u128_t *)(moby + 0x10) = *(u128_t *)(object + 0x10);
        if (rotate) {
            *(u128_t *)(moby + 0xF0) = *(u128_t *)(object + 0xF0);
            func_0038D308(moby + 0xC0, moby + 0xF0);
        }
        func_003C7C38(moby);
        if (*(unsigned long *)(state + 0x48) == 0) return;
        if (*(s32 *)(state + 0x68)) {
            if (*(s32 *)(state + 0x40) >= 0 && *(s32 *)(state + 0x48) && !func_L01_004AA710(moby, *(s32 *)(state + 0x50))) {
                *(s32 *)(state + 0x50) = func_003A52A0(*(s32 *)(state + 0x40), 4, moby);
            }
            stop_003A8288(*(s32 *)(state + 0x54), moby);
            *(s32 *)(state + 0x54) = -1;
        } else {
            if (*(s32 *)(state + 0x44) >= 0 && *(s32 *)(state + 0x4C) && !func_L01_004AA710(moby, *(s32 *)(state + 0x54))) {
                *(s32 *)(state + 0x54) = func_003A52A0(*(s32 *)(state + 0x44), 4, moby);
            }
            stop_003A8288(*(s32 *)(state + 0x50), moby);
            *(s32 *)(state + 0x50) = -1;
        }
    } else {
        stop_003A8288(*(s32 *)(state + 0x54), moby);
        *(s32 *)(state + 0x54) = -1;
        stop_003A8288(*(s32 *)(state + 0x50), moby);
        *(s32 *)(state + 0x50) = -1;
        stop_003A8288(*(s32 *)(state + 0xD0), moby);
        *(s32 *)(state + 0xD0) = -1;
    }
}
/* localdecomp:end func_L01_003A8288 */

/* localdecomp:start func_L01_003A8850 */
#include "vu0.h"
typedef struct {
    u8 header[0x40];
    s32 colors[4];
    f32 uv[8];
    u8 pad70[0x20];
} Primitive_003A8850;
extern s32 D_L01_001DBCA0;
__asm__(".extern D_L01_001DBCA0, 16");
extern u8 D_001A4EC0[];
extern Vec4 D_L01_001D7C50[];
void func_L01_003A8850(Obj003A7510 *object) {
    extern void func_003D93B0(void *, s32, s32, s32);
    extern s32 func_L01_00448CC0(f32, f32, f32, f32);
    extern void func_0038CF68(u8 *, Vec4 *, f32);
    extern void func_0038CE90(u8 *, u8 *, u8 *);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_003D2DA0(void *, s32, s32);
    extern f32 func_00382538(void);
    Primitive_003A8850 prim;
    Vec4 basis[3];
    Vec4 pos;
    Vec4 temp;
    Vec4 rotation[3];
    Vec4 *out;
    Vec4 *corners;
    u8 *m = (u8 *)object;
    f32 angle;
    f32 scale;
    f32 alpha;
    s32 color;
    s32 i;
    s32 j;
    D_L01_001DBCA0 |= 1;
    func_003D93B0(&prim, 0x3F, 1, 0x80);
    angle = 0.0f;
    alpha = 223.0f;
    scale = 0.8f;
    switch (object->timer) {
    case 1: alpha = 239.0f; scale = 0.4f; break;
    case 3: alpha = 127.0f; scale = 1.0f; break;
    case 4: alpha = 127.0f; scale = 0.75f; break;
    case 2:
    case 5: alpha = 175.0f; scale = 0.8f; break;
    }
    scale *= *(f32 *)(m + 0x1C);
    color = func_L01_00448CC0(128.0f,128.0f,128.0f,alpha);
    prim.colors[3] = color;
    prim.colors[2] = color;
    prim.colors[1] = color;
    prim.colors[0] = color;
    prim.uv[0] = 0.0f;
    prim.uv[1] = 0.0f;
    prim.uv[2] = 0.0f;
    prim.uv[3] = 1.0f;
    prim.uv[4] = 1.0f;
    prim.uv[5] = 0.0f;
    prim.uv[6] = 1.0f;
    prim.uv[7] = 1.0f;
    pos = *(Vec4 *)(m + 0x10);
    basis[0] = *(Vec4 *)(m + 0xC0);
    func_0038CF68((u8 *)&basis[0], &basis[0], 1.0f);
    func_0038CE90((u8 *)&basis[1], (u8 *)&basis[0], D_001A4EC0);
    func_0038CF68((u8 *)&basis[1], &basis[1], 1.0f);
    func_0038CE90((u8 *)&basis[2], (u8 *)&basis[1], (u8 *)&basis[0]);
    func_0038D890(&basis[0], &basis[0], &basis[2], 1.5707964f);
    func_0038D890(&basis[1], &basis[1], &basis[2], 1.5707964f);
    if (angle != 0.0f) {
        temp.q = 0;
        temp.f[0] = angle;
        func_0038D308(rotation, &temp);
        func_0038D5F0(basis, basis, rotation);
    }
    func_0038CE20(&temp, &basis[1], scale * -1.75f);
    vec_add_ab(&pos, &pos, &temp);
    out = (Vec4 *)&prim;
    corners = D_L01_001D7C50;
    i = 3;
    do {
        func_0038CE20(out, corners, scale + scale);
        corners++;
        func_0038D028(out, out, basis);
        out++;
    } while (--i >= 0);
    func_003D2DA0(&prim, 0, 0);
    angle = func_00382538();
    func_003D93B0(&prim, 0x41, 1, 0x80);
    pos = *(Vec4 *)(m + 0x10);
    basis[0] = *(Vec4 *)(m + 0xC0);
    func_0038CF68((u8 *)&basis[0], &basis[0], 1.0f);
    func_0038CE90((u8 *)&basis[1], (u8 *)&basis[0], D_001A4EC0);
    func_0038CF68((u8 *)&basis[1], &basis[1], 1.0f);
    func_0038CE90((u8 *)&basis[2], (u8 *)&basis[1], (u8 *)&basis[0]);
    if (angle != 0.0f) {
        temp.q = 0;
        temp.f[0] = angle;
        func_0038D308(rotation, &temp);
        func_0038D5F0(basis, basis, rotation);
    }
    func_0038CE20(&temp, &basis[0], 0.1f);
    vec_add_ab(&pos, &pos, &temp);
    out = (Vec4 *)&prim;
    j = 3;
    do {
        func_0038CE20(out, &D_L01_001D7C50[3 - j], scale * 1.8f);
        j--;
        func_0038D028(out, out, basis);
        out++;
    } while (j >= 0);
    func_003D2DA0(&prim, 0, 0);
}
/* localdecomp:end func_L01_003A8850 */

/* localdecomp:start func_L01_003A8C98 */
extern void func_003C2880(Obj_003A5118 *);

extern void func_L01_003A8850(Obj003A7510 *);
extern void func_L01_00404808(void (*)(Obj003A7510 *), Obj003A7510 *);

void func_L01_003A8C98(Obj003A7510 *obj) {
    obj->timer++;
    func_L01_00404808(func_L01_003A8850, obj);
    if (obj->timer >= 7) {
        ((void (*)(Obj003A7510 *))func_003C2880)(obj);
    }
}
/* localdecomp:end func_L01_003A8C98 */

/* localdecomp:start func_L01_003A8CF0 */

extern u8 D_001A4EC0[];
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(u8 *, Vec4 *, f32);
extern void func_0038CE90(u8 *, u8 *, u8 *);

u8 *func_L01_003A8CF0(u8 *parent, Vec4 *a1, Vec4 *a2, f32 scale)
{
    Vec4 pos;
    Vec4 rot;
    u8 *m;
    Vec4 *rp = &rot;

    pos = *a1;
    rot = *a2;
    m = func_003C24B0(6387, 128);
    if (m != 0) {
        m[48] = 255;
        *(s16 *)(m + 50) = 255;
        m[49] = 1;
        m[32] = 0;
        *(u8 **)(m + 184) = parent;
        *(u128_t *)(m + 16) = pos.q;
        *(u16 *)(m + 52) |= 0x100;
        *(f32 *)(*(u8 **)(m + 104) + 16) = scale;
        *(f32 *)(m + 28) = scale;
        if (rp->f[0] != 0.0f || rp->f[1] != 0.0f || rp->f[2] != 0.0f) {
            func_0038CF68(m + 192, rp, 1.0f);
            func_0038CE90(m + 208, m + 192, D_001A4EC0);
            func_0038CF68(m + 208, (Vec4 *)(m + 208), 1.0f);
            func_0038CE90(m + 224, m + 208, m + 192);
        } else {
            *(u128_t *)(m + 192) = *(u128_t *)(parent + 192);
            *(u128_t *)(m + 208) = *(u128_t *)(parent + 208);
            *(u128_t *)(m + 224) = *(u128_t *)(parent + 224);
        }
    }
    return m;
}
/* localdecomp:end func_L01_003A8CF0 */

/* localdecomp:start func_L01_003A8E50 */
typedef struct { u8 pad[0x18]; u8 b18,b19; u16 h1A; u8 tail[0x14]; } Hit_003A8E50;
extern u8 *D_L01_001EAA18[];
void func_L01_003A8E50(u8 *m) {
    extern s32 func_L01_00446780(void *,f32,void *,s32,f32,f32,s32,s32,s32);
    extern void func_L01_004450F0(S_3A9AC0m *,int,int);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_0046C470(void *,void *,s32,s32,s32,s32,s32,s32,f32);
    extern void func_L01_00446760(void *,void *,s32,f32,void *);
    extern void func_L01_004CB320(void);
    extern void func_L01_004CB358(void);
    extern s32 func_003D3CB0(void *,void *,s32,void *,void *);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_003D4D00(void *,s32,void *,void *,f32);
    extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void func_L01_003A94A8(u8 *);
    extern void func_L01_00404A10(void (*)(u8 *),u8 *);
    Vec4 pos, direction, up, side, end;
    u8 *position;
    Vec4 *effect;
    Hit_003A8E50 hit;
    Vec4 impulse;
    Hit_003A8E50 hit2;
    Vec4 tmp1,tmp2;
    V_3A7C18 *p=*(V_3A7C18 **)(m+0x68);
    f32 sn,cs;
    s32 did_hit;
    u8 *other;
    if (++p->f18>240) {
        func_L01_00446780(m,0.6f,m+0x10,0x10001,p->f14,0.0f,0,1,0);
        func_L01_004450F0((S_3A9AC0m *)m,1,-1);
    }
    direction.q=p->q0;
    qzero(&up);
    up.f[2]=1.0f;
    func_0038CE90((u8 *)&side,(u8 *)&up,(u8 *)&direction);
    func_0038CF68((u8 *)&side,&side,1.0f);
    position=m+0x10;
    effect=&pos;
    qzero(&pos);
    sn=func_0038D098(p->f20)*0.25f;
    cs=func_0038D0B0(p->f20)*0.25f;
    func_0038CF68((u8 *)&side,&side,sn);
    func_0038CF68((u8 *)&up,&up,cs);
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(up));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(m+0x10)));
        __asm__("sqc2 %1, %0" : "=m"(tmp1) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
    }
    vec_add_ba(&pos,&pos,&side);
    vec_add_ba(&pos,&pos,&tmp1);
    func_L01_0046C470(effect,D_L01_001D66B0,0x60202080,16,0,0,64,0,0.75f);
    qzero(&up);qzero(&pos);
    up.f[2]=1.0f;
    func_0038CE90((u8 *)&side,(u8 *)&up,(u8 *)&direction);
    func_0038CF68((u8 *)&side,&side,1.0f);
    func_0038CF68((u8 *)&side,&side,-sn);
    func_0038CF68((u8 *)&up,&up,-cs);
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(up));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(m+0x10)));
        __asm__("sqc2 %1, %0" : "=m"(tmp2) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
    }
    vec_add_ba(&pos,&pos,&side);
    vec_add_ab(&pos,&pos,&tmp2);
    func_L01_0046C470(effect,D_L01_001D66B0,0x60202080,16,0,0,64,0,0.75f);
    p->f20-=0.25f;
    if(p->f20 < -3.1415927410125732f) p->f20=3.1415927410125732f;
    switch(m[0x20]) {
    case 0:
    vec_add_ba(&end,(Vec4 *)(m+0x10),(Vec4 *)p);
        func_L01_00446760(&hit,m,(s32)((Vec4 *)p)->f[3],p->f14,p);
        hit.h1A=*(u16 *)(m+0xAA);
        func_L01_004CB320();
        did_hit=func_003D3CB0(position,&end,0,m,&hit);
        if(did_hit) {
            other=D_L01_001EAA18[0];
            if(other && *(s16 *)(other+0xAA)==0x186D && other[0x20]!=2 && other[0x20]!=5) other[0x20]=4;
        }
        func_L01_004CB358();
        if(did_hit) {
            if(D_L01_001EAA18[0]) {
                if(D_L01_001EAA18[0]==p->parent) goto keep_moving;
                impulse.q=p->q0;
                func_0038CE20(&impulse,&impulse,1.5f);
                impulse.f[2]=1.0f;
                impulse.f[3]=5627.9248046875f;
                func_L01_00446760(&hit2,m,(s32)((Vec4 *)p)->f[3],p->f14,&impulse);
                hit2.b19=1;hit2.h1A=*(u16 *)(m+0xAA);hit2.b18=0;
                func_003D4D00(m+0x10,0,m,&hit2,0.6f);
                func_L01_004450F0((S_3A9AC0m *)m,1,-1);
                return;
            } else {
                impulse.q=p->q0;
                func_0038CE20(&impulse,&impulse,3.0f);
                impulse.f[2]=1.0f;
                impulse.f[3]=5627.9248046875f;
                func_L01_00446760(&hit2,m,(s32)((Vec4 *)p)->f[3],p->f14,&impulse);
                hit2.b19=1;hit2.h1A=*(u16 *)(m+0xAA);hit2.b18=0;
                func_003D4D00(m+0x10,0,m,&hit2,0.6f);
                func_L01_004450F0((S_3A9AC0m *)m,1,-1);
                return;
            }
        }
keep_moving:
        *(u128_t *)(m+0x10)=end.q;
        func_0038CE20(&impulse,p,-0.5f);
        break;
    case 1:
        func_L01_003303B8(position,0,10,10,10,10,10,0,0.25f,0.0f,0.0f,2.0f,
            0,1,0,0,0,0,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0);
        func_003C2880((Obj_003A5118 *)m);
        return;
    }
    func_L01_00404A10(func_L01_003A94A8,m);
}
/* localdecomp:end func_L01_003A8E50 */

/* localdecomp:start func_L01_003A93A0 */


extern u8 *func_003C24B0(int, int);
extern f32 func_00382538(void);
extern void func_0038D308(void *, void *);

u8 *func_L01_003A93A0(u8 *parent, s128_3A7C18 *a, s128_3A7C18 *pos, int n, f32 f) {
    u8 *m = func_003C24B0(6390, 128);
    V_3A7C18 *pv;

    if (m != 0) {
        m[0x30] = 0xFF;
        *(s16 *)(m + 0x32) = 0xFF;
        m[0x31] = 1;
        m[0x20] = 0;
        pv = *(V_3A7C18 **)(m + 0x68);
        *(long *)(m + 0x38) = *(long *)(parent + 0x38);
        *(s128_3A7C18 *)(m + 0x10) = *pos;
        pv->q0 = *a;
        pv->f14 = f;
        pv->parent = parent;
        pv->f20 = func_00382538();
        *(u16 *)(m + 0x34) |= 0x208;
        *(f32 *)((u8 *)pv + 0xC) = (f32)n;
        *(s128_3A7C18 *)(m + 0xF0) = *(s128_3A7C18 *)(parent + 0xF0);
        func_0038D308(m + 0xC0, m + 0xF0);
        m[0x23] = 0x80;
        *(u16 *)(m + 0x34) |= 0x100;
        pv->f18 = 0;
    }
    return m;
}
/* localdecomp:end func_L01_003A93A0 */

/* localdecomp:start func_L01_003A94A8 */
#include "vu0.h"
typedef struct {
    Vec4 v[4];
    s32 color[4];
    f32 uv[8];
    long zero, texture, clamp, primitive;
} Packet_003A94A8;
extern u8 D_L01_001E29C0[];
extern const f32 effectUV_003A94A8[4][2] __asm__("D_L01_001DE378") __attribute__((section(".sdata")));
/* Draw the glow and two textured quads, scrolling U in the second pass. */
void func_L01_003A94A8(u8 *obj) {
    extern void func_0038CE90(u8 *, u8 *, u8 *);
    extern f32 func_L01_00443A18(f32, f32);
    extern long func_00389598(s32);
    extern void func_003D2DA0(void *, f32 *, s32);
    Vec4 origin;
    Packet_003A94A8 packet;
    Vec4 sideA, sideB, axis, endpoint, vertex, offsetVertex;
    u8 *vars;
    f32 scale;
    s32 i;
    s32 j;
    f32 *textureU, *textureV;

    origin = *(Vec4 *)(obj + 0x10);
    vars = *(u8 **)(obj + 0x68);
    func_003D9508(&origin, 0x41, 0x40206080, 1, 0.75f, 0.01f, func_00382538());
    func_0038CF68((u8 *)&endpoint, (Vec4 *)vars, -3.0f);
    vec_add_ab(&endpoint, &origin, &endpoint);
    scale = func_L01_00443A18(0.0f, 0.2f);
    vec_sub_ba(&axis, &origin, &endpoint);

    vec_sub_ab(&sideA, &origin, D_L01_001E29C0);
    vec_sub_ab(&sideB, &endpoint, D_L01_001E29C0);
    func_0038CE90((u8 *)&sideA, (u8 *)&sideA, (u8 *)&axis);
    func_0038CF68((u8 *)&sideA, &sideA, scale + 0.75f);
    func_0038CE90((u8 *)&sideB, (u8 *)&sideB, (u8 *)&axis);
    func_0038CF68((u8 *)&sideB, &sideB, scale + 0.75f);
    packet.texture = func_00389598(0x3F);
    packet.clamp = 0xFF9000000260L;
    packet.primitive = 0x8000000048L;
    packet.zero = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x50206080;
    {
        textureU = &packet.uv[0];
        textureV = &packet.uv[1];
        for (i = 0; i < 4; i++) {
            textureU[i * 2] = effectUV_003A94A8[i][0];
            textureV[i * 2] = effectUV_003A94A8[i][1];
        }
    }
    /* The packet receives a copy of the vertex written by the VU. */
    vec_sub_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[0] = vertex;
    vec_add_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[1] = vertex;
    vec_sub_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[2] = vertex;
    vec_add_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[3] = vertex;
    func_003D2DA0(&packet, 0, 0);
    *(f32 *)(vars + 0x1C) += 0.15f;
    if (*(f32 *)(vars + 0x1C) >= 4.0f)
        *(f32 *)(vars + 0x1C) -= 4.0f;
    vec_sub_ba(&axis, &origin, &endpoint);

    vec_sub_ba(&sideA, &origin, D_L01_001E29C0);
    vec_sub_ab(&sideB, &endpoint, D_L01_001E29C0);
    func_0038CE90((u8 *)&sideA, (u8 *)&sideA, (u8 *)&axis);
    func_0038CF68((u8 *)&sideA, &sideA, 0.15f);
    func_0038CE90((u8 *)&sideB, (u8 *)&sideB, (u8 *)&axis);
    func_0038CF68((u8 *)&sideB, &sideB, 0.4f);
    packet.texture = func_00389598(0x3D);
    packet.clamp = 0xFF9000000260L;
    packet.primitive = 0x8000000048L;
    packet.zero = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x80202080;
    {
        for (j = 0; j < 4; j++) {
            f32 scroll = *(f32 *)(vars + 0x1C);
            textureU[j * 2] = effectUV_003A94A8[j][0] + scroll;
            textureV[j * 2] = effectUV_003A94A8[j][1];
        }
    }
    vec_sub_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[0] = vertex;
    vec_add_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[1] = vertex;
    vec_sub_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[2] = vertex;
    vec_add_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[3] = vertex;
    func_003D2DA0(&packet, 0, 0);
}
/* localdecomp:end func_L01_003A94A8 */

/* localdecomp:start func_L01_003A9928 */
void func_L01_003A9928(u8 *obj) {
    *(u16 *)(obj + 52) |= 2;
}
/* localdecomp:end func_L01_003A9928 */

/* localdecomp:start func_L01_003A9938 */
void func_L01_003A9938(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x34) = (u16) ((*(u16 *)((u8 *)arg0 + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9938 */

/* localdecomp:start func_L01_003A9948 */
void func_L01_003A9948(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x34) = (u16) ((*(u16 *)((u8 *)arg0 + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9948 */

/* localdecomp:start func_L01_003A9958 */
void func_L01_003A9958(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x34) = (u16) ((*(u16 *)((u8 *)arg0 + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9958 */

/* localdecomp:start func_L01_003A9968 */
void func_L01_003A9968(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x34) = (u16) ((*(u16 *)((u8 *)arg0 + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9968 */

/* localdecomp:start func_L01_003A9978 */
#include "vu0.h"
typedef struct { u8 pad[0x1A]; u16 h1A; u8 tail[0x14]; } Hit_003A9978;
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_003A9978;
typedef struct { u8 pad00[0x18]; u8 *moby; u8 pad1C[4]; vu0_v4 pos; u8 pad30[0x10]; vu0_v4 normal; } Coll_003A9978;
extern u8 D_001A4BE0[];
extern u8 D_L01_001EAA00[];

static __inline__ s32 trace_003A9978(void *a, void *b, s32 mask, void *par, void *hit)
{
    extern void func_L01_004CB320(void);
    extern void func_L01_004CB358(void);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    s32 r;
    u8 *t;

    func_L01_004CB320();
    r = func_003D3CB0(a, b, mask, par, hit);
    if (r != 0) {
        t = *(u8 **)(D_L01_001EAA00 + 0x18);
        if (t != 0 && *(s16 *)(t + 0xAA) == 0x186D && t[0x20] != 2 && t[0x20] != 5) {
            t[0x20] = 4;
        }
    }
    func_L01_004CB358();
    return r;
}

void func_L01_003A9978(u8 *obj)
{
    extern s32 func_L01_00367080(void *, void *, void *, void *);
    extern void func_L01_00367260(void *, s32, s32, void *, void *, s32);
    extern void func_L01_00367430(void *, f32);
    extern void func_L01_00446760(void *, void *, s32, f32, void *);
    extern s32 func_L01_00366FC8(void);
    extern f32 func_0038CED8(void *);
    extern void func_003C4138(f32 *, f32, f32);
    extern void func_00382580(void *, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_00404A10(void (*)(u8 *), u8 *);
    extern void func_L01_003AA120(u8 *);
    vu0_v4 pos;
    vu0_q qa, qb, qr;
    vu0_v4 dir;
    vu0_v4 scratch;
    Hit_003A9978 hit;
    u8 *p;
    u8 *o;
    u8 *hero;
    s32 limit;
    s32 flags;
    s32 got;
    s32 i;
    s32 r;
    s32 c1, c2;
    f32 w;
    f32 alpha;
    u8 *eff;
    Coll_003A9978 *e;

    *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    limit = 30;
    p = *(u8 **)(obj + 0x68);
    if (*(f32 *)(p + 0x30) < 2.0f) {
        limit = 20;
    }
    if (limit < *(u16 *)(obj + 0x96)) {
        f32 down = *(f32 *)(p + 0x1C);
        down -= 0.015f;
        *(f32 *)(p + 0x1C) = down;
        if (down <= 0.0f) {
            func_L01_004450F0((S_3A9AC0m *)obj, 1, -1);
        }
    } else {
        w = *(f32 *)(p + 0x1C);
        w += 0.015f;
        *(f32 *)(p + 0x1C) = w;
        if (0.4f < w) {
            *(f32 *)(p + 0x1C) = 0.4f;
        }
    }
    alpha = *(f32 *)(p + 0x1C);
    switch (obj[0x20]) {
    case 0:
        __asm__ __volatile__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qa), "=j"(qb) : "m"(*(vu0_v4 *)(p + 0x10)), "m"(*(vu0_v4 *)p));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qr));
        if (func_L01_00367080(p + 0x20, &pos, &dir, &scratch) != 0) {
            pos = dir;
            func_L01_00367260(obj, 0, 1, p + 0x20, &dir, 0x2F2020FF);
            o = (u8 *)func_00382348(*(u8 **)(obj + 0xB8));
            func_L01_00367430(obj, (f32)o[0x16]);
        } else {
            func_L01_00367260(obj, 0, 0, D_L01_001D66B0, D_L01_001D66B0, 0x2F2020FF);
        }
        flags = 1;
        o = (u8 *)func_00382348(*(u8 **)(obj + 0xB8));
        if (o != 0 && o[0x2F] != 0) {
            flags = 0x10000;
        }
        func_L01_00446760(&hit, obj, flags, *(f32 *)(p + 0x30), p);
        hit.h1A = *(u16 *)(obj + 0xAA);
        if (func_L01_00366FC8() != 0) {
            *(s32 *)(((Hero_003A9978 *)D_001A4BE0)->moby + 0x98) = 0;
        }
        got = trace_003A9978(p + 0x20, p + 0x10, 0x10, *(u8 **)(obj + 0xB8), &hit);
        hero = ((Hero_003A9978 *)D_001A4BE0)->moby;
        *(s32 *)(hero + 0x98) = *(s32 *)(*(u8 **)(hero + 0x24) + 0x10);
        if (got != 0 && ((Coll_003A9978 *)D_L01_001EAA00)->moby != 0) {
            got = trace_003A9978(p + 0x20, p + 0x10, 0x12, *(u8 **)(obj + 0xB8), 0);
        }
        if (*(u8 **)(obj + 0xB8) != 0) {
            o = (u8 *)func_00382348(*(u8 **)(obj + 0xB8));
            if (o != 0 && o[0x2F] == 0) {
                func_L01_00446760(&hit, obj, 0x10000, *(f32 *)(p + 0x30) * 0.25f, p);
                hit.h1A = *(u16 *)(obj + 0xAA);
                trace_003A9978(p + 0x20, p + 0x10, 0x10, *(u8 **)(obj + 0xB8), &hit);
            }
        }
        if (got != 0) {
            e = (Coll_003A9978 *)D_L01_001EAA00;
            if (func_0038D160(e->normal.z, func_0038CED8(&e->normal)) < 0.43633232f) {
                func_003C4138(&pos.z, e->pos.z, 0.5f);
            } else {
                pos = e->pos;
            }
        }
        *(vu0_v4 *)(p + 0x10) = pos;
        *(f32 *)(p + 0x1C) = alpha;
        break;
    case 1:
        func_L01_00367260(obj, 0, 0, D_L01_001D66B0, D_L01_001D66B0, 0x2F2020FF);
        func_003C2880((Obj_003A5118 *)obj);
        return;
    }
    pos = *(vu0_v4 *)(p + 0x10);
    pos.z -= *(f32 *)(p + 0x1C) * 0.5f;
    for (i = 1; i >= 0; i--) {
        c1 = 0x202080;
        c2 = 0x2040DD;
        if (*(f32 *)(p + 0xC) != 0.0f && D_001D545C == 1) {
            c1 = 0x208020;
            c2 = 0x20DD40;
        }
        func_00382580(&dir, 0.20000002f, 0.26000002f);
        if (dir.z < 0.0f) {
            dir.z = -dir.z;
        }
        r = (s32)func_L01_00443A18(2.0f, 5.0f);
        eff = func_L01_004713C8(&pos, &dir, 8, c1, r, 0x7F, 0x7F, func_003824E0(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.00584f, 6);
        if (eff != 0) {
            eff[2] = *D_L01_00221098[0xD4 / 4];
        }
        r = (s32)func_L01_00443A18(2.0f, 5.0f);
        eff = func_L01_004713C8(&pos, &dir, 8, c2, r, 0x30, 0x30, func_003824E0(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.00584f, 0);
        if (eff != 0) {
            eff[2] = *D_L01_00221098[0xD4 / 4];
        }
    }
    func_L01_00404A10(func_L01_003AA120, obj);
}
/* localdecomp:end func_L01_003A9978 */

/* localdecomp:start func_L01_003AA018 */
#include "vu0.h"
u8 *func_L01_003AA018(u8 *parent, u128_t *a, u128_t *position, s32 count, f32 factor) {
    extern u8 *func_003C24B0(s32, s32);
    u8 *m = func_003C24B0(6457, 128);
    u8 *v;
    f32 tenth;
    if (m != 0) {
        m[0x30] = 255;
        *(s16 *)(m + 0x32) = 255;
        m[0x31] = 1;
        m[0x20] = 0;
        v = *(u8 **)(m + 0x68);
        tenth = 0.1f;
        *(long *)(m + 0x38) = *(long *)(parent + 0x38);
        *(u128_t *)(m + 0x10) = *position;
        *(u128_t *)(v + 0x00) = *a;
        *(u128_t *)(v + 0x10) = *position;
        *(u128_t *)(v + 0x20) = *position;
        *(f32 *)(v + 0x1C) = 1.0f;
        *(f32 *)(v + 0x2C) = tenth;
        *(s16 *)(m + 0x96) = 0;
        *(s32 *)(m + 0x48) = 0;
        *(f32 *)(v + 0x0C) = (f32)count;
        *(u8 **)(m + 0xB8) = parent;
        *(f32 *)(v + 0x30) = factor;
        m[0x23] = 128;
        qzero(m + 0xF0);
        *(u16 *)(m + 0x34) |= 0x100;
    }
    return m;
}
/* localdecomp:end func_L01_003AA018 */

/* localdecomp:start func_L01_003AA120 */
extern s32 D_L01_001DE398;
extern s32 D_L01_001DE39C;
extern u32 D_L01_001DE3A0;
extern u32 D_L01_001DE3A4;
__asm__(".extern D_L01_001DE398, 4");
__asm__(".extern D_L01_001DE39C, 4");
__asm__(".extern D_L01_001DE3A0, 4");
__asm__(".extern D_L01_001DE3A4, 4");
void func_L01_003AA120(u8 *self) {
    extern void func_L01_0040A8C0(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_00382538(void);
    u128_t a, b;
    u8 *p = *(u8 **)(self + 0x68);
    if (!p) return;
    *(f32 *)(self + 0x48) += 0.04f;
    if (*(f32 *)(self + 0x48) >= 4.0f) *(f32 *)(self + 0x48) -= 4.0f;
    if (*(f32 *)(p + 0x30) > 3.0f) {
        u8 *r;
        u8 *s;
        f32 angle;
        f32 size0, size1, size2;
        a = *(u128_t *)(p + 0x20);
        b = *(u128_t *)(p + 0x10);
        func_L01_0040A8C0(&a, &b, D_L01_001DE39C, 1, D_L01_001DE3A0, D_L01_001DE3A0, D_L01_001DE3A0, D_L01_001DE3A0, *(f32 *)(p + 0x1C), 1.0f, *(f32 *)(self + 0x48));
        a = *(u128_t *)(p + 0x20);
        b = *(u128_t *)(p + 0x10);
        func_L01_0040A8C0(&a, &b, D_L01_001DE39C, 1, D_L01_001DE3A4, D_L01_001DE3A4, D_L01_001DE3A4, D_L01_001DE3A4, *(f32 *)(p + 0x1C) * 0.5f, 1.0f, -*(f32 *)(self + 0x48));
        r = p + 0x20;
        s = p + 0x10;
        *(f32 *)(self + 0xF0) = func_0038DAB8(*(f32 *)(self + 0xF0), 0.10471975803375244f);
        *(f32 *)(self + 0xF4) = func_0038DB00(*(f32 *)(self + 0xF4), 0.10471975803375244f);
        func_003D9508(r, 0x31, 0x7F2020FF, 1, *(f32 *)(p + 0x1C) * 4.0f, 0.35f, *(f32 *)(self + 0xF0));
        func_003D9508(r, 0x31, 0x7F2020FF, 1, *(f32 *)(p + 0x1C) * 4.0f, 0.35f, *(f32 *)(self + 0xF4));
        angle = func_00382538();
        func_003D9508(r, D_L01_001DE398, 0x5F2020FF, 1, *(f32 *)(p + 0x1C), 0.35f, angle);
        size0 = *(f32 *)(p + 0x1C) * 1.5f;
        angle = func_00382538();
        func_003D9508(s, 0x39, 0xFF3020FF, 1, size0, 0.08f, angle);
        size1 = *(f32 *)(p + 0x1C) * 2.0f;
        angle = func_00382538();
        func_003D9508(s, 0x39, 0x4F3020FF, 1, size1, 0.08f, angle);
        size2 = *(f32 *)(p + 0x1C) * 2.5f;
        angle = func_00382538();
        func_003D9508(s, 0x31, 0x606040FF, 1, size2, 0.08f, angle);
    } else {
        u8 *r;
        u8 *s;
        f32 angle;
        f32 size0, size1, size2;
        a = *(u128_t *)(p + 0x20);
        b = *(u128_t *)(p + 0x10);
        func_L01_0040A8C0(&a, &b, D_L01_001DE39C, 1, 0x5F20FF20, 0x5F20FF20, 0x5F20FF20, 0x5F20FF20, *(f32 *)(p + 0x1C), 1.0f, *(f32 *)(self + 0x48));
        a = *(u128_t *)(p + 0x20);
        b = *(u128_t *)(p + 0x10);
        func_L01_0040A8C0(&a, &b, D_L01_001DE39C, 1, 0x5F20FFFF, 0x5F20FFFF, 0x5F20FFFF, 0x5F20FFFF, *(f32 *)(p + 0x1C) * 0.5f, 1.0f, -*(f32 *)(self + 0x48));
        r = p + 0x20;
        s = p + 0x10;
        *(f32 *)(self + 0xF0) = func_0038DAB8(*(f32 *)(self + 0xF0), 0.10471975803375244f);
        *(f32 *)(self + 0xF4) = func_0038DB00(*(f32 *)(self + 0xF4), 0.10471975803375244f);
        func_003D9508(r, 0x31, 0x7F20FF20, 1, *(f32 *)(p + 0x1C) * 4.0f, 0.35f, *(f32 *)(self + 0xF0));
        func_003D9508(r, 0x31, 0x7F20FF20, 1, *(f32 *)(p + 0x1C) * 4.0f, 0.35f, *(f32 *)(self + 0xF4));
        angle = func_00382538();
        func_003D9508(r, D_L01_001DE398, 0x5F20FF20, 1, *(f32 *)(p + 0x1C), 0.35f, angle);
        size0 = *(f32 *)(p + 0x1C) * 1.5f;
        angle = func_00382538();
        func_003D9508(s, 0x39, 0xFF30FF20, 1, size0, 0.08f, angle);
        size1 = *(f32 *)(p + 0x1C) * 2.0f;
        angle = func_00382538();
        func_003D9508(s, 0x39, 0x4F30FF20, 1, size1, 0.08f, angle);
        size2 = *(f32 *)(p + 0x1C) * 2.5f;
        angle = func_00382538();
        func_003D9508(s, 0x31, 0x6060FF40, 1, size2, 0.08f, angle);
    }
}
/* localdecomp:end func_L01_003AA120 */

/* localdecomp:start func_L01_003AA618 */
extern u8 D_L01_001DE498[8];
__asm__(".extern D_L01_001DE498, 8");
extern u8 D_L01_001DE478[8];
__asm__(".extern D_L01_001DE478, 8");

u8 *func_L01_003AA618(s32 a0, s32 a1, s32 *a2) {
    switch (a1) {
    case 0:
        *a2 = 4;
        return D_L01_001DE498;
    case 1:
        *a2 = 0x1C;
        return D_L01_001DE478;
    }
    return 0;
}
/* localdecomp:end func_L01_003AA618 */

/* localdecomp:start func_L01_003AA658 */
typedef struct {
    u8 pad0[0xC90];
    s32 xC90[8];
    s32 xCB0[4];
    s32 xCC0[4];
    s32 xCD0[4];
    s32 xCE0[5];
    s32 xCF4;
    s32 xCF8;
    u8 padCFC[0xD0C - 0xCFC];
    s32 xD0C;
} V_003AA658;
extern void func_L01_003AAE80(u8 *, u8 *);
extern s32 func_L01_003ACD38(u8 *, u8 *);
extern s32 func_L01_004561E0(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_003AD418(u8 *, u8 *);
extern void func_L01_00445170(u8 *, s32);
extern s32 func_L01_003AB470(s32, u8 *);
extern void func_L01_003AADB8(u8 *, G_003AADB8 *);
extern void func_L01_004450F0(S_3A9AC0m *, int, int);
extern void func_L01_003AB790(u8 *, u8 *);
extern s32 func_0038CAD0(s32 *);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_L01_003AC000(u8 *, u8 *);
extern void func_L01_003AD800(u8 *, u8 *);
extern s32 func_L01_003ADA68(u8 *, u8 *);
extern void func_L01_003ADBE0(u8 *, u8 *, s32);
extern void func_L01_003ACAD0(u8 *, s32);
extern void func_L01_003AB5D0();
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_003AC8C0(u8 *, u8 *, void *);
extern void func_L01_003AD898(u8 *, u8 *);
extern void func_L01_003AD010(u8 *, u8 *);
extern void func_L01_003AB208(u8 *, Moby_003A9A80 *);
extern u8 *func_L01_0045B958(u8 *);
void func_L01_003AA658(u8 *m) {
    u128_t saved[2];
    f32 dz, rx, ry;
    u8 *v = *(u8 **)(m + 0x68);
    V_003AA658 *w = (V_003AA658 *)v;
    u8 *cfg2;
    u8 *out;
    u8 *rot;
    s32 r;
    if (m[0x20] == 0) { func_L01_003AAE80(m, v); return; }
    if (func_L01_003ACD38(m, v)) return;
    saved[0] = *(u128_t *)(m + 0x10); saved[1] = *(u128_t *)(m + 0xf0);
    *(u128_t *)(m + 0x10) = *(u128_t *)(v + 0x80);
    *(u128_t *)(m + 0xf0) = *(u128_t *)(v + 0x90);
    switch (m[0x95]) {
    case 0: case 4: break;
    case 1:
        if (func_L01_004561E0(m)) {
            func_003C3A10(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x68), 0, 8);
            *(f32 *)(*(u8 **)(v + 0x64) + 0x48) = 1.0f;
        }
        break;
    case 2:
        if (func_L01_004561E0(m)) {
            func_003C3A10(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x6c), *(s32 *)(*(u8 **)(v + 0x68) + 0x78), 4);
            *(f32 *)(*(u8 **)(v + 0x64) + 0x48) = *(f32 *)(*(u8 **)(v + 0x68) + 0x7c);
        }
        func_L01_003AD418(m, v); break;
    case 3:
        if (func_L01_004561E0(m)) {
            func_003C3A10(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x70), 0, 8);
            *(f32 *)(*(u8 **)(v + 0x64) + 0x48) = 1.0f;
            if (*(s32 *)(*(u8 **)(v + 0x68) + 0x74) >= 0) func_003A52A0(*(s32 *)(*(u8 **)(v + 0x68) + 0x74), 0, *(u8 **)(v + 0x64));
        }
        if ((*(u8 **)(v + 0x64))[0x60] & 2) {
            func_L01_00445170(m, 1);
            func_003C3A10(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x68), 0, 0);
        }
        break;
    }
    switch (m[0x20]) {
    case 1:
        if (!func_L01_003AB470((s32)m, v)) return;
        func_L01_003AADB8(m, (G_003AADB8 *)v);
        func_L01_004450F0((S_3A9AC0m *)m, 1, 1);
        *(s32 *)(v + 0xd0c) = -1;
        func_L01_003AB790(m, v);
        break;
    case 2:
        if (func_L01_003AB470((s32)m, v) && func_0038CAD0((s32 *)(v + 0xcf4))) {
            *(s32 *)(v + 0xd0c) = -1;
            func_L01_003AB790(m, v);
            *(s32 *)(v + 0xd18) = 0;
        }
        break;
    case 3:
        /*SND3*/if (*(s32 *)(*(u8 **)(v + 0x68) + 0x64) >= 0 && !func_L01_004AA710(*(u8 **)(v + 0x64), *(s32 *)(v + 0xd1c))) {
            *(s32 *)(v + 0xd1c) = ((s32 (*)(s32, s32, void *))func_003A52A0)(*(s32 *)(*(u8 **)(v + 0x68) + 0x64), 4, *(u8 **)(v + 0x64));
        }
        r = func_L01_003AC000(m, v);
        if (r && w->xC90[w->xD0C] == -1) {
            /*C3A*/if (w->xCB0[w->xD0C] <= 0) {
                func_L01_003AB790(m, v);
            } else {
                func_L01_004450F0((S_3A9AC0m *)m, 4, -1);
                *(s32 *)(v + 0xcf4) = w->xCB0[w->xD0C];
            }/*C3B*/
        } else if (r == 2) {
            cfg2 = *(u8 **)(v + 0x68);
            func_L01_003AD800(m, v);
            func_L01_004450F0((S_3A9AC0m *)m, 4, -1);
            *(s32 *)(v + 0xcf4) = w->xCB0[w->xD0C];
            *(s32 *)(v + 0xcf8) = *(s32 *)(v + 0x6c) % *(s32 *)(cfg2 + 0x34);
        }
        break;
    case 4:
        /*SND4*/if (*(s32 *)(*(u8 **)(v + 0x68) + 0x64) >= 0 && !func_L01_004AA710(*(u8 **)(v + 0x64), *(s32 *)(v + 0xd1c))) {
            *(s32 *)(v + 0xd1c) = ((s32 (*)(s32, s32, void *))func_003A52A0)(*(s32 *)(*(u8 **)(v + 0x68) + 0x64), 4, *(u8 **)(v + 0x64));
        }
        /*C4A*/if (func_0038CAD0((s32 *)(v + 0xcf4))) {
            s32 n;
            if (w->xC90[w->xD0C] != -1 && (n = func_L01_003ADA68(m, v))) {
                func_L01_003ADBE0(m, v, n);
                if (func_L01_003ADA68(m, v)) *(s32 *)(v + 0xcf4) = w->xCC0[w->xD0C];
                else *(s32 *)(v + 0xcf4) = w->xCD0[w->xD0C];
            } else func_L01_003AB790(m, v);
        }/*C4B*/
        break;
    case 5:
        /*SND5*/if (*(s32 *)(*(u8 **)(v + 0x68) + 0x64) >= 0 && !func_L01_004AA710(*(u8 **)(v + 0x64), *(s32 *)(v + 0xd1c))) {
            *(s32 *)(v + 0xd1c) = ((s32 (*)(s32, s32, void *))func_003A52A0)(*(s32 *)(*(u8 **)(v + 0x68) + 0x64), 4, *(u8 **)(v + 0x64));
        }
        /*C5A*/if (func_L01_003AC000(m, v) && *(s32 *)(v + 0xc5c)) { func_L01_003ACAD0(m, 1); return; }/*C5B*/
        break;
    case 6: break;
    }
    *(u128_t *)(v + 0x80) = *(u128_t *)(m + 0x10);
    rot = m + 0xf0;
    *(u128_t *)(v + 0x90) = *(u128_t *)rot;
    func_L01_003AB5D0(m, v, &dz, &rx, &ry);
    *(f32 *)(m + 0x18) += dz;
    *(f32 *)(m + 0xf0) = func_0038DAB8(*(f32 *)(m + 0xf0), rx);
    *(f32 *)(m + 0xf4) = func_0038DAB8(*(f32 *)(m + 0xf4), ry);
    func_0038D308(m + 0xc0, rot);
    func_L01_003AC8C0(m, v, saved);
    func_L01_003AD898(m, v);
    func_L01_003AD010(m, v);
    if (*(u8 **)(v + 0x64)) {
        if (m[0x20] != 1) func_L01_003AB208(m, (Moby_003A9A80 *)v);
        out = func_L01_0045B958(*(u8 **)(v + 0x64));
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
          : "=m"(*(Vec4 *)(out + 0xa0))
          : "m"(*(Vec4 *)(m + 0x10)), "m"(*(Vec4 *)&saved[0]) : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_003AA658 */

/* localdecomp:start func_L01_003AABB0 */
#include "vu0.h"
typedef struct { s32 id; u8 pad[0x3C]; } Item_003AABB0;
typedef struct {
    s32 health;
    u8 pad4[12];
    s32 count;
    Item_003AABB0 *items;
    u8 pad18[0x50];
    s32 mode;
} Config_003AABB0;
typedef Config_003AABB0 *(*Get_003AABB0)(void);
void func_L01_003AABB0(u8 *parent, G_003AADB8 *o, u8 *moby)
{
    extern Get_003AABB0 *func_L01_0043B568(s32, s32, s32);
    extern void func_L01_004450F0(S_3A9AC0m *, int, int);
    extern void func_L01_003AB208(u8 *, Moby_003A9A80 *);
    extern void func_L01_0043A800(u8 *, s32, Vec4 *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003C3938(u8 *, s32, s32);
    extern void func_003C7C38(void *);
    Vec4 v;
    Get_003AABB0 *table;
    Config_003AABB0 *cfg;
    u8 *state;
    u8 *cls;
    Item_003AABB0 *item;
    s32 i;
    u16 health;
    table = func_L01_0043B568(*(s16 *)(moby + 0xAA), 3, 8);
    *(u8 **)((u8 *)o + 0x64) = moby;
    *(Get_003AABB0 **)((u8 *)o + 0xC48) = table;
    cfg = (*table)();
    *(Config_003AABB0 **)((u8 *)o + 0x68) = cfg;
    cls = *(u8 **)(moby + 0x24);
    state = *(u8 **)(moby + 0x68);
    *(u16 *)(moby + 0x34) &= 0xFFBC;
    *(u16 *)(moby + 0x34) |= *(u16 *)(cls + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(cls + 0x10);
    if (*(u16 *)(parent + 0x34) & 0x80)
        *(u16 *)(moby + 0x34) |= 0x80;
    else
        *(u16 *)(moby + 0x34) &= 0xFF7F;
    (*(u8 **)(moby + 0x24))[0x46] = 5;
    moby[0x30] = parent[0x30];
    *(u16 *)(moby + 0x32) = *(u16 *)(parent + 0x32);
    moby[0x31] = 1;
    func_L01_004450F0((S_3A9AC0m *)moby, 2, -1);
    *(f32 *)(state + 0x30) = cfg->health;
    health = cfg->health;
    state[0x3E] = 1;
    state[0xE6] = 1;
    state[0xE7] = 1;
    state[0x39] = 0;
    state[0x64] = 0;
    state[0x3F] = 0;
    state[0x8A] = 0;
    *(u16 *)(state + 0xA8) = 0;
    state[0x80] = 255;
    state[0xB8] = 255;
    state[0x81] = 255;
    state[0x38] = 2;
    *(f32 *)(state + 0x40) = -0.1f;
    state[0x58] = 30;
    state[0x5A] = 120;
    *(u16 *)(state + 0x34) = health;
    func_L01_003AB208(parent, (Moby_003A9A80 *)o);
    qzero((u8 *)o + 0xD90);
    item = cfg->items;
    for (i = 0; i < cfg->count; i++, item++) {
        func_L01_0043A800(*(u8 **)((u8 *)o + 0x64), item->id, &v);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(*(Vec4 *)((u8 *)o + 0xD90)) : "m"(*(Vec4 *)((u8 *)o + 0xD90)), "m"(v) : "vf1", "vf2");
    }
    func_0038CE20((u8 *)o + 0xD90, (u8 *)o + 0xD90, 1.0f / cfg->count);
    func_003C3938(*(u8 **)((u8 *)o + 0x64), cfg->mode, 0);
    func_003C7C38(moby);
}
/* localdecomp:end func_L01_003AABB0 */

/* localdecomp:start func_L01_003AADB8 */
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern void func_L01_003AABB0(u8 *a0, G_003AADB8 *a1, u8 *a2);

void func_L01_003AADB8(u8 *a0, G_003AADB8 *a1) {
    u16 *p;
    u8 *e;

    for (p = D_L01_0021DE20[a1->group];
         (a1->group & 0xFF) != 0xFF && a1->group <= D_L01_001E0058 && p != 0 &&
         ((s16)p[-1] >= 0 || p == D_L01_0021DE20[a1->group]);
         p++) {
        e = D_L01_001E001C + ((*p & 0x7FFF) << 8);
        if (e == 0) {
            break;
        }
        if (e[0x20] == 1) {
            func_L01_003AABB0(a0, a1, e);
            break;
        }
    }
}
/* localdecomp:end func_L01_003AADB8 */

/* localdecomp:start func_L01_003AAE80 */
#include "vu0.h"
extern u8 *D_L01_0021F6C0[];
extern f32 D_L01_001DE3A8_003AAE80,D_L01_001DE3D4;
extern s32 D_L01_001DE43C;
__asm__(".extern D_L01_001DE3A8_003AAE80, 4");
__asm__(".extern D_L01_001DE3D4, 4");
__asm__(".extern D_L01_001DE43C, 4");
void func_L01_003AAE80(u8 *m, u8 *s) {
 extern void func_L01_00477BC0(s32,s32);
 extern f32 func_0038CED8(void *);
 extern f32 func_0038D160(f32,f32);
 extern void func_0038D308(void *,void *);
 extern void func_L01_003AB448(u8 *,Vec4_003AB448,Vec4_003AB448);
 extern f32 func_003824E0(f32,f32);
 extern Tbl_003A5118 *func_L01_0043B548(s32,s32);
 extern void func_L01_003AADB8(u8 *,G_003AADB8 *);
 extern void func_L01_004450F0(S_3A9AC0m *,int,int);
 Vec4_003AB448 pos,rot;
 Tbl_003A5118 *table;
 s32 changed=0,i;
 if(*(s32 *)(s+0x50)==0 || abs_asm(*(s32 *)(s+0x50))==2) {
  s32 *ids=(s32 *)(s+0xc70), *states=(s32 *)(s+0xc80);
  for(i=0;i<4;i++) {
   if(states[i]!=-1) {
    func_L01_00477BC0(ids[i],0);
    changed=1;
   }
  }
  func_L01_00477BC0(*(s32 *)(s+0xc50),0);
 }
 m[0x30]=255;
 if(*(s16 *)(m+0x32)<128) *(s16 *)(m+0x32)=128;
 if(*(s32 *)(s+0xc50)!=-1 && !changed) {
  u8 *rotation=m+0xf0;
  {
   u8 *target=D_L01_0021F6C0[*(s32 *)(s+0xc50)];
   vec_sub_ba(&pos, (Vec4_003AB448 *)(target+0x10), (Vec4_003AB448 *)(m+0x10));
  }
  qzero(rotation);
  *(f32 *)(m+0xf4)=-func_0038D160(func_0038CED8(&pos),pos.v[2]);
  *(f32 *)(m+0xf8)=func_0038D160(pos.v[0],pos.v[1]);
  func_0038D308(m+0xc0,rotation);
 }
 pos=*(Vec4_003AB448 *)(m+0x10);
 rot=*(Vec4_003AB448 *)(m+0xf0);
 func_L01_003AB448(s,pos,rot);
 { f32 amplitude=D_L01_001DE3A8_003AAE80;
 *(s32 *)(s+0xd20)=0;
 *(s32 *)(s+0xd1c)=-1;
 *(s32 *)(s+0xd0c)=-1;
 *(f32 *)(s+0xd00)=func_003824E0(-amplitude,amplitude); }
 *(f32 *)(s+0xd04)=func_003824E0(0.0f,3.141592741f);
 { f32 phase=func_003824E0(0.0f,3.141592741f);
 f32 speed=D_L01_001DE3D4*0.020000001415610313f;
 f32 scale;
 qzero(s+0xd50);
 scale=*(f32 *)(s+0xc64);
 *(f32 *)(s+0xd08)=phase;
 *(f32 *)(s+0xd18)=speed*scale;
 *(f32 *)(s+0xc44)=1.0f;
 *(f32 *)(s+0xc6c)=*(f32 *)(s+0xc64);
 *(s32 *)(s+0xc40)=0;
 *(f32 *)(s+0xcfc)=0.0f;
 *(s32 *)(s+0xc60)=0;
 *(s32 *)(s+0xcec)=-1;
 *(s32 *)(s+0x64)=0;
 *(s32 *)(s+0x68)=0;
 *(s32 *)(s+0xc48)=0; }
 if(*(s32 *)(s+0x50)>0) {
  s32 i;
  table=func_L01_0043B548(6625,108);
  *(s32 *)(s+0x50)=-*(s32 *)(s+0x50);
  for(i=0;i<4;i++) {
   if(((s32 *)(s+0xc80))[i]!=-1) break;
  }
  if(i<4) {
   u8 *target=D_L01_0021F6C0[*(s32 *)(s+(i<<2)+0xc70)];
   *(u128_t *)(s+0xd30)=*(u128_t *)(target+0x10);
   vec_sub_ab(&pos, (Vec4_003AB448 *)(target+0x20), (Vec4_003AB448 *)(target+0x10));
   qzero(s+0xd40);
   *(f32 *)(s+0xd44)=-func_0038D160(func_0038CED8(&pos),pos.v[2]);
   *(f32 *)(s+0xd48)=func_0038D160(pos.v[0],pos.v[1]);
  } else {
   *(u128_t *)(s+0xd30)=*(u128_t *)(m+0x10);
   *(u128_t *)(s+0xd40)=*(u128_t *)(m+0xf0);
  }
  s[0x5e]=6;
  s[0x5f]=4;
  table->f0(m);
 } else if(*(s16 *)(s+0xd2e)) {
  func_L01_003AADB8(m,(G_003AADB8 *)s);
  *(s32 *)(s+0xcf4)=D_L01_001DE43C;
  *(f32 *)(s+0xc44)=0.0f;
  func_L01_004450F0((S_3A9AC0m *)m,2,1);
 } else {
  func_L01_004450F0((S_3A9AC0m *)m,1,0);
 }
}
/* localdecomp:end func_L01_003AAE80 */

/* localdecomp:start func_L01_003AB208 */


extern void func_0038D308(void *, void *);

void func_L01_003AB208(u8 *src, Moby_003A9A80 *m) {
    *(u128_003A9A80 *)(m->w64 + 16) = *(u128_003A9A80 *)(src + 16);
    *(u128_003A9A80 *)(m->w64 + 240) = *(u128_003A9A80 *)(src + 240);
    func_0038D308(m->w64 + 192, src + 240);
}
/* localdecomp:end func_L01_003AB208 */

/* localdecomp:start func_L01_003AB248 */

extern u8 D_001A30B0[];
extern void func_003A4F28(int);
extern void func_L01_0044EA78(S_3A9AC0m *, void *);
extern void func_L01_004AA7E8(S_3A9AC0m *, int);
extern void func_L01_004450F0(S_3A9AC0m *, int, int);

void func_L01_003AB248(int unused, S_3A9AC0o *o, int flag) {
    S_3A9AC0d *d = o->d;
    S_3A9AC0a *a;
    S_3A9AC0b *b;
    S_3A9AC0c *c;
    int i, j;
    int k = o->xD1C;

    if (k != -1) {
        S_3A9AC0e *e = (S_3A9AC0e *)(D_001A30B0 + k * 128);
        if (e->mDC == o->m && e->bD0 != 0) {
            func_003A4F28(k);
        }
    }
    o->xD1C = -1;
    func_L01_0044EA78(o->m, o->xBA0);
    if (d->n8 != 0) {
        a = d->pC;
        for (i = 0; i < d->n8; i++) {
            func_L01_0044EA78(o->m, (u8 *)o + (a->x4 * 128 + 160));
            a++;
        }
    }
    if (d->n34 != 0) {
        c = d->p38;
        for (j = 0; j < d->n34; j++) {
            if (c->n != 0) {
                b = c->p;
                for (i = 0; i < c->n; i++) {
                    func_L01_0044EA78(o->m, (u8 *)o + (b->x4 * 128 + 160));
                    b++;
                }
            }
            c++;
        }
    }
    o->m->h34 |= 0x41;
    o->m->h34 &= 0xEFFF;
    o->m->x98 = 0;
    func_L01_004AA7E8(o->m, 1);
    if (flag) {
        func_L01_004450F0(o->m, 1, -1);
        o->m->h34 |= 2;
    } else {
        o->m->b30 = 255;
        func_L01_004450F0(o->m, 3, -1);
    }
    o->d = 0;
    o->m = 0;
    o->xC48 = 0;
}
/* localdecomp:end func_L01_003AB248 */

/* localdecomp:start func_L01_003AB448 */

void func_L01_003AB448(u8 *obj, Vec4_003AB448 a, Vec4_003AB448 b) {
    *(Vec4_003AB448 *)(obj + 128) = a;
    *(Vec4_003AB448 *)(obj + 144) = b;
}
/* localdecomp:end func_L01_003AB448 */

/* localdecomp:start func_L01_003AB470 */
extern u8 D_001A4C60[];
extern u8 *D_L01_001E001C;
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern f32 *func_00382348(u8 *);

s32 func_L01_003AB470(s32 a0, u8 *p) {
    u8 *o;
    f32 *v;

    if (*(s32 *)(p + 0xC20) != -1 && func_00382380(D_001A4C60, *(s32 *)(p + 0xC20), 0) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0xC24) != -1 && func_L01_00456500(D_001A4C60, *(s32 *)(p + 0xC24)) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0xD28) != -1 && func_L01_00445AD0(*(s32 *)(p + 0xD28), -1, 0) <= *(s16 *)(p + 0xD2C)) {
        return 1;
    }
    if (*(s32 *)(p + 0xD24) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0xC28) != -1) {
        o = D_L01_001E001C + (*(s32 *)(p + 0xC28) << 8);
        if (o == 0 || o[0x20] == 254) {
            return 1;
        }
        if (o[0x20] == 253) {
            return 1;
        }
        v = func_00382348(o);
        if (v != 0 && *v <= 0.0f) {
            return 1;
        }
    }
    if (*(s32 *)(p + 0xC2C) != -1 && func_L01_00445AD0(*(s32 *)(p + 0xC2C), -1, 1) == 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003AB470 */

/* localdecomp:start func_L01_003AB598 */
typedef struct { u8 p0[0x34]; s16 h34; u8 p36[0x44 - 0x36]; u8 b44; } S_003AB598;
typedef struct { s32 w0; u8 p4[0x14]; f32 f18; } O_003AB598;
void func_L01_003AB598(u8 *a0, O_003AB598 *a1) {
    S_003AB598 *s = *(S_003AB598 **)(a0 + 0x68);
    if (s->h34 >= 2) {
        a1->w0 = s->h34;
    }
    if (s->b44 != 0) {
        a1->f18 = (f32)s->b44;
    }
}
/* localdecomp:end func_L01_003AB598 */

/* localdecomp:start func_L01_003AB5D0 */
extern f32 D_L01_001DE440 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE440, 4");
extern f32 D_L01_001DE3AC __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3AC, 4");
extern f32 D_L01_001DE3A8 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3A8, 4");
extern f32 D_L01_001DE3B8 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B8, 4");
extern f32 D_L01_001DE3BC __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3BC, 4");
extern f32 D_L01_001DE3C0 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C0, 4");
extern f32 D_L01_001DE3B0 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B0, 4");
extern f32 D_L01_001DE3B4 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B4, 4");
typedef struct { u8 pad0[0xC44]; f32 strength; u8 padC48[0xD00-0xC48]; f32 a, b, c; } State_003AB5D0;
void func_L01_003AB5D0(u8 *object, State_003AB5D0 *state, f32 *x, f32 *y, f32 *z) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    f32 radians;
    f32 timestep;
    if (object[0x20] == 2) {
        *x = 0;
        *y = 0;
        *z = 0;
    } else if (state->strength < 1.0f) {
        state->strength += D_L01_001DE440;
        if (state->strength > 1.0f)
            state->strength = 1.0f;
    }
    radians = 0.01745329238474369f;
    timestep = 0.020000001415610313f;
    state->a = func_0038DAB8(state->a, D_L01_001DE3AC * radians * timestep);
    *x = func_0038D0B0(state->a) * D_L01_001DE3A8 * state->strength;
    { f32 sb = func_0038D0B0(state->b);
      f32 sc = func_0038D0B0(state->c);
      *y = D_L01_001DE3B8 * sb * sc * 1.5f * state->strength; }
    { f32 sb = func_0038D0B0(state->b);
      f32 cc = func_0038D098(state->c);
      *z = D_L01_001DE3B8 * sb * cc * state->strength; }
    state->b = func_0038DAB8(state->b, D_L01_001DE3BC * radians * timestep);
    state->c = func_0038DAB8(state->c, D_L01_001DE3C0 * radians * timestep);
    *z += func_0038D0B0(state->a + D_L01_001DE3B0) * D_L01_001DE3B4 * state->strength;
}
/* localdecomp:end func_L01_003AB5D0 */

/* localdecomp:start func_L01_003AB790 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003AB790;
extern u8 D_001BBC40[];
typedef struct { u8 pad[0x464]; u8 bytes[1]; } T_003AB790;
extern T_003AB790 D_L01_00236B90;
typedef struct { u8 pad[0xC70]; s32 path[4]; s32 ids[4]; } D_003AB790;
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
extern u8 *D_L01_0021F6C0[];
__asm__(".extern D_L01_001DE3C4,4");
extern f32 D_L01_001DE3C4 __attribute__((section(".sdata")));
extern u8 *D_L01_001E0100;
void func_L01_003AB790(u8 *o, u8 *d) {
    extern void func_L01_003AD850(u8 *,u8 *);
    extern void func_L01_004450F0(S_3A9AC0m *,int,int);
    extern f32 func_0038CF00(void *,void *);
    extern void func_0038CF68(u8 *,Vec4 *,f32);
    Vec4 tmp, tmp2;
    s32 i, end;
    u8 *points, *item;
    f32 f;
    func_L01_003AD850(o,d);
    i=*(s32 *)(d+0xD0C)+1;
    while(i<4 && ((D_003AB790 *)d)->ids[i]==-1) i++;
    end=i==4;
    if(end) {
        if(*(s32 *)(d+0xC50)==-1) {
            if(*(s32 *)(d+0xC5C) && !(o[0xB1]&0x80)) {
            u16 h=*(u16 *)(o+0xB2);
            if(h&1) {
                u8 *q=&D_001BBE90[((s16)h>>1)+(D_001D545C<<10)];
                if(((*q>>4)&7)!=7) *q+=16;
            } else {
                u8 *q=&D_001BBE90[((s16)h>>1)+(D_001D545C<<10)];
                if((*q&7)!=7) *q+=1;
            }
            D_L01_00236B90.bytes[*(s16 *)(o+0xB2)]=o[0xB0]+2;
            if(o[0xB0]==255 || (!(*(u8 *)((s32)(u8)o[0xB0]+(s32)D_L01_001DFE80)&0x80) && (D_001BBC40[(u8)o[0xB0]+(D_001D545C<<4)]&0x80)))
                D_L01_00237800.x464[*(s16 *)(o+0xB2)]=o[0xB0]+2;
            }
            func_L01_004450F0((S_3A9AC0m *)o,5,-1);
            return;
        }
        if(!*(s32 *)(d+0xC54) && *(s32 *)(d+0xC5C) && !(o[0xB1]&0x80)) {
            u16 h=*(u16 *)(o+0xB2);
            if(h&1) {
                u8 *q=&D_001BBE90[((s16)h>>1)+(D_001D545C<<10)];
                if(((*q>>4)&7)!=7) *q+=16;
            } else {
                u8 *q=&D_001BBE90[((s16)h>>1)+(D_001D545C<<10)];
                if((*q&7)!=7) *q+=1;
            }
            D_L01_00236B90.bytes[*(s16 *)(o+0xB2)]=o[0xB0]+2;
            if(o[0xB0]==255 || (!(*(u8 *)((s32)(u8)o[0xB0]+(s32)D_L01_001DFE80)&0x80) && (D_001BBC40[(u8)o[0xB0]+(D_001D545C<<4)]&0x80)))
                D_L01_00237800.x464[*(s16 *)(o+0xB2)]=o[0xB0]+2;
        }
        *(s32 *)(d+0xD10)=*(s32 *)(d+0xC50);
        *(f32 *)(d+0xC6C)=*(f32 *)(d+0xC68);
    } else {
        *(s32 *)(d+0xD0C)=i;
        *(s32 *)(d+0xD10)=((D_003AB790 *)d)->path[i];
        *(f32 *)(d+0xC6C)=*(f32 *)(d+0xC64);
    }
    points=D_L01_0021F6C0[*(s32 *)(d+0xD10)];
    if(func_0038CF00(o+0x10,points+0x10)<D_L01_001DE3C4) {
        *(s32 *)(d+0xD14)=0;
        *(u128_t *)(d+0xD60)=*(u128_t *)(points+0x10);
        f=-1.0f;
    } else {
        *(f32 *)(d+0xD14)=-1.0f;
        *(u128_t *)(d+0xD60)=*(u128_t *)(o+0x10);
        f=func_0038CF00(o+0x10,points+0x10);
    }
    *(f32 *)(d+0xD6C)=f;
    if(end) {
        func_L01_004450F0((S_3A9AC0m *)o,5,-1);
        if(*(s32 *)(d+0xC54)) {
            f=func_0038CF00(points+0x10,points+(*(s32 *)points<<4));
            *(f32 *)(points+((*(s32 *)points-1)<<4)+0x1C)=f;
            *(u128_t *)(d+0xD70)=*(u128_t *)(points+0x10);
            *(f32 *)(d+0xD7C)=*(f32 *)(points+0x1C);
            *(u128_t *)(d+0xD80)=*(u128_t *)(points+0x20);
            *(f32 *)(d+0xD8C)=*(f32 *)(points+0x2C);
        } else {
            u8 *last=(u8 *)((*(s32 *)points<<4)+(s32)points);
            vec_sub_ba(&tmp,last,last-16);
            func_0038CF68((u8 *)&tmp,&tmp,0.1f);
            *(f32 *)(points+((*(s32 *)points-1)<<4)+0x1C)=0.1f;
            {
                vu0_q qb, qa;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
                vec_copy(&tmp2,&tmp);
                last=(u8 *)((*(s32 *)points<<4)+(s32)points);
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)last));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(d+0xD70)) : "j"(qa));
            }
            *(f32 *)(d+0xD7C)=0.1f;
            __asm__ __volatile__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(V_003AB790 *)(d+0xD80)) : "m"(*(V_003AB790 *)(d+0xD70)),"m"(tmp2) : "vf1","vf2");
            *(f32 *)(d+0xD8C)=0.1f;
        }
    } else {
        func_L01_004450F0((S_3A9AC0m *)o,3,-1);
        item=D_L01_001E0100+(((D_003AB790 *)d)->ids[i]<<7);
        *(u128_t *)(d+0xD70)=*(u128_t *)(item+0x30);
        f=func_0038CF00(item+0x30,points+(*(s32 *)points<<4));
        *(f32 *)(points+((*(s32 *)points-1)<<4)+0x1C)=f;
        func_0038CF68(d+0xD80,(Vec4 *)item,10.0f);
        vec_add_ba(d+0xD80,d+0xD80,item+0x30);
        *(f32 *)(d+0xD7C)=func_0038CF00(d+0xD80,item+0x30);
        *(f32 *)(d+0xD8C)=5.0f;
    }
}
/* localdecomp:end func_L01_003AB790 */

/* localdecomp:start func_L01_003ABD10 */
f32 func_L01_003ABD10(u8 *object, u8 *state, f32 value) {
    extern f32 func_L01_00477ED0(s32, s32, f32, f32, f32);
    if (object[0x20] == 5 && *(s32 *)(state + 0xC54) != 0) return value;
    return func_L01_00477ED0(*(s32 *)(state + 0xD10), 1, *(f32 *)(state + 0xD6C), *(f32 *)(state + 0xD14), value);
}
/* localdecomp:end func_L01_003ABD10 */

/* localdecomp:start func_L01_003ABD60 */
typedef struct {
    s32 count;
    u8 pad4[12];
    Vec4_003AB448 pts[1];
} Path_003ABD60;
f32 func_L01_003ABD60(u8 *object, Path_003ABD60 *path, s32 *index, f32 position, f32 distance) {
    f32 step;
    f32 ratio;
    f32 remaining = 1.0f;
    while (0.0f < remaining) {
        if (position < 0.0f) {
            *index = -1;
            step = (distance / *(f32 *)(object + 0xD6C)) * remaining;
            if (position + step >= 0.0f) {
                *index = 0;
                ratio = (0.0f - position) / step;
                remaining -= ratio * remaining;
                position = 0.0f;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            s32 seg = (s32)position;
            f32 offset;
            *index = seg;
            step = (distance / path->pts[seg].v[3]) * remaining;
            offset = position + step - (f32)seg;
            if (offset >= 1.0f && seg < path->count - 1) {
                ratio = (step - (offset - 1.0f)) / step;
                position += step * ratio;
                remaining -= ratio * remaining;
                *index = (s32)position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
/* localdecomp:end func_L01_003ABD60 */

/* localdecomp:start func_L01_003ABE88 */
typedef struct { s32 count; u8 pad[12]; Vec4_003AB448 a[1]; Vec4_003AB448 b[1]; } Points_003ABE88;
static __inline__ void copy_003ABE88(Vec4_003AB448 *dst, Vec4_003AB448 *src) {
    *(u128_t *)dst = *(u128_t *)src;
}
void func_L01_003ABE88(u8 *object, Points_003ABE88 *points, s32 index, void *out, f32 t) {
    extern void func_0038CDF8(void *, void *, void *, f32);
    Vec4_003AB448 a;
    Vec4_003AB448 b;
    s32 n = points->count;
    if (index >= n) {
        copy_003ABE88(&a, &(*(Vec4_003AB448 *)(object + 0xD70)));
        copy_003ABE88(&b, &(*(Vec4_003AB448 *)(object + 0xD80)));
    } else if (index == n - 2) {
        copy_003ABE88(&a, &(((Points_003ABE88 *)((index << 4) + (s32)points))->a[0]));
        copy_003ABE88(&b, &(((Points_003ABE88 *)((index << 4) + (s32)points))->b[0]));
    } else if (index == n - 1) {
        b = *(Vec4_003AB448 *)(object + 0xD70);
        a = ((Points_003ABE88 *)((index << 4) + (s32)points))->a[0];
    } else {
        if (index < 0) {
            a = *(Vec4_003AB448 *)(object + 0xD60);
        } else {
            a = ((Points_003ABE88 *)((index << 4) + (s32)points))->a[0];
        }
        b = ((Points_003ABE88 *)((index << 4) + (s32)points))->b[0];
    }
    func_0038CDF8(out, &a, &b, t);
}
/* localdecomp:end func_L01_003ABE88 */

/* localdecomp:start func_L01_003ABF48 */
#include "vu0.h"
extern f32 D_L01_001DE418;
__asm__(".extern D_L01_001DE418, 4");
extern f32 D_L01_001DE41C;
__asm__(".extern D_L01_001DE41C, 4");
extern f32 D_L01_001DE420;
__asm__(".extern D_L01_001DE420, 4");
extern void func_0038CF68(u8 *, Vec4 *, f32);
extern f32 func_0038CEA8(Vec4 *);
extern f32 func_0038CE68(Vec4 *, u8 *);

void func_L01_003ABF48(u8 *obj, s32 unused, Vec4 *a2, f32 *out1, f32 *out2) {
    Vec4 q = *a2;
    Vec4 v;
    f32 t;

    vec_sub_ab(&v, obj + 0x10, &q);
    t = func_0038CEA8(&v);
    if (D_L01_001DE418 < t) {
        func_0038CF68((u8 *)&v, &v, D_L01_001DE418);
    }
    *out1 = func_0038CE68(&v, obj + 0xD0) * D_L01_001DE41C;
    *out2 = func_0038CE68(&v, obj + 0xC0) * D_L01_001DE420;
}
/* localdecomp:end func_L01_003ABF48 */

/* localdecomp:start func_L01_003AC000 */
#include "vu0.h"
extern u8 *D_L01_0021F6C0[];
extern u8 *D_L01_001E0100;
extern f32 D_L01_001DE3C4 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C4, 4");
__asm__(".extern D_L01_001DE3C8, 4");
extern f32 D_L01_001DE3C8;
__asm__(".extern D_L01_001DE3D0, 4");
extern f32 D_L01_001DE3D0;
__asm__(".extern D_L01_001DE3D4, 4");
extern f32 D_L01_001DE3D4;
__asm__(".extern D_L01_001DE3D8, 4");
extern f32 D_L01_001DE3D8;
__asm__(".extern D_L01_001DE3DC, 4");
extern f32 D_L01_001DE3DC;
__asm__(".extern D_L01_001DE3E0, 4");
extern f32 D_L01_001DE3E0;
__asm__(".extern D_L01_001DE3E4, 4");
extern f32 D_L01_001DE3E4;
__asm__(".extern D_L01_001DE3E8, 4");
extern f32 D_L01_001DE3E8;
__asm__(".extern D_L01_001DE3EC, 4");
extern f32 D_L01_001DE3EC;
__asm__(".extern D_L01_001DE3F0, 4");
extern f32 D_L01_001DE3F0;
__asm__(".extern D_L01_001DE3F4, 4");
extern f32 D_L01_001DE3F4;
__asm__(".extern D_L01_001DE3F8, 4");
extern f32 D_L01_001DE3F8;
__asm__(".extern D_L01_001DE3FC, 4");
extern f32 D_L01_001DE3FC;
__asm__(".extern D_L01_001DE400, 4");
extern f32 D_L01_001DE400;
__asm__(".extern D_L01_001DE404, 4");
extern f32 D_L01_001DE404;
__asm__(".extern D_L01_001DE408, 4");
extern f32 D_L01_001DE408;
__asm__(".extern D_L01_001DE40C, 4");
extern f32 D_L01_001DE40C;
__asm__(".extern D_L01_001DE410, 4");
extern f32 D_L01_001DE410;
extern void func_0038CF68(u8 *, Vec4 *, f32);
extern f32 func_0038CE68(Vec4 *, u8 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern f32 func_L01_003ABD10(u8 *object, u8 *state, f32 value);
extern f32 func_L01_003ABD60(u8 *object, Path_003ABD60 *path, s32 *index, f32 position, f32 distance);
extern void func_L01_003ABE88(u8 *object, Points_003ABE88 *points, s32 index, void *out, f32 t);
extern void func_L01_003ABF48_003AC000(u8 *obj, s32 unused, Vec4 *a2, f32 *out1, f32 *out2);

typedef struct {
    u8 pad0[0xC80];
    s32 xC80[4];
    u8 padC90[0x10];
    s32 xCA0[4];
    u8 padCB0[0xD0C - 0xCB0];
    s32 xD0C;
} State_003AC000;
s32 func_L01_003AC000(u8 *o, u8 *s) {
    extern f32 func_0038CED8(void *);
    extern f32 func_0038CF00(void *, void *);
    Vec4 dir;
    Vec4 pos;
    Vec4 rot;
    Vec4 tgt;
    Vec4 d2;
    f32 tmp;
    s32 seg;
    Path_003ABD60 *path;
    u8 *t;
    f32 f;
    f32 g;
    f32 h;
    f32 dot;
    f32 lim;
    f32 sp;
    f32 ac;
    f32 k;
    f32 u;
    s32 r;
    s32 end;

    path = (Path_003ABD60 *)D_L01_0021F6C0[*(s32 *)(s + 0xD10)];
    t = D_L01_001E0100 + (((State_003AC000 *)s)->xC80[((State_003AC000 *)s)->xD0C] << 7);
    pos.q = *(u128_t *)(o + 0x10);
    f = func_L01_003ABD10(o, s, D_L01_001DE3C8 * *(f32 *)(s + 0xC6C));
    if (*(f32 *)(s + 0xD14) < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], s + 0xD60);
    } else {
        seg = *(f32 *)(s + 0xD14);
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, s + 0xD70, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    func_0038CF68((u8 *)&dir, &dir, 1.0f);
    dot = func_0038CE68(&dir, o + 0xC0);
    if (dot <= 0.0f) {
        sp = D_L01_001DE3D4;
        ac = D_L01_001DE3DC;
    } else {
        dot = dot * D_L01_001DE3D0;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        sp = D_L01_001DE3D4 + (D_L01_001DE3C8 - D_L01_001DE3D4) * dot;
        ac = D_L01_001DE3DC + (D_L01_001DE3D8 - D_L01_001DE3DC) * dot;
    }
    /* Dead clamp: dot is not read again, so flow deletes both stores, jump2 the empty branch and
     * flow2 the compare (all after register allocation). Until then the compare keeps dot live
     * across the dot <= 0 arm, so dot conflicts with sp there and global.c gives sp $f5 (retail);
     * without it sp shares dot's $f4. Its two extra insns also lengthen path's life, which puts
     * the C54 arm's path + 0x10 ahead of path in priority (retail's $s1/$s2). No live form gives
     * either: retail reads $f4 nowhere after this point, and with the default loaded before the
     * test cse1 reuses it for the else arm's D_L01_001DE3D4 (retail reloads it). Precedents: rac2
     * src/pal/levels/06_notak/L06_00405FA8-hz.c (velocity[2] = 0.0f, a dead store giving a value
     * the use that shapes allocation) and the sibling func_L05_0032A4D8 (dead clamp of the call
     * result). The bound is arbitrary: 1.0f, 0.0f and -1.0f fail only because cse/gcse share the
     * constant with later code (k + 1.0f, tmp = 0.0f, -1.0f). */
    dot = (2.0f < dot) ? 2.0f : dot;
    k = *(f32 *)(s + 0xC6C);
    sp = sp * k;
    ac = ac * (((k + 1.0f) + k) * 0.33333334f);
    tmp = 0.0f;
    func_003C41A0(&tmp, s + 0xD18, f, ac * 0.00040000002f, ac * 0.00040000002f, sp * 0.020000001f);
    r = 0;
    u = func_L01_003ABD60(s, path, &seg, *(f32 *)(s + 0xD14), *(f32 *)(s + 0xD18));
    *(f32 *)(s + 0xD14) = u;
    end = 0;
    if (seg >= path->count - 1) {
        seg = path->count - 1;
        end = 1;
    }
    g = u;
    u = u - seg;
    if (end && 1.0f <= u) {
        if (o[0x20] == 5 && *(s32 *)(s + 0xC54) != 0) {
            if (func_0038CF00(o + 0x10, &path->pts[0]) < D_L01_001DE3C4) {
                *(f32 *)(s + 0xD14) = *(f32 *)(s + 0xD14) - (f32)(path->count - 1);
                *(u128_t *)(s + 0xD60) = *(u128_t *)&path->pts[0];
                *(f32 *)(s + 0xD6C) = -1.0f;
            } else {
                *(f32 *)(s + 0xD14) = *(f32 *)(s + 0xD14) - (f32)path->count;
                *(u128_t *)(s + 0xD60) = *(u128_t *)(o + 0x10);
                *(f32 *)(s + 0xD6C) = func_0038CF00(o + 0x10, &path->pts[0]);
            }
            seg = *(f32 *)(s + 0xD14);
            u = *(f32 *)(s + 0xD14) - seg;
        } else {
            r = 2;
            u = 1.0f;
            *(f32 *)(s + 0xD14) = g - *(f32 *)(s + 0xD18) / path->pts[seg].v[3];
        }
    }
    func_L01_003ABE88(s, (Points_003ABE88 *)path, seg, o + 0x10, u);
    if (*(s32 *)(s + 0xC4C) != 0 && *(s16 *)(s + 0x44) == 1) {
        vec_sub_ba(&dir, s + 0x30, o + 0x10);
        func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
        rot.f[1] = func_0038DAB8(rot.f[1], -func_0038D160(func_0038CED8(&dir), dir.f[2]));
        if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
            rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
        } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
            rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
        }
        rot.f[2] = func_0038D160(dir.f[0], dir.f[1]);
    } else {
        if (o[0x20] == 5 && *(s32 *)(s + 0xC58) != 0) {
            func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[1] = func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(o + 0xF8);
        } else if (o[0x20] != 5 && seg >= path->count - ((State_003AC000 *)s)->xCA0[((State_003AC000 *)s)->xD0C]) {
            func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = -rot.f[0];
            rot.f[1] = -rot.f[1];
            rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[1] = func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(t + 0x78);
        } else if (((0.0f < *(f32 *)(s + 0xD6C) && seg == -1) || (*(f32 *)(s + 0xD6C) < 0.0f && seg == 0)) && !(o[0x20] == 5 && *(s32 *)(s + 0xC70) == -1 && seg == -1)) {
            func_L01_003ABF48_003AC000(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[1] = func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(o + 0xF8);
        } else {
            lim = *(f32 *)(s + 0xD18) * D_L01_001DE3E0;
            if (D_L01_001DE3E4 < lim) {
                lim = D_L01_001DE3E4;
            } else if (lim < D_L01_001DE3E8) {
                lim = D_L01_001DE3E8;
            }
            h = func_L01_003ABD60(s, path, &seg, *(f32 *)(s + 0xD14), lim);
            seg = h;
            func_L01_003ABE88(s, (Points_003ABE88 *)path, seg, &tgt, h - seg);
            vec_sub_ab(&d2, &tgt, o + 0x10);
            rot.f[0] = 0.0f;
            rot.f[1] = -func_0038D160(func_0038CED8(&d2), d2.f[2]);
            if (D_L01_001DE3F0 * 0.017453292f < rot.f[1]) {
                rot.f[1] = D_L01_001DE3F0 * 0.017453292f;
            } else if (rot.f[1] < -(D_L01_001DE3F0 * 0.017453292f)) {
                rot.f[1] = -(D_L01_001DE3F0 * 0.017453292f);
            }
            rot.f[2] = func_0038D160(d2.f[0], d2.f[1]);
        }
    }
    func_L01_00448890(o + 0xF4, rot.f[1], s + 0xD54, D_L01_001DE3F4 * 0.017453292f * 0.00040000002f,
                      D_L01_001DE3F4 * 0.017453292f * 0.00040000002f, D_L01_001DE3F8 * 0.017453292f * 0.020000001f, 0);
    func_L01_00448890(o + 0xF8, rot.f[2], s + 0xD58, D_L01_001DE3FC * 0.017453292f * 0.00040000002f,
                      D_L01_001DE3FC * 0.017453292f * 0.00040000002f, D_L01_001DE400 * 0.017453292f * 0.020000001f, 0);
    rot.f[0] = func_0038DAB8(rot.f[0], *(f32 *)(s + 0xD58) * *(f32 *)(s + 0xD18) * D_L01_001DE410);
    if (D_L01_001DE404 * 0.017453292f < rot.f[0]) {
        rot.f[0] = D_L01_001DE404 * 0.017453292f;
    } else if (rot.f[0] < -(D_L01_001DE404 * 0.017453292f)) {
        rot.f[0] = -(D_L01_001DE404 * 0.017453292f);
    }
    func_L01_00448890(o + 0xF0, rot.f[0], s + 0xD50, D_L01_001DE40C * 0.017453292f * 0.00040000002f,
                      D_L01_001DE40C * 0.017453292f * 0.00040000002f, D_L01_001DE408 * 0.017453292f * 0.020000001f, 0);
    rot.q = *(u128_t *)(t + 0x70);
    if (r == 2) {
        if (D_L01_001DE3EC < fabs_asm(func_0038DBA0(*(f32 *)(o + 0xF0), rot.f[0]))
            || D_L01_001DE3EC < fabs_asm(func_0038DBA0(*(f32 *)(o + 0xF4), rot.f[1]))
            || D_L01_001DE3EC < fabs_asm(func_0038DBA0(*(f32 *)(o + 0xF8), rot.f[2]))) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L01_003AC000 */
