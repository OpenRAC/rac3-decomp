#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054D078 */
#include "vu0.h"

typedef struct M_0054D078 M_0054D078;
typedef struct { u8 pad0[0x46]; u8 f46; } T_0054D078;
typedef struct { u8 pad0[0x2544]; s32 f2544; } W_0054D078;
typedef struct {
    u128_t vel;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u128_t f20;
    s32 f30;
    s32 f34;
    s32 f38;
    M_0054D078 *f3C;
    W_0054D078 *f40;
} S_0054D078;
struct M_0054D078 {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[3];
    T_0054D078 *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    S_0054D078 *f68;
    u8 pad6C[0xB8 - 0x6C];
    s32 fB8;
    u8 padBC[0xF0 - 0xBC];
    f32 fF0;
    f32 fF4;
};
typedef struct { s32 a; s32 b; s32 pad[2]; } F_0054D078;
typedef struct {
    u128_t q0;
    u128_t q1;
    u128_t q2;
    M_0054D078 *hit;
    F_0054D078 *filter;
    s32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 pad50[2];
    s32 f58;
    s32 pad5C;
} C_0054D078;
typedef struct { u128_t q0; u128_t q1; u128_t q2; } D_0054D078;
typedef struct { u8 pad0[0x28]; M_0054D078 *f28; } P_0054D078;

extern f32 D_L39_0024B088;
__asm__(".extern D_L39_0024B088, 4");
extern f32 D_L39_0024B08C;
__asm__(".extern D_L39_0024B08C, 4");
extern D_0054D078 D_L39_0025F760;
extern void func_L39_005BC330(void *, void *, s32);
extern void func_L19_003B1A70(s32, void *, s32);
extern void func_L39_005FF060(void *, void *, void *, f32);
extern s32 func_L39_005FF270(C_0054D078 *, s32);
extern s32 func_00382348(void *);
extern void func_L39_005FF198(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern M_0054D078 *func_L39_0051FC18(void *, void *, s32, void *);
extern s32 func_L39_00577818(void);
extern P_0054D078 *func_L39_0066E338(s32);
extern void func_L01_004C8668(s32);
extern void func_003C2880(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004471A8(void *, f32);

/* Per-frame update of a lobbed canister: moves it under gravity and tests for collisions; in
   state 2 it spawns the class 0x1091 moby where it landed and removes itself. */
void func_L39_0054D078(M_0054D078 *canister) {
    S_0054D078 *pvars = canister->f68;
    vu0_v4 start;
    F_0054D078 filter;
    vu0_v4 up;
    C_0054D078 sweep;
    vu0_v4 splash_from;
    vu0_v4 normal;
    vu0_v4 height_offset;
    s32 r;
    void *damage_record;
    M_0054D078 *deployed;

    switch (canister->state) {
    case 0:
        canister->state = 1;
    case 1:
        *(u128_t *)&start = canister->pos;
        func_L39_005BC330(&start, &up, 1);
        vec_add_ba(&canister->pos, &canister->pos, pvars);
        func_L19_003B1A70(pvars->f34, pvars, 0);
        func_L39_005FF060(pvars->f40, &canister->pos, pvars, 0.008f);
        filter.b = 0x107F;
        sweep.q0 = *(u128_t *)&start;
        sweep.q1 = canister->pos;
        filter.a = 0;
        sweep.q2 = pvars->vel;
        sweep.f40 = D_L39_0024B088;
        sweep.f44 = D_L39_0024B08C;
        sweep.hit = canister;
        sweep.filter = &filter;
        sweep.f38 = 2;
        sweep.f3C = 0.25f;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f58 = 0;
        r = func_L39_005FF270(&sweep, pvars->f40->f2544);
        if (sweep.hit != 0 && sweep.hit == pvars->f3C) {
            sweep.q0 = *(u128_t *)&start;
            sweep.q1 = canister->pos;
            sweep.q2 = pvars->vel;
            sweep.filter = &filter;
            sweep.f38 = 2;
            sweep.f3C = 0.25f;
            sweep.f40 = D_L39_0024B088;
            sweep.f44 = D_L39_0024B08C;
            sweep.hit = 0;
            sweep.f48 = 0;
            sweep.f4C = 0;
            sweep.f58 = 0;
        } else if (r == 2) {
            canister->state = r;
        }
        canister->pos = sweep.q1;
        pvars->vel = sweep.q2;
        pvars->f20 = sweep.q0;
        if (sweep.hit != 0 && sweep.hit != pvars->f3C) {
            if (sweep.hit->f24->f46 == 5 || sweep.hit->f24->f46 == 9 || (sweep.hit->f34 & 0x4000)) {
                damage_record = (void *)func_00382348(sweep.hit);
                func_L39_005FF198(pvars->f40, &sweep.hit->pos, &normal);
                *(u128_t *)&splash_from = canister->pos;
                if (damage_record != 0) {
                    func_0038CE20(&height_offset, &normal, *(f32 *)((u8 *)damage_record + 0x10));
                    vec_add_ab(&splash_from, &splash_from, &height_offset);
                }
                func_0038CE20(&normal, &normal, -3.0f);
                canister->state = 2;
                vec_add_ab(&normal, &normal, &splash_from);
                canister->pos = D_L39_0025F760.q0;
                pvars->f20 = D_L39_0025F760.q2;
                func_0038CF68(&pvars->f20, &pvars->f20, 1.0f);
                if (func_003D3CB0(&splash_from, &normal, 6, sweep.hit, 0) != 0) {
                    canister->pos = D_L39_0025F760.q0;
                    pvars->f20 = D_L39_0025F760.q2;
                    func_0038CF68(&pvars->f20, &pvars->f20, 1.0f);
                }
            }
        }
        break;
    case 2:
        func_L39_005F33E0(0, 0, canister);
        deployed = func_L39_0051FC18(&canister->pos, &pvars->f20, pvars->f38, pvars->f40);
        if (func_L39_00577818() != 0 && deployed != 0) {
            P_0054D078 *p = func_L39_0066E338(pvars->f38);
            if (p != 0) {
                p->f28 = deployed;
            }
        }
        deployed->fB8 = pvars->f30;
        func_L01_004C8668(pvars->f34);
        func_003C2880(canister);
        return;
    }
    canister->fF0 = func_0038DAB8(canister->fF0, pvars->f10);
    canister->fF4 = func_0038DAB8(canister->fF4, pvars->f14);
    func_L01_004471A8(canister, 0.2f);
    if (((f32 *)&canister->pos)[0] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[0] ||
        ((f32 *)&canister->pos)[1] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[1] ||
        ((f32 *)&canister->pos)[2] < 2.0f || 1021.0f < ((f32 *)&canister->pos)[2]) {
        func_L01_004C8668(pvars->f34);
        func_003C2880(canister);
    }
}
/* localdecomp:end func_L39_0054D078 */
