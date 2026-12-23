#include "common.h"

/* localdecomp:start func_L39_00556D80 */
typedef int Q_00556D80 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00556D80;
typedef struct {
    u8 p00[0x10];
    V4_00556D80 pos;
    u8 state;
    u8 p21[0x21];
    u8 f42;
    u8 p43[5];
    f32 f48;
    u8 p4C[0x14];
    u8 f60;
    u8 p61[7];
    struct P_00556D80 *f68;
    u8 p6C[0x54];
    V4_00556D80 vC0;
    u8 pD0[0x28];
    f32 fF8;
} O_00556D80;
typedef struct {
    u8 p0[0xA0];
    V4_00556D80 posA0;
    u8 pB0[0x2474];
    s32 f2524;
} Q2_00556D80;
typedef struct P_00556D80 {
    u8 p0[0xB0];
    s32 fB0;
    u8 pB4[0xB4];
    u8 f168[0x18];
    s32 f180;
    u8 p184[8];
    Q2_00556D80 *f18C;
} P_00556D80;
typedef struct {
    u8 p0[0x18];
    s32 f18;
    u8 p1C[4];
    V4_00556D80 f20;
} D_00556D80;

extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L39_00557890(void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004471A8(void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004455E8(void *, f32, f32, void *, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_0045A898(void *, void *, f32);
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 D_001D72B0_sda; __asm__(".extern D_001D72B0_sda, 4");
extern s32 D_001D72AC_sda; __asm__(".extern D_001D72AC_sda, 4");
extern s32 D_L39_002429C0;
__asm__(".extern D_L39_002429C0, 16");
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");
extern D_00556D80 D_L39_0025F740;

/* Update of the animal (class 0x10AE) that a non-player object was turned into: it idles,
   wanders, runs from the player who changed it and settles onto the ground, and bursts when
   damaged or on some surfaces. */
void func_L39_00556D80(O_00556D80 *moby) {
    V4_00556D80 goal;
    V4_00556D80 t1;
    V4_00556D80 pos;
    V4_00556D80 t30;
    V4_00556D80 t40;
    V4_00556D80 unused; /* never referenced: retail's frame has this 16-byte slot at 0x50 */
    Q_00556D80 x, y, r;
    P_00556D80 *pvars;
    Q2_00556D80 *owner;
    f32 away_angle;
    f32 roll;
    f32 owner_dist;
    f32 ang;
    s32 material;
    void *walker;

    pvars = moby->f68;
    if (func_L01_00447490(moby, 0x8010000, 0)) {
        func_L39_00557890(moby);
    }
    owner = pvars->f18C;
    away_angle = func_0038D160(moby->pos.x - owner->posA0.x, moby->pos.y - owner->posA0.y);
    func_L01_004471A8(moby, 0.4f);
    switch (moby->state) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (moby->f60 & 2) {
            roll = func_L39_005B4410(0.0f, 100.0f);
            if (roll >= 0.0f && roll < 20.0f) {
                func_003C3A10(moby, 0, 0, 8);
            }
            if (roll >= 20.0f && roll < 40.0f) {
                func_003C3A10(moby, 1, 0, 8);
            }
            if (roll >= 40.0f && roll < 100.0f) {
                func_003C3A10(moby, 2, 0, 8);
            }
        }
        if (moby->f42 == 2) {
            ang = func_0038DAB8(moby->fF8, 3.14159274f);
            func_L01_004455E8(moby, ang, 0.000488692196f, pvars->f168, 0.000628318579f, 0.0314159282f);
        }
        owner_dist = func_0038CF38(&moby->pos, &owner->posA0);
        if (owner_dist < 2.0f && D_001D72B0_sda == 0 && D_001D72AC_sda == 0) {
            func_L01_004450F0(moby, 2, -1);
            func_003C3A10(moby, 3, 0, 8);
            moby->f48 = 0.75f;
        }
        if (func_0038CAD0(&pvars->f180)) {
            if (D_L39_002429C0 == 0 && D_L39_002429BC == 0) {
                if (func_L39_005B4398(2)) {
                    func_L01_004450F0(moby, 5, -1);
                    pvars->f180 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
                    func_003C3A10(moby, 3, 0, 8);
                    moby->f48 = 0.75f;
                } else {
                    func_L01_004450F0(moby, 6, -1);
                    pvars->f180 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
                    func_003C3A10(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 6:
        if (moby->f60 & 2) {
            func_003C3A10(moby, 4, 0, 8);
        }
        if (func_0038CAD0(&pvars->f180)) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f180 = (func_L39_005B43C8(120, 600) * 5 + 2) / 6;
            func_003C3A10(moby, func_L39_005B4398(2), 0, 8);
        }
        break;
    case 5:
        if (moby->f60 & 2) {
            func_003C3A10(moby, 3, 0, 8);
            moby->f48 = 0.75f;
        }
        owner_dist = func_0038CF38(&moby->pos, &owner->posA0);
        if (owner_dist < 2.0f) {
            func_L01_004450F0(moby, 2, -1);
            moby->f48 = 0.1f;
            func_003C3A10(moby, 3, 0, 8);
        }
        if (func_0038CAD0(&pvars->f180)) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f180 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
        }
        walker = pvars->f168;
        func_L01_004455E8(moby, func_0038DAB8(moby->fF8, func_L39_005B4410(-45.0f, 45.0f) * 0.0174532924f), 0.000209439531f, walker, 0.000628318579f, 0.0157079641f);
        func_0038CF68(&t1, &moby->vC0, 10.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(t1));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(goal) : "j"(r));
        pos = moby->pos;
        func_L01_0045A898(moby, &goal, moby->fF8);
        if (pvars->fB0 >= 10) {
            func_L01_004455E8(moby, func_0038DAB8(moby->fF8, 3.14159274f), 0.000558505359f, walker, 0.000628318579f, 0.0157079641f);
        }
        break;
    case 2:
        owner_dist = func_0038CF38(&moby->pos, &owner->posA0);
        if (owner_dist < 2.0f) {
            walker = pvars->f168;
            func_L01_004455E8(moby, func_0038DAB8(moby->fF8, func_L39_005B4410(-30.0f, 30.0f) * 0.0174532924f), 0.000209439531f, walker, 0.000628318579f, 0.0157079641f);
            func_0038CF68(&t1, &moby->vC0, 10.0f);
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(t1));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(goal) : "j"(r));
            pos = moby->pos;
            func_L01_0045A898(moby, &goal, moby->fF8);
            if (pvars->fB0 >= 10) {
                func_L01_004455E8(moby, func_0038DAB8(moby->fF8, 3.14159274f), 8.37758125e-05f, walker, 0.000628318579f, 0.0157079641f);
            } else if (func_0038DBA0(away_angle, moby->fF8) > 0.52359879f) {
                func_L01_004455E8(moby, away_angle, 0.000558505359f, walker, 0.000628318579f, 0.0157079641f);
            }
        } else {
            moby->f48 = 1.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        func_L01_00451290(moby, &pos, 0);
        func_0038CF68(&pos, &pos, 4.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t30) : "j"(r));
        func_0038CF68(&pos, &pos, -1.0f);
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(t40) : "j"(r));
        if (func_003D3CB0(&t40, &t30, 0, moby, 0)) {
            if (D_L39_0025F740.f18 != owner->f2524) {
                moby->pos = D_L39_0025F740.f20;
            }
        }
        material = func_003D5630();
        if (material > 0 && material != 10 && D_001D72B0_sda == 0) {
            func_L39_00557890(moby);
            return;
        }
        func_L01_004450F0(moby, 0, -1);
        break;
    }
    pos = moby->pos;
    pos.z += 0.5f;
    moby->pos.z = func_003C3D30(&pos, 0, 0, 0.5f);
}
/* localdecomp:end func_L39_00556D80 */
