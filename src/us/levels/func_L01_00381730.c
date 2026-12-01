/* NTSC-U counterpart of func_L01_00382890 (src/levels/shared/L01_0037EFC8.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
extern struct WeaponRow D_L01_002C5640[];
extern u8 D_001425C0[];
#include "vu0.h"
#include "structs/weapon.h"
extern u8 D_001425C0[];
extern struct WeaponRow D_L01_002C5640[];
#include "vu0.h"
#include "vu0.h"
extern u8 D_L01_001DDD20_00381730[8];

/* localdecomp:start func_L01_00381730 */

extern f32 D_L01_001DDD8C_00381730;
__asm__(".extern D_L01_001DDD8C_00381730, 4");
extern f32 D_L01_001DDD90;
__asm__(".extern D_L01_001DDD90, 4");
extern s32 D_L01_001DDD94;
__asm__(".extern D_L01_001DDD94, 4");
extern u8 D_L01_001DDD20_00381730[8];
__asm__(".extern D_L01_001DDD20_00381730, 8");
extern u8 D_001425C0[];
extern struct WeaponRow D_L01_002C5640[];
extern f32 D_L01_001DDDA0;
__asm__(".extern D_L01_001DDDA0, 4");
extern f32 D_L01_001DDDA4;
__asm__(".extern D_L01_001DDDA4, 4");
extern f32 D_L01_001DDDA8;
__asm__(".extern D_L01_001DDDA8, 4");
extern f32 D_L01_001DDDAC;
__asm__(".extern D_L01_001DDDAC, 4");
extern f32 D_L01_001DDDB0;
__asm__(".extern D_L01_001DDDB0, 4");
extern f32 D_L01_001DDDB4;
__asm__(".extern D_L01_001DDDB4, 4");

extern f32 func_0037E250(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern void func_003888C8(void *, void *, void *);
typedef int u128_00382890 __attribute__((mode(TI)));
typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } H_00382890;
extern H_00382890 D_001A4BE0;
extern u8 *D_L01_00221118[];

void func_L01_00381730(u8 *a0) {
    extern void func_00389158(void *, void *, void *, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_003886E8(u128_00382890 *, u128_00382890 *, f32);
    extern u8 *func_L01_00462B40(void *, void *);
    extern void func_003BF2F8(void *, void *, f32);
    extern void func_00389118(void *, void *, void *);
    extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 q;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    u8 *p;
    u8 *r;
    s32 i;
    f32 ang;
    s32 life;
    s32 spin;
    f32 f;
    vu0_v4 *c;
    s32 j;

    *(vu0_q *)&v20 = 0;
    v20.x = 0.3f;
    v20.y = -1.0f;
    v20.w = 1.0f;
    j = 0x307F7F7F;
    func_003888C8(&v30, D_L01_001DDD20_00381730, a0 + 0xC0);
    ang = 0.0f;
    vec_add_ab(&v30, a0 + 0x10, &v30);
    a0[0xBC] = 6;
    func_00389158(&v20, D_001A4BE0.v6C0, D_001A4BE0.v6D0, 0.34906584f);
    v10 = v20;
    for (i = 0; i < 10; i++) {
        ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
        func_003886E8((u128_00382890 *)&v40, (u128_00382890 *)&v10, func_0037E250(0.100000009f, 0.300000012f));
        p = func_L01_00462B40(&v30, &v40);
        if (p != 0) {
            c = (vu0_v4 *)(p + 0x30);
            func_003886E8((u128_00382890 *)&v40, (u128_00382890 *)&v10, 0.75f);
            vec_add_ab(p + 0x10, &v30, &v40);
            *(vu0_v4 *)(p + 0x20) = v30;
            c->w = 2.0f;
            *(f32 *)(p + 0x1C) = 0.05f;
            *(f32 *)(p + 0x2C) = 0.5f;
            *(s32 *)(p + 0x4) = j;
            *(s32 *)(p + 0xC) = j;
        }
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, D_001A4BE0.v6C0, ang);
            func_00389118(&v10, &v20, &q);
        }
    }
    func_00389158(&v20, D_001A4BE0.v6C0, D_001A4BE0.v6D0, D_L01_001DDD8C_00381730 * 0.017453292f);
    ang = 0.0f;
    v10 = v20;
    qzero(&v60);
    if (D_001A4BE0.f360 != 0) {
        func_003886E8((u128_00382890 *)&v60, (u128_00382890 *)D_001A4BE0.v110, 1.7f);
    }
    for (j = 0; j < 10; j++) {
        ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
        func_003886E8((u128_00382890 *)&v40, (u128_00382890 *)&v10, func_0037E250(D_L01_001DDDA4 * 0.0166666675f, D_L01_001DDDA8 * 0.0166666675f));
        vec_add_ab(&v40, &v40, &v60);
        spin = func_L01_00440918(1.0f, 2.0f);
        v50.x = v30.x + func_L01_00440918(0.0f, D_L01_001DDD90);
        v50.y = v30.y + func_L01_00440918(0.0f, D_L01_001DDD90);
        v50.z = v30.z + func_L01_00440918(0.0f, D_L01_001DDD90);
        f = func_0037E250(D_L01_001DDDAC, D_L01_001DDDB0);
        vec_sub_ab(&v50, &v50, &v40);
        r = func_L01_00466F98(&v50, &v40, 12, D_L01_001DDD94, 0x505070, spin,
                          f * 210000.0f, D_L01_001DDDB4, D_L01_001DDDA0, 0.0f, 0.0f);
        if (r != 0) {
            { s32 none = (D_L01_002C5640 + D_001425C0[0x97])->level == 0; r[2] = none ? D_L01_00221118[0x5B][1] : D_L01_00221118[0x5B][0]; }
        }
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, D_001A4BE0.v6C0, ang);
            func_00389118(&v10, &v20, &q);
        }
    }
}
/* localdecomp:end func_L01_00381730 */
