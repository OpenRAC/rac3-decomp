/* NTSC-U counterpart of func_L01_003C3D08 (src/levels/shared/L01_003BE598.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[88];
    s32 a[6];
    s32 b[4];
    s32 c[4];
    u8 pad1[224];
    u8 d[16];
} Obj_003C3C68;
typedef struct { u8 pad[0x25C4]; s32 w25C4; u8 pad25C8[0x283C - 0x25C8]; f32 f283C; } G_3C4008;
typedef struct { u8 pad[0x98]; s32 w98; } P_3C4008;
typedef struct { u8 pad[0x54]; P_3C4008 *p54; u8 pad58[0x100 - 0x58]; u8 b100; } B_3C4008;
typedef struct { u8 pad[0x20]; u8 b20; } M_3C4008;
typedef struct {
    u8 pad0[258];
    u8 active;
    u8 pad103[264 - 259];
    s32 group;
} O3C48A8;
#include "vu0.h"
extern s32 func_00388398(void *);
extern f32 func_L01_0040C018(void *, void *);
extern f32 func_00389380(f32, f32);
extern void func_L01_00441FB8(u8 *, s32, s32);
extern s32 func_L01_00452EC8(u8 *);
extern u8 D_001A30B0[];
extern void func_0039FB08(s32);
extern s32 func_00388398(void *);
extern f32 func_00389380(f32, f32);
extern s32 func_L01_004A6D20(s32, s32);
#include "vu0.h"
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern f32 func_L01_0040C018(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void func_0039FE80(s32, s32, u8 *);


/* localdecomp:start func_L01_003C24A0 */
extern void func_L01_003C33C0();
extern void func_L01_003C3F60(u8 *, u8 *);
extern void func_L01_003C4008(M_3C4008 *, B_3C4008 *);
extern s32 func_L01_003C4328(s32, u8 *);
extern void func_L01_003C4E78(u8 *, s32, s32);
extern void func_L01_003C3F30(void *, void *, int);
extern void func_L01_003C3A10(u8 *, u8 *);
extern void func_L01_003C56E8(void *, s32);
extern s32 func_0037E0F0(u8 *, s32, s32);
extern s32 func_L01_003C64B8(u8 *, u8 *);
extern void func_00388BD0(u8 *, u8 *);
extern void func_L01_003C55F8_003C24A0(u8 *, u8 *);
extern s32 func_L01_003C4FE0(M_3C4008 *);
extern void func_L01_003C4428(void *, u8 *);
extern void func_L01_003C43E0(s32, u8 *);
extern void func_L01_003C5640(u8 *, u8 *);
extern void func_L01_003C5F90(u8 *, u8 *, s32, s32, s32);
extern void func_L01_003C3C68(void *, Obj_003C3C68 *);
extern void func_L01_003C4468(u8 *, u8 *);
extern void func_L01_003C4640(s32, s32);
extern f32 func_L01_003C61E8(u8 *, u8 *, f32);
void func_L01_003C4570(s32, s32, s32);
extern void func_L01_004A6D70(s32, s32);
extern s32 func_L01_003C3D38(void *, u8 *);
extern s32 func_L01_004A6D20(s32, s32);
extern void func_0039FE80(s32, s32, u8 *);
extern void func_0039FB08(s32);
extern void func_L01_003C3E90(u8 *, u128_t *, u128_t *);
extern s32 func_L01_004B6C68(void);
extern void func_L01_003C54B0(u8 *, u8 *, f32 *, f32 *, f32 *);
extern f32 func_00389380(f32, f32);
extern f32 func_L01_0040C018(void *, void *);
extern f32 func_00389468(f32, f32);
extern void func_L01_003C39A0(u8 *, u8 *);
extern s32 func_L01_003C5780(u8 *, u8 *);
extern s32 func_L01_003C5CE0(u8 *, u8 *);
extern void func_L01_003C4690(void *, O3C48A8 *);
extern void func_L01_003C48A8(void *, O3C48A8 *);
extern s32 func_L01_003C4DE8(u8 *);
extern void func_L01_004026A0(void *, void *);
extern void func_L01_003C74E0(u8 *);
extern s32 func_00388398(void *);
extern s32 func_L01_00452EC8(u8 *);
extern void func_L01_00441FB8(u8 *, s32, s32);

extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 D_001A30B0[];
extern u8 D_001BBC40[][16];
extern s16 D_001A4DC0[];
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern s32 D_L01_001F3FC0[];
extern f32 D_L01_001DF9D0;
extern s32 D_L01_001DED18_003C24A0;
extern f32 D_L01_001DED1C_003C24A0;
extern f32 D_L01_001DED20_003C24A0;
extern f32 D_L01_001DED24;
extern f32 D_L01_001DED28;
extern s32 D_L01_001DED38;
__asm__(".extern D_L01_001DED18_003C24A0, 4");
__asm__(".extern D_L01_001DED1C_003C24A0, 4");
__asm__(".extern D_L01_001DED20_003C24A0, 4");
__asm__(".extern D_L01_001DED24, 4");
__asm__(".extern D_L01_001DED28, 4");
__asm__(".extern D_L01_001DED38, 4");

typedef struct {
    u128_t q0;
    u128_t q10;
    u8 pad20[0x4C - 0x20];
    s32 w4C;
    u8 pad50[0xA0 - 0x50];
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 wAC;
    s32 wB0;
    u8 padB4[0xC8 - 0xB4];
    s32 wC8;
    u8 padCC[0xD8 - 0xCC];
    s32 wD8;
    u8 padDC[4];
    s32 wE0;
    u8 padE4[0xF0 - 0xE4];
    s32 wF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
    u8 b100;
    u8 b101;
    u8 pad102[2];
    s32 w104;
    s32 w108;
    s32 w10C;
    u128_t q110;
    f32 f120;
    f32 f124;
    f32 f128;
    u8 pad12C[0x674 - 0x12C];
    f32 f674;
    u8 pad678[0x6A8 - 0x678];
    f32 f6A8;
    u8 pad6AC[0x6BC - 0x6AC];
    s32 w6BC;
    s32 a6C0[4];
    s32 a6D0[4];
    s32 a6E0[4];
    u8 pad6F0[0x10];
    s32 a700[4];
    s32 a710[4];
    u8 pad720[0x750 - 0x720];
    s32 a750[4];
} V_003C3D08;

typedef struct { u8 pad[0x96]; u16 h96; } Mob_003C3D08;

static __inline__ s32 stop_003C3D08(s32 id, s32 owner)
{
    if (id != -1) {
        u8 *e = D_001A30B0 + id * 128;
        if (*(s32 *)(e + 0xDC) == owner && e[0xD0] != 0) {
            func_0039FB08(id);
        }
    }
    return -1;
}

void func_L01_003C24A0(u8 *m)
{
    u8 *obj = *(u8 **)(m + 0x68);
    V_003C3D08 *v = (V_003C3D08 *)obj;
    vu0_v4 oldpos;
    vu0_v4 oldvel;
    s32 i;
    s32 r;
    s32 owner;
    s32 cur;
    s32 t;
    s32 moved;
    f32 f;
    f32 a, b, c;

    if (m[0x20] == 0) {
        func_L01_003C33C0(m, obj);
    }
    oldpos = *(vu0_v4 *)(m + 0x10);
    oldvel = *(vu0_v4 *)(m + 0xF0);
    *(u128_t *)(m + 0x10) = v->q0;
    *(u128_t *)(m + 0xF0) = v->q10;
    func_L01_003C3F60(m, obj);
    func_L01_003C4008((M_3C4008 *)m, (B_3C4008 *)obj);
    switch (m[0x20]) {
    case 1:
        i = func_L01_003C4328((s32)m, obj);
        if (i >= 0) {
            if (i != v->w6BC) {
                func_L01_003C4E78(m, i, 0);
            }
            func_L01_003C3F30(m, obj, v->a6D0[i]);
            func_L01_003C3A10(m, obj);
            func_L01_003C56E8(m, (s32)obj);
            func_L01_00441FB8(m, 4, -1);
        } else {
            s32 t = v->a710[v->w6BC];
            if (t != -1 && func_0037E0F0(D_001A4C60, t, 0)) {
                func_L01_00441FB8(m, 3, -1);
            }
        }
        break;
    case 2:
        i = func_L01_003C4328((s32)m, obj);
        if (i >= 0) {
            if (i != v->w6BC) {
                func_L01_003C4E78(m, i, 0);
            }
            func_L01_003C3F30(m, obj, v->a6D0[i]);
            func_L01_003C3A10(m, obj);
            func_L01_003C56E8(m, (s32)obj);
            func_L01_00441FB8(m, 4, -1);
        }
        break;
    case 3:
        if (func_L01_00452EC8(m)) {
            func_L01_003C3A10(m, obj);
        }
        r = func_L01_003C64B8(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        if (r == 2) {
            v->wC8 = 0;
            func_L01_003C55F8_003C24A0(m, obj);
            func_L01_00441FB8(m, 4, -1);
        }
        break;
    case 4:
        i = func_L01_003C4328((s32)m, obj);
        if (i >= 0 && i != v->w6BC) {
            func_L01_003C4E78(m, i, 0);
            func_L01_003C3F30(m, obj, v->a6D0[i]);
            func_L01_003C3A10(m, obj);
            func_L01_003C56E8(m, (s32)obj);
            func_L01_00441FB8(m, 4, -1);
        }
        break;
    case 5:
        if (func_L01_003C4FE0((M_3C4008 *)m)) {
            func_L01_003C4428(m, obj);
            func_L01_003C55F8_003C24A0(m, obj);
        } else {
            func_L01_003C43E0((s32)m, obj);
            func_L01_003C5640(m, obj);
        }
        if (v->wB0 == 0) {
            func_L01_00441FB8(m, 6, -1);
        }
        break;
    case 6:
        if (func_L01_00452EC8(m)) {
            func_L01_003C5640(m, obj);
            func_L01_003C5F90(m, obj, v->a700[v->w6BC], -1, 0);
        }
        r = func_L01_003C64B8(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        if (r != 0) {
            func_L01_00441FB8(m, 7, -1);
        }
        break;
    case 7:
        if (func_L01_00452EC8(m)) {
            func_L01_003C3C68(m, (Obj_003C3C68 *)obj);
        }
        break;
    case 8:
        if (func_L01_00452EC8(m)) {
            v->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        func_L01_003C4468(m, obj);
        if (v->wF0 != 0) {
            if (func_00388398(&v->wF0)) {
                D_L01_001DF9D0 = 2.0f;
                func_L01_003C4640((s32)m, (s32)obj);
                func_L01_00441FB8(m, 10, -1);
            } else {
                D_L01_001DF9D0 = (1.0f - (f32)v->wF0 / (f32)D_L01_001DED38) * 1.1f;
            }
        } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            v->wF0 = D_L01_001DED38;
        }
        ((Mob_003C3D08 *)m)->h96++;
        if (((Mob_003C3D08 *)m)->h96 > (D_L01_001DED18_003C24A0)) {
            func_L01_003C5640(m, obj);
            func_L01_00441FB8(m, 9, -1);
        } else {
            func_L01_003C4570((s32)m, (s32)obj, 1);
        }
        break;
    case 9:
        D_001A4DC0[0] = 2;
        if (v->wF0 != 0) {
            if (func_00388398(&v->wF0)) {
                D_L01_001DF9D0 = 2.0f;
                func_L01_003C4640((s32)m, (s32)obj);
                func_L01_00441FB8(m, 10, -1);
            } else {
                D_L01_001DF9D0 = (1.0f - (f32)v->wF0 / (f32)D_L01_001DED38) * 1.1f;
            }
        } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            v->wF0 = D_L01_001DED38;
        }
        r = func_L01_003C64B8(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        func_L01_003C4468(m, obj);
        f = func_L01_003C61E8(m, obj, D_L01_001DED1C_003C24A0 + D_L01_001DED20_003C24A0 + 1.0f);
        if (f < D_L01_001DED1C_003C24A0 + D_L01_001DED20_003C24A0) {
            if (f < D_L01_001DED20_003C24A0) {
                D_L01_001DF9D0 = 2.0f;
                f = 0.0f;
            } else {
                D_L01_001DF9D0 = 1.0f - (f - D_L01_001DED20_003C24A0) / D_L01_001DED1C_003C24A0;
            }
        }
        if (f == 0.0f || r != 0) {
            D_L01_001DF9D0 = 2.0f;
            func_L01_003C4640((s32)m, (s32)obj);
            func_L01_00441FB8(m, 10, -1);
        } else {
            func_L01_003C4570((s32)m, (s32)obj, 1);
        }
        break;
    case 11:
        if (func_L01_00452EC8(m)) {
            v->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        if (v->wF0 != 0) {
            if (func_00388398(&v->wF0)) {
                D_L01_001DF9D0 = 2.0f;
                func_L01_003C4640((s32)m, (s32)obj);
                func_L01_00441FB8(m, 12, -1);
            } else {
                D_L01_001DF9D0 = (1.0f - (f32)v->wF0 / (f32)D_L01_001DED38) * 1.1f;
            }
        } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            v->wF0 = D_L01_001DED38;
        }
        r = func_L01_003C64B8(m, obj);
        func_00388BD0(m + 0xC0, m + 0xF0);
        func_L01_003C4468(m, obj);
        f = func_L01_003C61E8(m, obj, D_L01_001DED24 + D_L01_001DED28 + 1.0f);
        if (f < D_L01_001DED24 + D_L01_001DED28) {
            if (f < D_L01_001DED28) {
                D_L01_001DF9D0 = 2.0f;
                f = 0.0f;
            } else {
                D_L01_001DF9D0 = 1.0f - (f - D_L01_001DED28) / D_L01_001DED24;
            }
        }
        if (f == 0.0f || r != 0) {
            D_L01_001DF9D0 = 2.0f;
            func_L01_003C4640((s32)m, (s32)obj);
            func_L01_00441FB8(m, 12, -1);
        } else {
            func_L01_003C4570((s32)m, (s32)obj, 1);
        }
        break;
    case 12:
        if (func_L01_00452EC8(m)) {
            v->wC8 = 0;
        }
    case 10:
        D_L01_001DF9D0 = 2.0f;
        D_001A4DC0[0] = 2;
        break;
    }

    if (v->wAC != D_L01_001F3FC0[0]) {
        func_L01_004A6D70(0, v->w4C);
        if (v->wD8 != 0) {
            func_L01_004A6D70(0, v->wD8);
        }
        v->wA0 = -1;
        func_L01_004A6D70(1, v->w4C);
        if (v->wD8 != 0) {
            func_L01_004A6D70(1, v->wD8);
        }
        v->wA8 = -1;
        v->wAC = D_L01_001F3FC0[0];
    }
    if (D_L01_001F3FC0[0] == v->wE0) {
        owner = v->wD8;
    } else {
        owner = v->w4C;
    }
    if (func_L01_003C3D38(m, obj)) {
        moved = 0;
        if (!func_L01_004A6D20(owner, v->wA8)) {
            if ((*(G_3C4008 *)&D_001A4BE0).w25C4 != 0x74) {
                if (v->a6E0[v->w6BC] != 0 ||
                    m[0x20] == 8 || m[0x20] == 9 || m[0x20] == 10 || m[0x20] == 11 || m[0x20] == 12) {
                    v->wA8 = ((s32 (*)(s32, s32, s32))func_0039FE80)(1, 4, owner);
                } else {
                    v->wA8 = stop_003C3D08(v->wA8, owner);
                }
            } else {
                v->wA8 = stop_003C3D08(v->wA8, owner);
            }
        } else if ((*(G_3C4008 *)&D_001A4BE0).w25C4 == 0x74) {
            v->wA8 = stop_003C3D08(v->wA8, owner);
        }
        func_L01_003C3E90(obj, (u128_t *)(m + 0x10), (u128_t *)(m + 0xF0));
        if (func_L01_004B6C68() && v->fF4 > 0.0f) {
            v->fF4 = v->fF4 - 0.0166666675f;
            if (v->fF4 < 0.0f) {
                v->fF4 = 0.0f;
            }
        } else if (v->fF4 < 1.0f) {
            v->fF4 = v->fF4 + 0.0166666675f;
            if (1.0f < v->fF4) {
                v->fF4 = 1.0f;
            }
        }
        if (0.0f < v->fF4) {
            func_L01_003C54B0(m, obj, &a, &b, &c);
            *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) + a * v->fF4;
            *(f32 *)(m + 0xF0) = func_00389380(*(f32 *)(m + 0xF0), b * v->fF4);
            *(f32 *)(m + 0xF4) = func_00389380(*(f32 *)(m + 0xF4), c * v->fF4);
        }
        if (func_L01_0040C018(m + 0x10, &v->q110) > 9.9999994e-11f ||
            func_00389468(*(f32 *)(m + 0xF0), v->f120) > 1.7453292e-06f ||
            func_00389468(*(f32 *)(m + 0xF4), v->f124) > 1.7453292e-06f ||
            func_00389468(*(f32 *)(m + 0xF8), v->f128) > 1.7453292e-06f) {
            func_L01_003C39A0(m, obj);
            moved = 1;
        }
        switch (v->wB0) {
        case 0:
            v->wA0 = stop_003C3D08(v->wA0, owner);
            break;
        case 1:
            if (func_L01_003C5780(m, obj)) {
                v->wA0 = stop_003C3D08(v->wA0, owner);
                v->wB0 = 2;
            } else if (!func_L01_004A6D20(owner, v->wA0) &&
                       (*(G_3C4008 *)&D_001A4BE0).w25C4 != 0x74) {
                v->wA0 = ((s32 (*)(s32, s32, s32))func_0039FE80)(0, 4, owner);
            }
            break;
        case 2:
            v->wA0 = stop_003C3D08(v->wA0, owner);
            func_L01_003C5780(m, obj);
            break;
        case 3:
            if (func_L01_003C5CE0(m, obj)) {
                v->wA0 = stop_003C3D08(v->wA0, owner);
                v->wB0 = 0;
            } else if (!func_L01_004A6D20(owner, v->wA0) &&
                       (*(G_3C4008 *)&D_001A4BE0).w25C4 != 0x74) {
                v->wA0 = ((s32 (*)(s32, s32, s32))func_0039FE80)(0, 4, owner);
            }
            break;
        }
        if (!moved) {
            if (fabs_asm(v->f674 - v->fF8) > 1.7453292e-06f ||
                fabs_asm(v->f6A8 - v->fFC) > 9.9999997e-06f) {
                func_L01_003C39A0(m, obj);
            }
        }
    } else {
        v->wA0 = stop_003C3D08(v->wA0, owner);
        v->wA8 = stop_003C3D08(v->wA8, owner);
    }
    if (func_L01_003C3D38(m, obj)) {
        switch (m[0x20]) {
        case 8:
        case 9:
        case 10:
            t = v->a750[v->w6BC];
            if (t < 0) {
                cur = v->a6C0[v->w6BC];
            } else {
                cur = t;
            }
            break;
        case 11:
        case 12:
            t = v->a750[v->w104];
            if (t < 0) {
                cur = v->a6C0[v->w104];
            } else {
                cur = t;
            }
            break;
        default:
            cur = v->a6C0[v->w6BC];
            break;
        }
    } else {
        cur = -1;
    }
    if (v->w108 != -1) {
        if (D_001D545C == 9 && D_L01_001F3FC0[0] == v->wE0) {
            func_L01_003C4690(m, (O3C48A8 *)obj);
        } else if (v->b101 != 0 || cur != D_L01_001F3FC0[0] ||
                   (v->w10C != -1 && !(D_001BBC40[D_001D545C][v->w10C] & 0x80))) {
            func_L01_003C48A8(m, (O3C48A8 *)obj);
        } else {
            func_L01_003C4690(m, (O3C48A8 *)obj);
        }
    }
    if (func_L01_003C3D38(m, obj) && cur == D_L01_001F3FC0[0] && !func_L01_003C4DE8(m)) {
        func_L01_004026A0(func_L01_003C74E0, m);
    }
}
/* localdecomp:end func_L01_003C24A0 */
