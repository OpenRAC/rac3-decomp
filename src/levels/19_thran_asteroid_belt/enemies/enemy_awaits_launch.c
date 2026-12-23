#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { char p[0x444]; int f444; char q[0x470-0x448]; u128_t v; } B;
typedef struct { char p[0x10]; u128_t v; char q[0x68-0x20]; B *b; } A;

/* localdecomp:start func_L19_003C0938 */
extern void func_L19_003C2628(void *, void *, int, float);

/* Moves the walker in mode 3: ballistic, using the velocity in its pvars and gravity. */
void func_L19_003C0938(char *moby) {
    func_L19_003C2628(moby, moby + 0x10, 3, *(float *)(moby + 0xF8));
}
/* localdecomp:end func_L19_003C0938 */

/* localdecomp:start func_L19_003C0960 */
typedef struct { f32 x, y, z, w; } V_3C0960 __attribute__((aligned(16)));
__asm__(".extern D_L19_001DE83C, 4");
__asm__(".extern D_L19_001DE844, 4");
__asm__(".extern D_L19_001DE848, 4");
__asm__(".extern D_L19_001DE84C, 4");
__asm__(".extern D_L19_001DE850, 4");
__asm__(".extern D_L19_001DE854, 4");
__asm__(".extern D_L19_001DE858, 4");
__asm__(".extern D_L19_001DE85C, 4");
__asm__(".extern D_L19_001DE860, 4");
__asm__(".extern D_L19_001DE870, 4");
__asm__(".extern D_L19_001DE878, 4");
extern f32 D_L19_001DE83C;
extern s32 D_L19_001DE844;
extern f32 D_L19_001DE848;
extern f32 D_L19_001DE84C;
extern f32 D_L19_001DE850;
extern f32 D_L19_001DE854;
extern f32 D_L19_001DE858;
extern f32 D_L19_001DE85C;
extern f32 D_L19_001DE860;
extern f32 D_L19_001DE870;
extern s32 D_L19_001DE878;
extern u8 *D_L19_0021D500[];
extern u8 D_001A4C60[];
extern u8 *D_001A73E8[];
extern s32 func_L01_0044C108(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_003C2880(void *);
extern void func_L19_003C1F18(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L19_003C2A98(u8 *);
extern s32 func_L01_004561E0(void *);
extern u8 *func_00382348(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_L01_004395E0(u8 *);
extern void func_L01_0045AA30(void *, void *);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L19_003C0938(char *);
extern void func_003C4C18(void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382468(s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L19_003C2628(void *, void *, int, float);
typedef void (*Move_3C0960)(void *, void *, f32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038DB48(f32);
extern void func_L19_003C27A8(u8 *);
extern void func_L19_003C0910(char *);
extern s32 func_L01_00454370(void *, void *);
extern void func_L19_003C2A20(void *);
extern void func_L19_003C2930(void *);
extern void func_L19_003C29D0(A *);

typedef struct {
    u8 pad0[0x30];
    f32 health;
    u8 pad34[0xA];
    u8 f3E;
    u8 pad3F[0x31];
    f32 f70;
    f32 f74;
    u8 pad78[0x7C];
    u8 *fF4;
    u8 padF8[0x4];
    s32 fFC;
    u8 pad100[0x10];
    f32 f110;
    f32 f114;
    f32 f118;
    u8 pad11C[0x44];
    V_3C0960 f160;
    u8 pad170[0x20];
    f32 f190;
    f32 f194;
    u8 pad198[0x88];
    V_3C0960 target_pos;
    u8 *target;
    s16 has_target;
    u8 pad236[0x1DE];
    s16 timer;
    s16 f416;
    u8 pad418[0x4];
    s32 f41C;
    u8 pad420[0x10];
    s32 f430;
    s32 f434;
    s32 f438;
    f32 f43C;
    u8 pad440[0x8];
    f32 f448;
    u8 pad44C[0xC];
    s32 f458;
    s32 f45C;
    V_3C0960 goal;
    V_3C0960 home;
} P_3C0960;
/* Main update of the class 0x1C13 enemy: waits dormant, is launched and lands, idles or patrols,
   approaches the target, strikes and leaps, and dies or returns home when its health is gone. */
void func_L19_003C0960(u8 *obj) {
    P_3C0960 *pvars;
    V_3C0960 v10;
    V_3C0960 v20;
    V_3C0960 v30;
    V_3C0960 v40;

    if (func_L01_0044C108(obj + 0x10) == 0)
        return;
    pvars = *(P_3C0960 **)(obj + 0x68);
    if (obj[0x20] == 0 && func_0038CF38(obj + 0x10, D_001A4C60) < 9.0f) {
        func_003C2880(obj);
        return;
    }
    func_L19_003C1F18(obj);
    if (obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD)
        return;
    if (obj[0x20] != 0x10) {
        switch (obj[0x95]) {
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            if (pvars->has_target == 1) {
                func_L01_004450F0(obj, 9, 6);
                func_L19_003C2A98(obj);
            }
            break;
        case 5:
            if (func_L01_004561E0(obj) != 0)
                pvars->f416 = 500;
            if (pvars->has_target == 1) {
                func_L01_004450F0(obj, 9, 6);
                func_L19_003C2A98(obj);
            }
            if (pvars->f416 <= 0)
                func_L01_004450F0(obj, 6, 4);
            break;
        case 6:
            if (pvars->has_target == 0)
                func_L01_004450F0(obj, 8, 5);
            if (pvars->target != 0) {
                u8 *q = func_00382348(pvars->target);
                if (q != 0)
                    q[0x31] = 0xFF;
            }
            break;
        case 7:
            if (func_L01_004561E0(obj) != 0)
                func_L19_003C2A98(obj);
            break;
        }
    }
    switch (obj[0x20]) {
    case 1:
        if (func_L01_004561B8(obj) != 0) {
            *(s32 *)(obj + 0x98) = 0;
            *(u16 *)(obj + 0x34) = (*(u16 *)(obj + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(obj, 1);
        }
        break;
    case 2:
        if (func_L01_004561B8(obj) != 0) {
            *(s32 *)(obj + 0x98) = 0;
            *(u16 *)(obj + 0x34) &= 0xEFFF;
            pvars->f3E = 3;
            if (obj[0x43] != 2)
                func_003C3A10(obj, 2, 0, 0);
        }
        if (pvars->has_target == 1) {
            func_L19_003C2A98(obj);
            func_L01_004450F0(obj, 3, -1);
        }
        func_L19_003C0910((char *)obj);
        break;
    case 3:
        if (func_L01_004561B8(obj) != 0)
            pvars->timer = (func_00382498(0x1E, 0x5A) * 5 + 2) / 6;
        if (pvars->timer <= 0)
            func_L01_004450F0(obj, 4, -1);
        break;
    case 4: {
        s32 i;
        f32 d;
        f32 t;
        f32 a;
        f32 r;
        f32 h;
        s32 n;
        s32 k;
        if (func_L01_004561B8(obj) != 0) {
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
            *(u16 *)(obj + 0x34) |= 0x1000;
            if (obj[0x43] != 3)
                func_003C3A10(obj, 3, 0, 0);
        }
        if (obj[0x43] == 3 && obj[0x42] == obj[0x43]) {
            d = func_L01_004395E0(obj);
            qzero(&v10);
            t = 1.0f - (d - 0.0f) / 10.0f;
            v10.z = D_L19_001DE85C * t * t;
            ((s32 (*)(void *, void *))func_L01_0045AA30)(obj, &v10);
            for (i = 0; i < D_L19_001DE844; i++) {
                a = func_00382538();
                v20.x = func_0038D098(a) * pvars->f70;
                v20.y = func_0038D0B0(a) * pvars->f70;
                v20.z = 0.0f;
                vec_add_ba(&v20, &v20, obj + 0x10);
                v20.z = v20.z + pvars->f70;
                r = func_003824E0(0.5f, 2.0f) * 0.020000001f;
                v30.x = func_0038D098(a) * r;
                v30.y = func_0038D0B0(a) * r;
                v30.z = 0.0f;
                h = func_003824E0(0.01f, 0.25f);
                qzero(&v40);
                v30.z = v10.z * h;
                v30.w = 0.05f;
                v40.z = -0.020000001f;
                v40.w = 0.05f;
                n = (func_00382498(4, 0xC) * 5 + 2) / 6;
                k = (func_00382498(0x14, 0x46) * 5 + 2) / 6;
                func_L01_00463378(&v20, &v30, &v40, -1, -1, n, k, (func_00382498(0x1E, 0x2D) * 5 + 2) / 6, 0x10060);
            }
            if (10.0f <= d) {
                pvars->f448 = 0.0f;
                pvars->f3E = 1;
                if (obj[0x43] != 4)
                    func_003C3A10(obj, 4, 0, 0);
            }
        } else if (obj[0x43] == 4 && obj[0x42] == obj[0x43]) {
            qzero(&v10);
            pvars->f448 = pvars->f448 - 0.002f;
            v10.z = pvars->f448;
            ((s32 (*)(void *, void *))func_L01_0045AA30)(obj, &v10);
            if (*(f32 *)(obj + 0x18) <= pvars->home.z + 0.05f) {
                *(f32 *)(obj + 0x18) = pvars->home.z;
                if (obj[0x43] != 5)
                    func_003C3A10(obj, 5, 0, 0);
            }
        }
        if (obj[0x43] == 5 && func_L01_0044E1B8(obj, 28.0f) != 0) {
            func_L01_004450F0(obj, 9, 6);
            func_L19_003C0910((char *)obj);
        }
        break;
    }
    case 5: {
        s32 i;
        s32 col;
        s32 n;
        if (func_L01_004561B8(obj) != 0) {
            if (obj[0x43] != 6)
                func_003C3A10(obj, 6, 0, 0);
            pvars->fFC = 0;
        }
        v10 = *(V_3C0960 *)(obj + 0x10);
        *(f32 *)(obj + 0xF4) = func_0038DAB8(*(f32 *)(obj + 0xF4), 0.25132743f);
        func_L19_003C0938((char *)obj);
        for (i = 0; i < 2; i++) {
            qzero(&v20);
            func_003C4C18(&v20, 0.010000001f);
            qzero(&v30);
            v20.w = 0.5f;
            func_003C4C18(&v30, 0.002f);
            qzero(&v40);
            v30.w = 0.75f;
            func_003C4C18(&v40, 0.25f);
            vec_add_ab(&v40, &v40, obj + 0x10);
            col = func_0038DBD8(0x60202020, 0x60707070, func_003824E0(0.0f, 1.0f));
            n = ((func_00382468(0xF) + 0x1E) * 5 + 2) / 6;
            func_L01_00463378(&v40, &v20, &v30, col, 0x30707070, 8, n, ((func_00382468(0xF) + 5) * 5 + 2) / 6, -1);
        }
        if (pvars->f448 < 0.0f && pvars->fFC != 0) {
            *(f32 *)(obj + 0x18) = func_003C3D30(obj + 0x10, 0, 0, 0.5f);
            *(f32 *)(obj + 0xF4) = 0.0f;
            pvars->f3E = 1;
            func_L01_004450F0(obj, 6, 4);
        }
        break;
    }
    case 6:
        if (func_L01_004561B8(obj) != 0 || (obj[0x43] == 1 && (obj[0x60] & 2) && obj[0x42] == obj[0x43])) {
            if (obj[0x43] != 0)
                func_003C3A10(obj, 0, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 8);
            pvars->timer = (func_00382498(0xB4, 0x168) * 5 + 2) / 6;
        }
        if (pvars->timer == 0) {
            pvars->timer = -1;
            if (obj[0x43] != 1)
                func_003C3A10(obj, 1, 0, 8);
        }
        if (pvars->f434 != 0)
            func_L01_004450F0(obj, 7, 4);
        func_L19_003C0910((char *)obj);
        break;
    case 7: {
        f32 a;
        u8 *path;
        s32 n;
        if (func_L01_004561B8(obj) != 0) {
            if (obj[0x43] != 9)
                func_003C3A10(obj, 9, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x6C))[0x10]), 8);
            pvars->timer = (func_00382498(0x168, 0x1E0) * 5 + 2) / 6;
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
        }
        if (pvars->timer == 0) {
            pvars->timer = -1;
            if (obj[0x43] != 1)
                func_003C3A10(obj, 1, 0, 8);
        }
        if (obj[0x43] == 1) {
            if ((obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
                if (obj[0x42] != 9)
                    func_003C3A10(obj, 9, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x6C))[0x10]), 8);
                pvars->timer = (func_00382498(0x168, 0x1E0) * 5 + 2) / 6;
            }
            func_L19_003C0910((char *)obj);
            break;
        }
        ((Move_3C0960)func_L19_003C2628)(obj, &pvars->goal,
                                         func_0038D160(pvars->goal.x - *(f32 *)(obj + 0x10), pvars->goal.y - *(f32 *)(obj + 0x14)), 1);
        if (func_L01_0040E570(obj + 0x10, &pvars->goal) < D_L19_001DE83C * D_L19_001DE83C) {
            if (pvars->f430 >= 0) {
                path = D_L19_0021D500[pvars->f430];
                n = pvars->f438;
                pvars->goal = *(V_3C0960 *)(path + n * 16 + 0x10);
                pvars->f438 = n + 1;
                if (n + 1 >= *(s32 *)path)
                    pvars->f438 = 0;
            } else {
                a = func_00382538();
                pvars->goal.x = func_0038D098(a) * pvars->f43C;
                pvars->goal.y = func_0038D0B0(a) * pvars->f43C;
                pvars->goal.z = 0.0f;
                vec_add_ab(&pvars->goal, &pvars->goal, &pvars->home);
            }
        }
        break;
    }
    case 8:
        if (func_L01_004561B8(obj) != 0 || pvars->timer <= 0) {
            if (obj[0x43] != 1)
                func_003C3A10(obj, 1, 0, 5);
        }
        if (obj[0x43] == 1 && (obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
            if (obj[0x42] != 0)
                func_003C3A10(obj, 0, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 5);
            pvars->timer = (func_00382498(0x3C, 0xB4) * 5 + 2) / 6;
        }
        func_L19_003C0910((char *)obj);
        break;
    case 9: {
        f32 a;
        u8 *q;
        if (func_L01_004561B8(obj) != 0) {
            if (obj[0x43] != 10)
                func_003C3A10(obj, 10, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x70))[0x10]), 5);
        }
        a = func_0038D160(*(f32 *)(obj + 0x10) - pvars->target_pos.x, *(f32 *)(obj + 0x14) - pvars->target_pos.y);
        pvars->goal.x = func_0038D098(a) * D_L19_001DE870;
        pvars->goal.y = func_0038D0B0(a) * D_L19_001DE870;
        pvars->goal.z = 0.0f;
        vec_add_ab(&pvars->goal, &pvars->goal, &pvars->target_pos);
        ((Move_3C0960)func_L19_003C2628)(obj, &pvars->goal, 0.0f, 2);
        q = pvars->fF4;
        if (q != 0 && *(s16 *)(q + 0xAA) == 0x1C13) {
            switch (func_00382468(3)) {
            case 0:
                func_L01_004450F0(obj, 0xB, -1);
                break;
            case 1:
                func_L01_004450F0(obj, 0xC, -1);
                break;
            case 2:
                func_L01_004450F0(obj, 0xD, -1);
                break;
            }
        }
        if (func_L01_0040E570(obj + 0x10, &pvars->goal) < D_L19_001DE83C * D_L19_001DE83C)
            func_L01_004450F0(obj, 10, -1);
        break;
    }
    case 10:
        if (func_L01_004561B8(obj) != 0) {
            pvars->f41C = 4;
            pvars->f458 = D_L19_001DE878;
            pvars->f45C = 0;
            if (obj[0x43] != 0)
                func_003C3A10(obj, 0, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), pvars->f458 >> 1);
        }
        if (pvars->f458 <= 0 && pvars->f41C == 4) {
            pvars->f41C = 1;
            if (obj[0x43] != 0xC)
                func_003C3A10(obj, 0xC, 0, 5);
        }
        if (pvars->f45C == 0 && obj[0x43] == 0xC && (obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
            pvars->f41C = 2;
            if (obj[0x43] != 0xD)
                func_003C3A10(obj, 0xD, 0, 0);
        }
        if ((obj[0x43] == 0xD && func_L01_0044E1B8(obj, 40.0f) != 0) ||
            (pvars->f45C != 0 && obj[0x43] == 0xC && (obj[0x60] & 2) && obj[0x42] == obj[0x43])) {
            if (func_L01_0040E570(obj + 0x10, &pvars->target_pos) < D_L19_001DE860) {
                pvars->f41C = 3;
                if (obj[0x43] != 0xE)
                    func_003C3A10(obj, 0xE, 0, 7);
                func_L01_004450F0(obj, 0xB, -1);
            } else {
                func_L01_004450F0(obj, 9, -1);
            }
        }
        func_L19_003C27A8(obj);
        func_L19_003C0910((char *)obj);
        break;
    case 11: {
        f32 a;
        f32 r;
        if (func_L01_004561B8(obj) != 0) {
            if (obj[0x43] != 0xE)
                func_003C3A10(obj, 0xE, 0, 5);
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (func_L01_0044E1B8(obj, 6.0f) != 0) {
            pvars->f448 = D_L19_001DE848;
            pvars->f110 = func_0038D098(*(f32 *)(obj + 0xF8)) * -D_L19_001DE84C;
            pvars->f114 = func_0038D0B0(*(f32 *)(obj + 0xF8)) * -D_L19_001DE84C;
            pvars->f118 = 0.0f;
            obj[0xBC] = 3;
        }
        if (func_L01_0044E1B8(obj, 20.0f) != 0) {
            *(f32 *)(obj + 0x18) = func_003C3D30(obj + 0x10, 0, 0, 0.5f);
            pvars->f448 = 0.0f;
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (func_L01_0044E1B8(obj, 28.0f) != 0) {
            a = func_0038D160(*(f32 *)(obj + 0x10) - pvars->target_pos.x, *(f32 *)(obj + 0x14) - pvars->target_pos.y);
            r = *(f32 *)(pvars->target + 0xF8);
            if (D_L19_001DE860 < func_L01_0040E570(obj + 0x10, D_001A4C60))
                func_L01_004450F0(obj, 9, -1);
            else if (func_0038DB48(r - a) < 0.0f)
                func_L01_004450F0(obj, 0xC, -1);
            else
                func_L01_004450F0(obj, 0xD, -1);
        }
        ((Move_3C0960)func_L19_003C2628)(obj, &pvars->goal, *(f32 *)(obj + 0xF8), obj[0xBC]);
        break;
    }
    case 12:
    case 13: {
        f32 a;
        V_3C0960 *pv;
        if (func_L01_004561B8(obj) != 0) {
            a = func_0038DB48(*(f32 *)(obj + 0xF8) + (obj[0x20] == 0xD ? -1.5707964f : 1.5707964f));
            pv = &v10;
            v10 = *(V_3C0960 *)(obj + 0x10);
            v10.z = v10.z + 0.1f;
            v20.x = func_0038D098(a) * D_L19_001DE858;
            v20.y = func_0038D0B0(a) * D_L19_001DE858;
            v20.z = v10.z;
            if (func_003D3CB0(pv, &v20, 0, obj, 0) != 0) {
                func_L01_004450F0(obj, 9, -1);
            } else {
                if (obj[0x43] != (obj[0x20] == 0xD ? 7 : 8))
                    func_003C3A10(obj, obj[0x20] == 0xD ? 7 : 8, 0, 5);
                pvars->goal = *(V_3C0960 *)(obj + 0x10);
                obj[0xBC] = 0;
            }
        }
        if (func_L01_0044E1B8(obj, 6.0f) != 0) {
            pvars->f448 = D_L19_001DE850;
            a = func_0038DB48(*(f32 *)(obj + 0xF8) + (obj[0x20] == 0xD ? -1.5707964f : 1.5707964f));
            pvars->f110 = func_0038D098(a) * D_L19_001DE854;
            pvars->f114 = func_0038D0B0(a) * D_L19_001DE854;
            pvars->f118 = 0.0f;
            obj[0xBC] = 3;
        }
        if (func_L01_0044E1B8(obj, 23.0f) != 0) {
            *(f32 *)(obj + 0x18) = func_003C3D30(obj + 0x10, 0, 0, 0.5f);
            pvars->f448 = 0.0f;
            pvars->goal = *(V_3C0960 *)(obj + 0x10);
            obj[0xBC] = 0;
        }
        if (func_L01_0044E1B8(obj, 42.0f) != 0)
            func_L01_004450F0(obj, 9, -1);
        ((Move_3C0960)func_L19_003C2628)(obj, &pvars->goal, *(f32 *)(obj + 0xF8), obj[0xBC]);
        break;
    }
    case 14:
        if (func_L01_004561B8(obj) != 0 && obj[0x43] != 0xB)
            func_003C3A10(obj, 0xB, 0, 5);
        if (func_L01_0044E1B8(obj, 36.0f) != 0)
            func_L01_004450F0(obj, 9, -1);
        ((Move_3C0960)func_L19_003C2628)(obj, obj + 0x10,
                                         func_0038D160(pvars->target_pos.x - *(f32 *)(obj + 0x10), pvars->target_pos.y - *(f32 *)(obj + 0x14)), 0);
        break;
    case 15:
        if (func_L01_004561B8(obj) != 0) {
            if (D_001A73E8[0] == obj) {
                if (obj[0x43] != 0xF)
                    func_003C3A10(obj, 0xF, 0, 5);
            } else {
                pvars->timer = func_00382498(0xC, 0x32);
                if (obj[0x43] != 0)
                    func_003C3A10(obj, 0, func_00382468((*(u8 **)(*(u8 **)(obj + 0x24) + 0x48))[0x10]), 5);
            }
            *(f32 *)(obj + 0x48) = 1.0f;
        }
        if (pvars->timer <= 0 && obj[0x43] == 0)
            func_003C3A10(obj, 0xF, 0, 5);
        if (func_L01_0044E1B8(obj, 70.0f) != 0)
            func_L01_004450F0(obj, 6, 4);
        ((Move_3C0960)func_L19_003C2628)(obj, obj + 0x10,
                                         func_0038D160(pvars->target_pos.x - *(f32 *)(obj + 0x10), pvars->target_pos.y - *(f32 *)(obj + 0x14)), 0);
        break;
    case 16: {
        s32 n;
        if (pvars->health <= 0.0f) {
            pvars->f190 = pvars->f70 * 3.0f;
            pvars->f194 = pvars->f74 * 3.0f;
        }
        n = func_L01_00454370(obj, &pvars->f160);
        if (n & 1) {
            func_L01_004450F0(obj, 0x11, 7);
        } else if (n & 2) {
            if (obj[0x95] == 6)
                func_L01_004450F0(obj, 10, -1);
            else
                func_L01_004450F0(obj, 8, 5);
        }
        break;
    }
    case 17:
        if (func_L01_004561B8(obj) != 0)
            func_L19_003C2A20(obj);
        break;
    }
    func_L19_003C2930(obj);
    if (pvars->health <= 0.0f && obj[0x20] != 0x10 && obj[0x20] != 1 && obj[0x20] != 0x11) {
        func_L19_003C2A20(obj);
        func_L19_003C29D0((A *)obj);
    }
}
/* localdecomp:end func_L19_003C0960 */

/* localdecomp:start func_L19_003C1F18 */
typedef struct { f32 x, y, z, w; } V_3C1F18 __attribute__((aligned(16)));
typedef struct { u8 p0[0xBF4]; u8 *xBF4; u8 p1[0x25C0 - 0xBF8]; u8 *x25C0; u8 p2[0x2850 - 0x25C4]; s32 x2850; } H_3C1F18;
extern H_3C1F18 D_001A4BE0;
extern u8 D_001A71C4[];
extern u8 *D_L19_001DF71C;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *D_L19_001E8E58[];
extern void func_L19_003C2388(u8 *);
extern void func_L01_00451DF8(void *, float *, float, int, int);
extern s32 func_L01_00452F78(u8 *, s32, s32, s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_004443E8(s32, s32, s32);
extern void func_L01_00456BD0(void *, s32);
extern s32 func_L01_00456500(void *, s32);
extern int func_L01_00456B40(u8 *, u8 *, f32, f32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame hits, death and targeting for the class 0x1C13 enemy: handles damage, drops a target
   that is gone, and takes its assigned target or searches for one, losing it again if the first
   sight line to it is blocked. */
void func_L19_003C1F18(void *arg) {
    u8 *obj = arg;
    u8 *p = *(u8 **)(obj + 0x68);
    u8 *assigned;
    s32 assigned_index;
    s32 found;
    s32 had_target;
    s32 state; s32 anim_state; s16 s2;
    unsigned long st; /* 64-bit: its lbu differs as RTL from the state test's, so reorg keeps retail's beql */
    V_3C1F18 from;
    V_3C1F18 to;

    if (obj[0x20] == 0)
        func_L19_003C2388(obj);
    obj[0x62] = 0;
    func_L01_00451DF8(obj, (float *)(p + 0x240), 2.5f, 0, 1);
    if ((*(unsigned long *)(obj + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23) || *(s32 *)(obj + 0x98) != 0) {
        if (obj[0x20] != 2) {
            if (D_001A71C4[0] == 1) {
                *(f32 *)(p + 0x30) = 1.0f;
                *(s16 *)(p + 0x34) = 1;
            }
            if (func_L01_00452F78(obj, 0, 0, 0) != 0)
                func_L19_003C2A98(obj);
        }
    }
    obj[0xA8] = 0xFF;
    func_L01_00452860(obj, p + 0x30, 0);
    if (*(s16 *)(p + 0x19A) == 0xD) {
        func_L01_004450F0(obj, 0x11, 7);
        return;
    }
    switch ((u8)(s2 = obj[0x95])) {
    case 1:
        goto done95;
    case 7:
        break;
    default:
        if (p[0x3E] == 2 || p[0x5E] != 0 || p[0x60] != 0) {
            func_L01_004443E8((s32)obj, 0, 3);
            if (*(s32 *)(p + 0x444) != 0) {
                *(s8 *)(obj + 0x7F) = 0;
                *(u16 *)(obj + 0xB6) = (u16)((u16)(*(u16 *)(obj + 0xB6)) >> 1);
                *(u16 *)(obj + 0xB4) = (u16)((s32)((*(u16 *)(obj + 0xB4)) << 0x10) >> 0x11);
            }
            func_L19_003C29D0((A *)obj);
            return;
        }
    }
    switch ((u8)s2) {
    case 1:
    case 7:
        break;
    default:
        func_L01_00456BD0(obj, p[0x5F] ? 5 : 3);
    }
done95:
    {
    u8 *target = *(u8 **)(p + 0x230);
    if (target != 0) {
        s32 hero_like = 0;
        if (target == D_001A4BE0.x25C0 || target == D_001A4BE0.xBF4 || *(s16 *)(target + 0xAA) == 0x173B)
            hero_like = 1;
        if (!hero_like ? (target != D_001A4BE0.x25C0 && (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD)) : D_001A4BE0.x2850 <= 0) {
            state = obj[0x20];
            if ((u32)(state - 1) >= 4) {
                if ((u8)state != 0x10)
                    if ((u8)state != 0x11) {
                        if ((u8)state == 0xF)
                            return;
                        func_L01_004450F0(obj, 0xF, -1);
                    }
            }
        }
    }
    }
    st = obj[0x20];
    if (st == 0xF)
        return;
    found = 0;
    had_target = *(s16 *)(p + 0x234) == 1;
    assigned_index = *(s32 *)(p + 0x410);
    if (assigned_index >= 0) {
        assigned = D_L19_001DF71C + (assigned_index << 8);
        if (assigned != 0) {
            if ((*(s32 *)(p + 0x428) >= 0 && func_L01_00456500(assigned + 0x10, *(s32 *)(p + 0x428)) != 0) ||
                (*(s32 *)(p + 0x428) < 0 && func_L01_00456B40(assigned, obj + 0x10, *(f32 *)(p + 0x42C), 3.0f) != 0)) {
                *(u8 **)(p + 0x230) = assigned;
                *(s16 *)(p + 0x234) = 1;
                found = 1;
                *(u128_t *)(p + 0x220) = *(u128_t *)(assigned + 0x10);
            }
        }
    }
    if (!found) {
        anim_state = obj[0x95];
        if (anim_state == 4 || anim_state == 2)
            func_L01_00456C98(obj, *(s32 *)(p + 0x420), 0, 0, 0, 0, p[0x5F] ? 3 : 1, 0, 0, 0, *(f32 *)(p + 0x424), 3.0f, 1.0f);
        else
            func_L01_00456C98(obj, *(s32 *)(p + 0x428), 0, 0, 0, 0, p[0x5F] ? 3 : 1, 0, 0, 0, *(f32 *)(p + 0x42C), 3.0f, 1.0f);
    }
    if (had_target)
        return;
    if (*(s16 *)(p + 0x234) != 1)
        return;
    from = *(V_3C1F18 *)(obj + 0x10);
    from.z = from.z + 0.5f;
    to = *(V_3C1F18 *)(p + 0x220);
    to.z = to.z + 0.5f;
    if (func_003D3CB0(&from, &to, 0, obj, 0) != 0 && D_L19_001E8E58[0] != *(u8 **)(p + 0x230))
        *(s16 *)(p + 0x234) = 0;
}
/* localdecomp:end func_L19_003C1F18 */

/* localdecomp:start func_L19_003C2388 */
extern s32 func_00437E78(s32);
extern void func_00439570(void *, s32, s32);
extern f32 D_001DE838_sda;
__asm__(".extern D_001DE838_sda, 4");
extern f32 D_001DE83C_sda;
__asm__(".extern D_001DE83C_sda, 4");

/* Initializes a class 0x1C13 enemy: movement and reaction values, default health of 1, saved
   start and home positions, and a starting state chosen from the flags in its pvars. */
void func_L19_003C2388(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 a, b;

    pvars[0x58] = 10;
    pvars[0x5A] = 2;
    *(f32 *)(pvars + 0x40) = 0.3f;
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x3F] = 1;
    pvars[0x60] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(u16 *)(pvars + 0x34) = 1;
    }
    b = D_001DE83C_sda;
    a = D_001DE838_sda;
    pvars[0x170] = 16;
    *(f32 *)(pvars + 0x70) = a;
    *(f32 *)(pvars + 0x74) = a;
    *(f32 *)(pvars + 0xA4) = b;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 1.553343f;
    *(f32 *)(pvars + 0xA0) = 0.17453292f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    *(f32 *)(pvars + 0x190) = a;
    *(f32 *)(pvars + 0x194) = a;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (func_00437E78(3)) {
        pvars[0x176] = 17;
        pvars[0x1D3] = 14;
        pvars[0x1D2] = 7;
    } else {
        pvars[0x176] = 18;
        pvars[0x1D3] = 16;
        pvars[0x1D2] = 7;
    }
    pvars[0x171] = 16;
    pvars[0x1CC] = 8;
    pvars[0x1CD] = 17;
    pvars[0x1DB] = 22;
    *(f32 *)(pvars + 0x1B8) = 0.1f;
    *(f32 *)(pvars + 0x1BC) = 1.0f;
    *(f32 *)(pvars + 0x17C) = 0.3f;
    *(f32 *)(pvars + 0x180) = 0.025000002f;
    *(f32 *)(pvars + 0x184) = 0.006f;
    *(f32 *)(pvars + 0x188) = 0.010000001f;
    *(f32 *)(pvars + 0x18C) = 0.00080000004f;
    pvars[0x1A9] = 1;
    pvars[0x1DA] = 0;
    pvars[0x1D8] = 0;
    *(f32 *)(pvars + 0x1A0) = *(f32 *)(moby + 0x18) - 10.0f;
    *(s16 *)(pvars + 0x414) = 0;
    *(s16 *)(pvars + 0x416) = 0;
    *(s32 *)(pvars + 0x418) = 0;
    *(s32 *)(pvars + 0x41C) = 0;
    *(s32 *)(pvars + 0x448) = 0;
    *(s32 *)(pvars + 0x44C) = 0;
    *(s32 *)(pvars + 0x438) = 0;
    *(u128_t *)(pvars + 0x460) = *(u128_t *)(moby + 0x10);
    *(u128_t *)(pvars + 0x470) = *(u128_t *)(moby + 0x10);
    if (!func_00437E78(3)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    if (*(s32 *)(pvars + 0x440)) {
        func_00439570(moby, 2, 2);
    } else if (*(s32 *)(pvars + 0x444)) {
        func_00439570(moby, 1, 1);
    } else if (*(s32 *)(pvars + 0x434)) {
        func_00439570(moby, 7, 4);
    } else {
        func_00439570(moby, 6, 4);
    }
}
/* localdecomp:end func_L19_003C2388 */

/* localdecomp:start func_L19_003C2628 */
typedef struct { f32 x, y, z, w; } V_3C2628 __attribute__((aligned(16)));
__asm__(".extern D_L19_001DE800, 4");
__asm__(".extern D_L19_001DE840, 4");
__asm__(".extern D_L19_001DE808, 8");
__asm__(".extern D_L19_001DE820, 8");
extern s32 D_L19_001DE800;
extern f32 D_L19_001DE840;
extern f32 D_L19_001DE808[2];
extern f32 D_L19_001DE820[2];
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045AA10(void *, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045AA30(void *, void *);

/* Moves the enemy in a walker mode: 0 turns in place to heading, 1 and 2 step toward goal, 3
   flies with gravity. Changing mode reloads the walker's speed values. */
void func_L19_003C2628(void *walker_moby, void *goal, int mode, float heading) {
    u8 *obj = walker_moby;
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3C2628 move;
    f32 speed_scale;

    if (mode != *(s32 *)(pvars + 0x418)) {
        if (mode == 2)
            *(f32 *)(obj + 0x48) = D_L19_001DE840;
        if (D_L19_001DE800 != 0)
            *(f32 *)(obj + 0x48) = 0.1f;
        speed_scale = *(f32 *)(obj + 0x48);
        func_L01_0045BD78(obj, D_L19_001DE820[mode] * speed_scale, D_L19_001DE808[mode] * speed_scale, speed_scale * 0.0050265486f, speed_scale * 0.12566371f);
        if (mode == 3)
            *(s32 *)(pvars + 0xA8) = 0x514;
        else
            *(s32 *)(pvars + 0xA8) = 0;
    }
    *(s32 *)(pvars + 0x418) = mode;
    switch (mode) {
    case 0:
        func_L01_0045AA10(obj, heading);
        func_L01_0045BD10(obj, heading);
        break;
    case 1:
    case 2:
        func_L01_0045A748(obj, goal);
        break;
    case 3:
        move = *(V_3C2628 *)(pvars + 0x110);
        move.z = *(f32 *)(pvars + 0x448);
        *(f32 *)(pvars + 0x448) = *(f32 *)(pvars + 0x448) - (*(f32 *)(pvars + 0x9C) + *(f32 *)(pvars + 0x9C));
        func_L01_0045AA30(obj, &move);
        break;
    }
}
/* localdecomp:end func_L19_003C2628 */

/* localdecomp:start func_L19_003C27A8 */
typedef struct { f32 x, y, z, w; } V_3C27A8 __attribute__((aligned(16)));
extern u8 D_001A71C4[];
extern u8 *D_001A73E8[];
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern f32 func_L01_004395E0(u8 *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_L01_00446780(u8 *, void *, f32, s32, s32, s32, s32, f32, f32);

/* Applies the melee hit: once the animation has reached the strike frame, damages what lies
   around the midpoint of a pair of joints chosen by pvar +0x41C. */
void func_L19_003C27A8(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    V_3C27A8 joint_a;
    V_3C27A8 joint_b;
    V_3C27A8 middle;
    f32 f;
    f32 damage;
    u8 striking = 0;

    if (*(s32 *)(pvars + 0x41C) == 2) {
        func_003C2F58(obj, 1, (u8 *)&joint_a);
        func_003C2F58(obj, 2, (u8 *)&joint_b);
        f = func_L01_004395E0(obj);
        striking = 20.0f <= f;
    } else if (*(s32 *)(pvars + 0x41C) == 1) {
        func_003C2F58(obj, 3, (u8 *)&joint_a);
        func_003C2F58(obj, 4, (u8 *)&joint_b);
        f = func_L01_004395E0(obj);
        striking = 9.0f <= f;
    }
    if (*(s32 *)(pvars + 0x45C) == 0 && D_001A73E8[0] == obj)
        *(s32 *)(pvars + 0x45C) = 1;
    if (striking != 0) {
        vec_sub_ab(&middle, &joint_b, &joint_a);
        func_0038CE20(&middle, &middle, 0.5f);
        f = func_0038CEA8(&middle);
        vec_add_ab(&middle, &middle, &joint_a);
        damage = (f32)pvars[0x44];
        if (D_001A71C4[0] == 1)
            damage = 1.0f;
        func_L01_00446780(obj, &middle, f, 1, 0, 1, 0, damage, 1.0f);
    }
}
/* localdecomp:end func_L19_003C27A8 */

/* localdecomp:start func_L19_003C2930 */
s32 func_0038CAD0(s32);
void func_0038CB00(s32);
f32 func_L01_0040E548(void *, void *);
void func_L01_004472C0(void *);
extern u8 D_L19_001E2100[];

/* End-of-frame bookkeeping: probes the ground when near the point D_L19_001E2100 (probably the
   camera), counts the state's age and ticks three timers. */
void func_L19_003C2930(void *moby) {
    s32 pvars;
    u16 age;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    if (((*(u8 *)((u8 *)moby + 0x31)) != 0) && (func_L01_0040E548(D_L19_001E2100, moby + 0x10) < 1024.0f)) {
        func_L01_004472C0(moby);
        *(s8 *)((u8 *)moby + 0x6F) = 0x1E;
    }
    age = *(u16 *)((u8 *)moby + 0x96);
    if (age <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (age + 1);
    }
    func_0038CB00(pvars + 0x414);
    func_0038CB00(pvars + 0x416);
    func_0038CAD0(pvars + 0x458);
}
/* localdecomp:end func_L19_003C2930 */

/* localdecomp:start func_L19_003C29D0 */
extern void func_L01_004450F0(void *, int, int);
extern void func_003C2880(void *);
/* Ends a dead enemy: one flagged to respawn goes back to its home position in state 1, any other
   is removed. */
void func_L19_003C29D0(A *moby) {
    B *pvars = moby->b;
    if (pvars->f444 != 0) {
        moby->v = pvars->v;
        func_L01_004450F0(moby, 1, 1);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L19_003C29D0 */

/* localdecomp:start func_L19_003C2A20 */
void func_L01_004443E8(s32, s32, s32);
void func_L01_00315900(void *, s32, void *);
extern u8 D_L19_003C29D0[];

/* Kills the enemy and adds it to the death list. A respawning one first has the halfwords at
   +0xB4 and +0xB6 (probably its reward) halved. */
void func_L19_003C2A20(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    func_L01_004443E8((s32) moby, 0, 3);
    if ((*(s32 *)((u8 *)pvars + 0x444)) != 0) {
        *(s8 *)((u8 *)moby + 0x7F) = 0;
        *(u16 *)((u8 *)moby + 0xB6) = (u16) ((u16) (*(u16 *)((u8 *)moby + 0xB6)) >> 1);
        *(u16 *)((u8 *)moby + 0xB4) = (u16) ((s32) ((*(u16 *)((u8 *)moby + 0xB4)) << 0x10) >> 0x11);
    }
    func_L01_00315900(moby, 0, D_L19_003C29D0);
}
/* localdecomp:end func_L19_003C2A20 */

/* localdecomp:start func_L19_003C2A98 */
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
__asm__(".extern D_L19_001DF71C, 16");
extern s32 D_L19_001DF758;
extern void func_L01_004450F0(void *a0, s32 a1, s32 a2);

/* Wakes the other class 0x1C13 enemies in the moby's group. */
void func_L19_003C2A98(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    member = D_L19_0021C260[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L19_001DF758 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L19_0021C260[moby[0x21]])) {
        other = D_L19_001DF71C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == 0x1C13) {
            if (other[0x20] == 2) {
                func_L01_004450F0(other, 3, other[0x95]);
            } else if (other[0x95] == 4) {
                if (other[0x20] != 0x10 && other[0x20] != 1 && other[0x20] != 0x11) {
                    func_L01_004450F0(other, 8, 5);
                }
            }
        }
        member++;
    }
}
/* localdecomp:end func_L19_003C2A98 */

/* localdecomp:start func_L19_003C2BC0 */
/* Returns 1 for a class 0x1C13 enemy in animation state 1, that is, one still waiting to be
   launched. */
s32 func_L19_003C2BC0(void *moby) {
    s32 waiting;

    waiting = 0;
    if ((moby != 0) && ((*(s16 *)((u8 *)moby + 0xAA)) == 0x1C13)) {
        waiting = (*(u8 *)((u8 *)moby + 0x95)) == 1;
    }
    return waiting;
}
/* localdecomp:end func_L19_003C2BC0 */

/* localdecomp:start func_L19_003C2BF0 */
extern f32 func_0038D160(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);

/* Launches a waiting enemy from a position with a velocity: resets its health and hit flags,
   restores its scale and collision, and sets state 5. */
void func_L19_003C2BF0(u8 *moby, u128_t *position, f32 *velocity) {
    u8 *pvars;
    u8 *pclass;
    u16 flags;
    f32 scale;

    qzero(moby + 0xF0);
    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)(moby + 0x10) = *position;
    *(u128_t *)(pvars + 0x110) = *(u128_t *)velocity;
    *(f32 *)(moby + 0xF8) = func_0038D160(velocity[0], velocity[1]);
    *(s32 *)(pvars + 0x118) = 0;
    *(f32 *)(pvars + 0x448) = velocity[2];
    pvars[0x60] = 0;
    *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
    *(s16 *)(pvars + 0x198) = 0;
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    *(s32 *)(pvars + 0x68) = 0;
    pvars[0x3E] = 3;
    pclass = *(u8 **)(moby + 0x24);
    scale = *(f32 *)(pclass + 0x24);
    flags = *(u16 *)(moby + 0x34) & 0xFFBE;
    *(u16 *)(moby + 0x34) = flags;
    *(f32 *)(moby + 0x2C) = scale;
    *(u16 *)(moby + 0x34) = flags | (*(u16 *)(pclass + 0x44) & 0x1000);
    *(s32 *)(moby + 0x98) = *(s32 *)(pclass + 0x10);
    func_L01_004450F0(moby, 5, 3);
}
/* localdecomp:end func_L19_003C2BF0 */

/* localdecomp:start func_L19_003C2CC8 */
typedef struct { f32 x, y, z, w; } V_3C2CC8 __attribute__((aligned(16)));
typedef struct { u8 pad[0xD0]; u8 fD0; u8 padD1[0xB]; void *fDC; u8 padE0[0x20]; } M_3C2CC8;

__asm__(".extern D_L19_001DE880, 4");
__asm__(".extern D_L19_001DE884, 4");
__asm__(".extern D_L19_001DE888, 4");
__asm__(".extern D_L19_001DE88C, 4");
__asm__(".extern D_L19_001DE890, 4");
__asm__(".extern D_L19_001DE894, 4");
__asm__(".extern D_L19_001DE898, 4");
__asm__(".extern D_L19_001DE89C, 4");
__asm__(".extern D_L19_001DE8A0, 4");
__asm__(".extern D_L19_001DE8A4, 4");
__asm__(".extern D_L19_001DF240_003C2CC8, 4");
extern s32 D_L19_001DE880;
extern s32 D_L19_001DE884;
extern f32 D_L19_001DE888;
extern s32 D_L19_001DE88C;
extern f32 D_L19_001DE890;
extern f32 D_L19_001DE894;
extern f32 D_L19_001DE898;
extern f32 D_L19_001DE89C;
extern f32 D_L19_001DE8A0;
extern f32 D_L19_001DE8A4;
extern s32 D_L19_001DF240_003C2CC8;
extern s32 D_L19_001DF240;
extern u8 D_001A4C60[];
extern u8 D_001A30B0[];

extern s32 func_L01_0044C108(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00404808(void (*)(u8 *), u8 *);
extern void func_L19_003C3B60(u8 *);
extern void *func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C4A40(void *, void *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L19_003C3788(u8 *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L19_003C3998(u8 *);
extern void func_L19_003C3898(void *);
extern void func_003A4F28(s32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D750(void *, s32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L19_003C3A78(u8 *);
extern void func_L19_003C2BF0(u8 *, u128_t *, f32 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C6FB0(void *, s32 *, s32 *, s32 *);
extern void func_L01_00448248(void *, s32, s32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_L01_003303B8(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

/* Update of the launcher that fires enemies: waits to be activated, turns to its next aim point,
   fires a waiting group member with smoke, and when its health is gone smokes, changes color and
   explodes. */
void func_L19_003C2CC8(u8 *obj) {
    u8 *pvars;
    u8 *hit;
    u8 *enemy;
    s32 z, y, x;
    V_3C2CC8 velocity;
    V_3C2CC8 va0;
    V_3C2CC8 vb0;
    V_3C2CC8 vc0;
    s32 i;
    s32 color;
    f32 angle;
    f32 size;
    f32 q;
    f32 q2;

    if (func_L01_0044C108(obj + 0x10) != 0) {
        if (obj[0x20] == 0 && func_0038CF38(obj + 0x10, D_001A4C60) < 9.0f) {
            func_003C2880(obj);
            return;
        }
        pvars = *(u8 **)(obj + 0x68);
        if (D_L19_001DE880 != 0)
            func_L01_00404808(func_L19_003C3B60, obj);
        hit = func_L01_00447490(obj, 0x1170000, 0);
        if (hit != 0) {
            if (D_L19_001DF240_003C2CC8 >= *(s32 *)(pvars + 0xA4)) {
                func_003A52A0(2, 0, obj);
                *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - *(f32 *)(hit + 0x2C);
                if (*(f32 *)(pvars + 0x30) <= 0.0f)
                    func_L01_004450F0(obj, 5, -1);
                pvars[0x77] = 0xFF;
                func_003C4A40(obj, pvars + 0x70);
                *(s32 *)(pvars + 0xA4) = D_L19_001DF240 + D_L19_001DE884;
            }
            obj[0xA8] = 0xFF;
        }
        if (obj[0x20] != 5)
            func_L01_0044ABD0(obj, pvars + 0x70);
        if (obj[0x20] == 0)
            func_L19_003C3788(obj);
        switch (obj[0x20]) {
        case 1:
            if ((D_L19_001DF240 & 0x1F) == (((s32)obj >> 8) & 0x1F)) {
                if ((*(s32 *)(pvars + 0x88) == -1 || func_00382380(D_001A4C60, *(s32 *)(pvars + 0x88), 0)) &&
                    (*(s32 *)(pvars + 0x8C) == -1 || func_L01_00445AD0(*(s32 *)(pvars + 0x8C), -1, 0) == 0))
                    func_L01_004450F0(obj, 2, -1);
            }
            break;
        case 2:
            if (func_L01_004561B8(obj) != 0) {
                if (*(s32 *)(pvars + 0x90) < 10)
                    *(s32 *)(pvars + 0x94) = (s32)((f32)*(s32 *)(pvars + 0x90) * 50.0f);
                else
                    *(s32 *)(pvars + 0x94) = (*(s32 *)(pvars + 0x90) * 5 + 2) / 6;
            }
            func_0038CAD0((s32)(pvars + 0x94));
            if (*(s32 *)(pvars + 0x98) != 0 && *(s32 *)(pvars + 0x94) <= 0 &&
                (D_L19_001DF240 & 0xF) == (((s32)obj >> 8) & 0xF) && func_L19_003C3998(obj) > 0)
                func_L01_004450F0(obj, 3, -1);
            break;
        case 3:
            if (func_L01_004561B8(obj) != 0) {
                if (*(s32 *)(pvars + 0xA0) == -1 ||
                    ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fDC != obj ||
                    ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 == 0)
                    *(s32 *)(pvars + 0xA0) = func_003A52A0(1, 4, obj);
                func_L19_003C3898(obj);
            }
            func_L01_00448890(pvars + 0xB0, *(f32 *)(pvars + 0xAC), pvars + 0xA8, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
            func_0038D750(pvars + 0xD0, 2, *(f32 *)(pvars + 0xB0));
            func_L01_00448890(pvars + 0xBC, *(f32 *)(pvars + 0xB8), pvars + 0xB4, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
            func_0038D750(pvars + 0x110, 1, 1.5707964f - *(f32 *)(pvars + 0xBC));
            if (*(u16 *)(obj + 0x96) >= 0x3D && __builtin_fabsf(*(f32 *)(pvars + 0xB4)) < 0.00034906587f &&
                __builtin_fabsf(*(f32 *)(pvars + 0xA8)) < 0.00034906587f) {
                if (*(s32 *)(pvars + 0xA0) != -1 &&
                    ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fDC == obj &&
                    ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 != 0)
                    func_003A4F28(*(s32 *)(pvars + 0xA0));
                *(s32 *)(pvars + 0xA0) = -1;
                func_L01_004450F0(obj, 4, -1);
            }
            break;
        case 4:
            if (func_L01_004561B8(obj) != 0) {
                if (obj[0x43] != 1)
                    func_003C3A10(obj, 1, 0, 0);
                *(s32 *)(pvars + 0x98) = *(s32 *)(pvars + 0x98) - 1;
            }
            if (func_L01_0044E1B8(obj, 8.0f) != 0) {
                func_00382760(&velocity, D_L19_001DE888, func_0038DAB8(*(f32 *)(obj + 0xF8), *(f32 *)(pvars + 0xB0)), *(f32 *)(pvars + 0xBC));
                func_003C2F58(obj, 2, (u8 *)&va0);
                enemy = func_L19_003C3A78(obj);
                if (enemy != 0) {
                    func_L19_003C2BF0(enemy, (u128_t *)&va0, (f32 *)&velocity);
                    func_003A52A0(0, 0, obj);
                    for (i = 0; i < D_L19_001DE88C; i++) {
                        func_0038CE20(&vb0, &velocity, func_003824E0(D_L19_001DE8A0, D_L19_001DE8A4));
                        angle = func_00382538();
                        func_00382760(&vc0, D_L19_001DE89C, angle, func_00382538());
                        vec_add_ab(&vb0, &vb0, &vc0);
                        size = func_003824E0(D_L19_001DE890, D_L19_001DE894);
                        qzero(&vc0);
                        vb0.w = size;
                        vc0.w = size + D_L19_001DE898;
                        color = func_0038DBD8(0x60202020, 0x60707070, func_003824E0(0.0f, 1.0f));
                        func_L01_00463378(&va0, &vb0, &vc0, color, 0x30707070, 4, ((func_00382468(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
                    }
                }
            }
            if ((obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
                if (obj[0x42] != 0)
                    func_003C3A10(obj, 0, 0, 0);
                func_L01_004450F0(obj, 2, -1);
            }
            break;
        case 5:
            if (*(s32 *)(pvars + 0xA0) != -1 &&
                ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fDC == obj &&
                ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 != 0)
                func_003A4F28(*(s32 *)(pvars + 0xA0));
            *(s32 *)(pvars + 0xA0) = -1;
            if (-0.2617994f < *(f32 *)(pvars + 0xBC)) {
                func_L01_00448890(pvars + 0xBC, -1.5707964f, pvars + 0xB4, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
                func_0038D750(pvars + 0x110, 1, 1.5707964f - *(f32 *)(pvars + 0xBC));
            }
            if (*(u16 *)(obj + 0x96) < 0x320) {
                V_3C2CC8 *pv = &velocity;
                qzero(&velocity);
                velocity.z = func_003824E0(0.020000001f, 0.030000001f);
                qzero(&va0);
                velocity.w = 0.1f;
                va0.w = 0.2f;
                q = func_00382538();
                q2 = func_003824E0(-0.15f, 0.15f);
                vb0.x = func_0038D098(q) * q2;
                vb0.y = func_0038D0B0(q) * q2;
                vb0.z = 0.5f;
                vec_add_ba(&vb0, &vb0, obj + 0x10);
                func_L01_00463378(&vb0, pv, &va0, 0x75000000, 0x60404040,
                                  (func_00382498(5, 10) * 5 + 2) / 6, (func_00382498(0x3C, 0x64) * 5 + 2) / 6,
                                  (func_00382498(0x14, 0x28) * 5 + 2) / 6, -1);
            }
            func_003C6FB0(obj, &x, &y, &z);
            func_L01_00448248(&x, 0, 2);
            func_L01_00448248(&z, 0, 2);
            func_L01_00448248(&y, 0, 2);
            func_L01_0043B9E8(obj, x, y, z);
            if (*(f32 *)(pvars + 0x30) < -1.0f)
                func_L01_004450F0(obj, 6, -1);
            break;
        case 6:
            qzero(&velocity);
            if (*(s32 *)(pvars + 0xA0) != -1 &&
                ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fDC == obj &&
                ((M_3C2CC8 *)(D_001A30B0 + (*(s32 *)(pvars + 0xA0) << 7)))->fD0 != 0)
                func_003A4F28(*(s32 *)(pvars + 0xA0));
            *(s32 *)(pvars + 0xA0) = -1;
            func_003A52A0(3, 0, obj);
            func_L01_003303B8(obj + 0x10, 1.0f, 0, 8, 8, 8, 8, 10, 2, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(obj, 0xFFFD, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            func_L01_004443E8((s32)obj, 0, 3);
            func_003C2880(obj);
            return;
        }
        if (*(u16 *)(obj + 0x96) < 0xFFFF)
            *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    }
}
/* localdecomp:end func_L19_003C2CC8 */

/* localdecomp:start func_L19_003C3788 */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L19_003C3898(void *);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_0038D750(void *, s32, f32);

/* Initializes the launcher: default health of 10, picks the first aim point, hooks its two
   turning joints and sets state 1. */
void func_L19_003C3788(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    f32 yaw;
    f32 pitch;

    pvars[0x58] = 10;
    pvars[0x5A] = 4;
    *(f32 *)(pvars + 0x40) = 0.5f;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x63] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 10;
        *(f32 *)(pvars + 0x30) = 10.0f;
    }
    *(s32 *)(pvars + 0x9C) = 0;
    *(s32 *)(pvars + 0xA8) = 0;
    *(s32 *)(pvars + 0xB4) = 0;
    *(s32 *)(pvars + 0xAC) = 0;
    *(s32 *)(pvars + 0xA0) = -1;
    func_L19_003C3898(obj);
    func_L01_0043A430(obj, 0, pvars + 0xC0);
    func_L01_0043A430(obj, 1, pvars + 0x100);
    yaw = *(f32 *)(pvars + 0xAC);
    pitch = *(f32 *)(pvars + 0xB8);
    *(f32 *)(pvars + 0xB0) = yaw;
    *(f32 *)(pvars + 0xBC) = pitch;
    func_0038D750(pvars + 0xD0, 2, yaw);
    func_0038D750(pvars + 0x110, 1, 1.5707964f - *(f32 *)(pvars + 0xBC));
    func_L01_004450F0(obj, 1, -1);
}
/* localdecomp:end func_L19_003C3788 */

/* localdecomp:start func_L19_003C3898 */
typedef struct { f32 x, y, z, w; } V_3C3898 __attribute__((aligned(16)));
typedef struct { u8 pad[0x12]; s16 h12; u8 pad2[0xC]; s32 *x20; u8 pad3[0xC]; } E_3C3898;
typedef struct { u8 pad[0x20]; E_3C3898 e[1]; } T_3C3898;
typedef struct { u8 pad[0x30]; V_3C3898 v; u8 pad2[0x40]; } P_3C3898;
typedef struct { u8 pad[0x84]; s32 x84; u8 pad2[0x14]; s32 x9C; u8 pad3[0xC]; f32 xAC; u8 pad4[8]; f32 xB8; } Q_3C3898;
extern T_3C3898 *D_L19_001DF34C;
extern P_3C3898 *D_L19_001DF800;
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_003824E0(f32, f32);

/* Takes the next point of the launcher's path as its aim: sets the yaw toward it relative to the
   moby and a random pitch between 30 and 60 degrees. */
void func_L19_003C3898(void *launcher) {
    u8 *obj = launcher;
    Q_3C3898 *pvars = *(Q_3C3898 **)(obj + 0x68);
    E_3C3898 *path = &D_L19_001DF34C->e[pvars->x84];
    V_3C3898 point;
    f32 yaw;

    if (path->h12 == 1) {
        pvars->x9C = 0;
        point = D_L19_001DF800[path->x20[0]].v;
    } else {
        P_3C3898 *points = D_L19_001DF800;
        s32 next = (pvars->x9C + 1) % path->h12;

        pvars->x9C = next;
        point = points[path->x20[next]].v;
    }
    yaw = func_0038D160(point.x - *(f32 *)(obj + 0x10), point.y - *(f32 *)(obj + 0x14));
    pvars->xAC = func_0038DB48(yaw - *(f32 *)(obj + 0xF8));
    pvars->xB8 = func_003824E0(0.5235988f, 1.0471976f);
}
/* localdecomp:end func_L19_003C3898 */

/* localdecomp:start func_L19_003C3998 */
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
__asm__(".extern D_L19_001DF71C, 16");
extern s32 D_L19_001DF758;
extern s32 func_L19_003C2BC0(void *a);

/* Counts the enemies in the launcher's group (pvar +0x80) that are still waiting to be launched. */
s32 func_L19_003C3998(u8 *launcher) {
    u8 *pvars = *(u8 **)(launcher + 0x68);
    s32 count;
    u16 *member;
    u8 *enemy;
    if (*(s32 *)(pvars + 0x80) < 0)
        return 0;
    count = 0;
    member = D_L19_0021C260[*(s32 *)(pvars + 0x80)];
    while ((*(s32 *)(pvars + 0x80) & 0xFF) != 0xFF && D_L19_001DF758 >= *(s32 *)(pvars + 0x80) && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L19_0021C260[*(s32 *)(pvars + 0x80)])) {
        enemy = D_L19_001DF71C + ((*member & 0x7FFF) << 8);
        if (enemy == 0)
            break;
        member++;
        if (func_L19_003C2BC0(enemy))
            count++;
    }
    return count;
}
/* localdecomp:end func_L19_003C3998 */

/* localdecomp:start func_L19_003C3A78 */
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
__asm__(".extern D_L19_001DF71C, 16");
extern s32 D_L19_001DF758;
extern s32 func_L19_003C2BC0(void *e);

/* Returns the first enemy in the launcher's group that is still waiting to be launched, or 0. */
u8 *func_L19_003C3A78(u8 *launcher) {
    u16 *member;
    u8 *enemy;
    u8 *pvars = *(u8 **)(launcher + 0x68);
    if (*(s32 *)(pvars + 0x80) < 0)
        return 0;
    member = D_L19_0021C260[*(s32 *)(pvars + 0x80)];
    while ((*(s32 *)(pvars + 0x80) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x80) <= D_L19_001DF758 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L19_0021C260[*(s32 *)(pvars + 0x80)])) {
        enemy = D_L19_001DF71C + ((*member & 0x7FFF) << 8);
        if (enemy == 0)
            return 0;
        if (func_L19_003C2BC0(enemy) != 0)
            return enemy;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L19_003C3A78 */

/* localdecomp:start func_L19_003C3B60 */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);

/* Debug-style draw callback for the launcher: colored beams for the wanted and current yaw and
   pitch, and one to the aim point. */
void func_L19_003C3B60(u8 *moby) {
    V_3C3898 origin;
    V_3C3898 end;
    u8 *pvars = *(u8 **)(moby + 0x68);
    E_3C3898 *path;

    func_003C2F58(moby, 0, (u8 *)&origin);
    end.x = func_0038D098(func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC))) * 10.0f;
    end.y = func_0038D0B0(func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC))) * 10.0f;
    end.z = 0.0f;
    vec_add_ba(&end, &end, &origin);
    func_L01_0040A8C0(&origin, &end, 0x16, 1, 0.025f, 1.0f, 0.0f, 0x60000080, 0x60000080, 0x60000080, 0x60000080);
    end.x = func_0038D098(func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xB0))) * 5.0f;
    end.y = func_0038D0B0(func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xB0))) * 5.0f;
    end.z = 0.0f;
    vec_add_ba(&end, &end, &origin);
    func_L01_0040A8C0(&origin, &end, 0x16, 1, 0.1f, 1.0f, 0.0f, 0x40000040, 0x40000040, 0x40000040, 0x40000040);
    func_00382760(&end, 10.0f, func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC)), *(f32 *)(pvars + 0xB8));
    vec_add_ab(&end, &end, &origin);
    func_L01_0040A8C0(&origin, &end, 0x16, 1, 0.025f, 1.0f, 0.0f, 0x60008000, 0x60008000, 0x60008000, 0x60008000);
    func_00382760(&end, 5.0f, func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xAC)), *(f32 *)(pvars + 0xBC));
    vec_add_ab(&end, &end, &origin);
    func_L01_0040A8C0(&origin, &end, 0x16, 1, 0.1f, 1.0f, 0.0f, 0x40004000, 0x40004000, 0x40004000, 0x40004000);
    path = (E_3C3898 *)((u8 *)D_L19_001DF34C->e + *(s32 *)(pvars + 0x84) * 0x30);
    end = D_L19_001DF800[path->x20[*(s32 *)(pvars + 0x9C)]].v;
    func_L01_0040A8C0(&origin, &end, 0x16, 1, 0.05f, 1.0f, 0.0f, 0x60808080, 0x60808080, 0x60808080, 0x60808080);
}
/* localdecomp:end func_L19_003C3B60 */
