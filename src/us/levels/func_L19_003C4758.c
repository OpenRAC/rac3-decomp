/* NTSC-U counterpart of func_L19_003C6708 (src/levels/19_thran_asteroid_belt/L19_003C6708.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L19_003C4758 */
typedef struct { u8 pad0[0x24]; u8 *f24; u8 pad28[0xC]; u16 f34; u8 pad36[0x32]; u8 *f68; u8 pad6C[0x2C]; s32 f98; u8 pad9C[0x64]; } M_003C6708;

typedef struct { u8 pad0[0x30]; f32 x30, x34, x38; u8 pad3C[0x44]; } P_003C6708;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    struct { f32 x, y, z; } *marker;
    s16 f44;
    s16 f46;
    s32 f48;
    s32 f4C;
} V_003C6708;

extern s32 D_L19_001D66D4;
extern s32 D_L19_001D66D0;
extern s32 D_L19_001E6470[];
extern u8 *D_L19_001DF71C;
extern u8 *D_L19_001DF800;
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 D_0014270B[];
extern u8 D_0014270C[];
extern u8 D_001A71C4[];
extern u32 D_00142C54[];
extern s32 D_001A8000[];
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_L19_001E2080[];
extern u16 D_L19_001DF42C[] __attribute__((section(".sdata")));
extern s16 *D_L19_0021C260[];
extern s32 D_L19_001DF758;
extern f32 D_L19_001DF050;
__asm__(".extern D_L19_001DEA74, 4");
__asm__(".extern D_L19_001DEA78, 4");
__asm__(".extern D_L19_001DEA7C, 4");
__asm__(".extern D_L19_001DEA80, 4");
__asm__(".extern D_L19_001DEA84, 4");
extern f32 D_L19_001DEA74;
extern f32 D_L19_001DEA78;
extern f32 D_L19_001DEA7C;
extern f32 D_L19_001DEA80;
extern s32 D_L19_001DEA84;

extern s32 func_L01_00448E90(void *);
extern void func_003BD360(void *);
extern void func_L19_003C4F68(); /* defined later in this file with an H_6F18 * parameter */
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_00399F90(void);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L19_003C4F80(void *);
extern void func_L19_003BD048(void *, void *, void *);
extern void func_L01_004A6DF8(void *, s32);
extern void func_L01_00417F60(s32, s32);
extern void *func_L01_003F08D8(s32, s32);
extern void func_L16_00400938(s32, void *);
extern void func_L01_003F0980(s32, void *);
extern s32 func_L01_00452F60(void *);
extern void func_L01_003E9588(s32, void *, void *, s32, s32, s32);
extern void func_L01_003E94A0(s32, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern void func_L01_003E9510(s32, void *);
extern void func_L01_003E9730(s32, s32);
extern void func_L01_0050DA68(void *, s32, f32);
extern f32 func_003BEBF8(void *, f32, f32);
extern void func_L01_00438430(s32);
extern void func_L19_003C50A8(void *);

void func_L19_003C4758(u8 *o) {
    vu0_v4 sum;
    vu0_v4 rot;
    V_003C6708 *v;
    u8 *m;
    u8 *p;
    s16 *list;
    f32 count;
    s32 all;

    v = *(V_003C6708 **)(o + 0x68);
    if (!func_L01_00448E90(o + 0x10)) {
        return;
    }
    if ((u32)(D_L19_001D66D4 - 1) < 2 || D_L19_001D66D0 == 1 || D_L19_001D66D0 == 2) {
        if (D_L19_001E6470[0] == 1) {
            m = D_L19_001DF71C + (v->f4C << 8);
            if (m) {
                func_003BD360(m);
            }
        }
        return;
    }
    switch (o[0x20]) {
    case 0:
        func_L19_003C4F68(o);
        func_L01_00441FB8(o, 1, -1);
        break;
    case 1:
        if (func_0037E0F0(D_001A4C60, v->f14, 0) || D_001A4C60[0x2564] == 1) {
            D_0014270B[0] = 1;
            func_00399F90();
            func_L01_00441FB8(o, 2, -1);
        }
        break;
    case 2:
        if (D_001A71C4[0] != 1) {
            func_L19_003C4F80(o);
        }
        func_L19_003BD048(D_L19_001DF71C + (v->f04 << 8), D_L19_001DF800 + (v->f0C << 7) + 0x30, D_L19_001DF800 + (v->f0C << 7) + 0x70);
        func_L01_00441FB8(o, 3, -1);
        break;
    case 3:
        if (D_00142C54[0] & 0x800000) {
            if ((*(unsigned long *)((u8 *)&((M_003C6708 *)D_L19_001DF71C)[v->f04] + 0x30) & ((unsigned long)0x8208 << 29)) == ((unsigned long)0x8200 << 23)
                && ((M_003C6708 *)D_L19_001DF71C)[v->f04].f98 == 0) {
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f34 &= 0xFFBE;
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f34 |= *(u16 *)(((M_003C6708 *)D_L19_001DF71C)[v->f04].f24 + 0x44) & 0x1000;
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f98 = *(s32 *)(((M_003C6708 *)D_L19_001DF71C)[v->f04].f24 + 0x10);
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f34 &= 0xFFFD;
            }
            m = D_L19_001DF71C + (v->f4C << 8);
            if (m && m[0x20] != 0xFE && m[0x20] != 0xFD) {
                func_003BD360(m);
            }
        } else {
            if ((*(unsigned long *)((u8 *)&((M_003C6708 *)D_L19_001DF71C)[v->f04] + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23)
                || ((M_003C6708 *)D_L19_001DF71C)[v->f04].f98 != 0) {
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f34 |= 0x41;
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f34 &= 0xEFFF;
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f98 = 0;
                func_L01_004A6DF8(&((M_003C6708 *)D_L19_001DF71C)[v->f04], 1);
                ((M_003C6708 *)D_L19_001DF71C)[v->f04].f34 |= 2;
            }
        }
        if (func_0037E0F0(D_001A4C60, v->f38, 0)) {
            if (++v->f46 > 1200) {
                if (D_001A8000[0] >= 0) {
                    func_L01_00417F60(0xB85, 0x28);
                }
                v->f46 = 0;
            }
            if (v->marker == 0) {
                v->marker = func_L01_003F08D8(0, 5);
            }
            if (v->marker != 0) {
                v->marker->z = D_L19_001DEA74;
                v->marker->y = D_L19_001DEA78;
                v->marker->x = D_L19_001DEA7C;
                func_L16_00400938(0, v->marker);
            }
        } else if (v->marker) {
            func_L01_003F0980(0, v->marker);
            v->marker = 0;
        }
        if (func_0037E0F0(D_001A4C60, v->f3C, 0)) {
            *(f32 *)(D_001A4C60 + 0x19DC) = D_L19_001DEA80;
        } else {
            *(f32 *)(D_001A4C60 + 0x19DC) = 0.0f;
        }
        *(s32 *)(((M_003C6708 *)D_L19_001DF71C)[v->f28].f68 + 0xC) = func_L01_00452F60(D_L19_001DF71C + (v->f2C << 8));
        D_L19_001DF42C[0]++;
        if (v->f24 >= 0 && func_0037E0F0(D_001A4C60, v->f24, 0)) {
            if (!D_L19_001DEA84) {
                if (++v->f44 > 30) {
                    func_L01_003E9588(0, D_L19_001E2080, D_L19_001E2080 + 0x10, 0, 0, 0);
                    func_L01_003E94A0(0, D_L19_001DF800 + (v->f34 << 7) + 0x30);
                    D_L19_001DEA84 = 1;
                    v->f24 = -1;
                }
            } else {
                v->f30 = -1;
                v->f24 = -1;
            }
        }
        if (D_L19_001DEA84 && v->f30 >= 0) {
            qzero(&sum);
            count = 0.0f;
            all = 1;
            list = D_L19_0021C260[v->f30];
            while ((v->f30 & 0xFF) != 0xFF && v->f30 <= D_L19_001DF758 && list
                   && (list[-1] >= 0 || list == D_L19_0021C260[v->f30])) {
                u8 *e = D_L19_001DF71C + ((*(u16 *)list & 0x7FFF) << 8);
                if (!e) {
                    break;
                }
                vec_add_ab(&sum, &sum, e + 0x10);
                count += 1.0f;
                list++;
                if (e[0x20] != 2) {
                    all = 0;
                }
            }
            func_003886E8(&sum, &sum, 1.0f / count);
            rot.x = 0.0f;
            rot.y = -func_00388A28(func_00388800(D_L19_001DF800 + (v->f34 << 7) + 0x30, &sum),
                                   sum.z - ((P_003C6708 *)D_L19_001DF800)[v->f34].x38);
            rot.z = func_00388A28(sum.x - ((P_003C6708 *)D_L19_001DF800)[v->f34].x30, sum.y - ((P_003C6708 *)D_L19_001DF800)[v->f34].x34);
            func_L01_003E9510(0, &rot);
            if (all) {
                u8 *hero = D_001A4BE0;
                *(f32 *)(hero + 0x98) = func_00388A28(sum.x - *(f32 *)(hero + 0x80), sum.y - *(f32 *)(hero + 0x84));
                func_L01_003E9730(0, 2);
                v->f30 = -1;
            }
        }
        if (func_L01_00452F60(D_L19_001DF71C + (v->f20 << 8))) {
            func_L01_00441FB8(o, 4, -1);
        }
        if ((D_001BBC40[v->f10 + (D_001D545C << 4)] & 0x80) && func_0037E0F0(D_001A4C60, v->f18, 0)) {
            func_L01_00441FB8(o, 4, -1);
        }
        break;
    case 4:
        if (*(u16 *)(o + 0x96) == 60) {
            func_L01_0050DA68(D_L19_001DF800 + (v->f48 << 7) + 0x30, 0, *(f32 *)(D_L19_001DF800 + (v->f48 << 7) + 0x78));
        }
        if (*(u16 *)(o + 0x96) >= 121) {
            func_003BEBF8(&D_L19_001DF050, 1.0f, 0.0200000014f);
        }
        if (*(u16 *)(o + 0x96) >= 181) {
            func_L01_00438430(v->f10);
            D_0014270C[0] = 1;
            func_00399F90();
            func_L19_003C50A8(o);
            func_L01_00441FB8(o, 1, -1);
        }
        break;
    }
    if (*(u16 *)(o + 0x96) < 0xFFFF) {
        ++*(u16 *)(o + 0x96);
    }
}
/* localdecomp:end func_L19_003C4758 */
