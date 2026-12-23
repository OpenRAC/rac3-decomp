#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003ECC40 */
typedef int u128_t_3ECC40 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x10]; u8 *p10; u8 pad14[0x170 - 0x14]; u8 *p170; } T_3ECC40;
extern T_3ECC40 D_L04_0021FC18;
extern void func_00382580(void *, f32, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws 15 pairs of spinning smoke-like particles from pos + off, in random directions on the
   negative y side of the moby's own axes: one short drift and one faster, faint puff each. */
void func_L04_003ECC40(void *moby, void *pos, void *offset) {
    vu0_v4 center;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 *pv;
    vu0_v4 *pw;
    vu0_v4 *pv2;
    vu0_v4 *pw2;
    u8 *particle;
    s32 i;

    vec_add_ab(&center, pos, offset);
    for (i = 0; i < 15; i++) {
        pv2 = &point;
        pw2 = &velocity;
        pv = &point;
        pw = &velocity;
        func_00382580(pv2, 0.3f, 1.5f);
        point.y = -fabs_asm(point.y);
        func_0038D000(pv2, pv2, (u8 *)moby + 0xC0);
        *(u128_t_3ECC40 *)&velocity = *(u128_t_3ECC40 *)&point;
        func_0038CF68(pw2, pw2, func_003824E0(0.75f, 1.5f) * 0.020000001f);
        vec_add_ab(&point, &point, &center);
        particle = func_L01_00475C60(pv2, pw2, 0x25, func_00382498(-2, 2), 0x7F202B31, 0x202B31, 315000.0f, 420000.0f, -1.5f, 0);
        if (particle != 0) {
            particle[2] = D_L04_0021FC18.p10[0];
        }
        func_0038CF68(pw, pw, func_003824E0(3.0f, 5.0f) * 0.020000001f);
        particle = func_L01_00475C60(pv, pw, 0x25, func_00382498(-2, 2), 0x7F171F23, 0x171F23, 42000.0f, 42000.0f, 20.0f, 0);
        if (particle != 0) {
            particle[2] = D_L04_0021FC18.p170[1];
        }
    }
}
/* localdecomp:end func_L04_003ECC40 */

/* localdecomp:start func_L04_003ECE58 */
typedef int u128_3ECE58 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3ECE58;

extern u8 D_L04_001D66B0[8];
__asm__(".extern D_L04_001D66B0, 16");
extern f32 D_001DF400_sda;
__asm__(".extern D_001DF400_sda, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern s32 func_L01_00452460(void *, s32, s32);
extern void func_L04_003ECC40(void *, void *, void *);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of
   class 0x1F22, bursts smoke above it, drops bolts and removes itself. */
void func_L04_003ECE58(u8 *moby) {
    V4_3ECE58 offset;
    V4_3ECE58 up;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, D_L04_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 2.0f, 4.0f, 2.0f, 5.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L01_00452460(moby, 0x1F22, 0);
        *(u128_3ECE58 *)&up = 0;
        up.z = D_001DF400_sda;
        offset = up;
        func_L04_003ECC40(moby, moby + 0x10, &offset);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_003ECE58 */

/* localdecomp:start func_L04_003ECF50 */
typedef int u128_t_3ECF50 __attribute__((mode(TI)));
extern T_3ECC40 D_L04_0021FC18;
__asm__(".extern D_L04_001DF404, 4");
__asm__(".extern D_L04_001DF408, 4");
__asm__(".extern D_L04_001DF40C, 4");
extern f32 D_L04_001DF404;
extern f32 D_L04_001DF408;
extern f32 D_L04_001DF40C;
extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws 15 pairs of spinning particles from pos + off in random directions, with their
   distances and speeds scaled by the moby's size. The first of each pair picks one of two blend
   values at random. */
void func_L04_003ECF50(void *moby, void *pos, void *offset) {
    vu0_v4 center;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 *pw;
    u8 *particle;
    f32 size_ratio;
    s32 i;

    vec_add_ab(&center, pos, offset);
    for (i = 0; i < 15; i++) {
        pw = &velocity;
        size_ratio = *(f32 *)((u8 *)moby + 0x2C) / 0.080859996f;
        func_00382580(&point, D_L04_001DF404 * size_ratio * 0.2f, D_L04_001DF404 * size_ratio);
        *(u128_t_3ECF50 *)&velocity = *(u128_t_3ECF50 *)&point;
        func_0038CF68(&velocity, &velocity, func_003824E0(size_ratio * D_L04_001DF408 * 0.5f, size_ratio * D_L04_001DF408) * 0.020000001f);
        vec_add_ab(&point, &point, &center);
        particle = func_L01_00475C60(&point, pw, 0x36, func_00382498(-2, 2), 0x7F202B31, 0x202B31, 315000.0f, 420000.0f, -1.5f, 0);
        if (particle != 0) {
            particle[2] = D_L04_0021FC18.p10[0];
            particle[3] = func_00382468(2) != 0 ? 0x48 : 0x44;
        }
        func_0038CF68(&velocity, &velocity, func_003824E0(size_ratio * D_L04_001DF40C * 0.6f, size_ratio * D_L04_001DF40C) * 0.020000001f);
        particle = func_L01_00475C60(&point, &velocity, 0x25, func_00382498(-2, 2), 0x7F171F23, 0x171F23, 42000.0f, 42000.0f, 20.0f, 0);
        if (particle != 0) {
            particle[2] = D_L04_0021FC18.p170[1];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L04_003ECF50 */

/* localdecomp:start func_L04_003ED190 */
extern u8 D_L04_001D66B0[8];
__asm__(".extern D_L04_001D66B0, 16");
extern f32 D_001DF410_sda;
__asm__(".extern D_001DF410_sda, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_L04_003ECF50(void *, void *, void *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_ED190;
typedef int u128_t __attribute__((mode(TI)));

/* Update for a breakable object: on any hit it plays a sound, throws debris, bursts smoke above
   it (scaled to its size), drops bolts and removes itself. */
void func_L04_003ED190(void *moby) {
    V4_ED190 offset;
    V4_ED190 up;
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 31, D_L04_001D66B0, 255, 180, 0, 0, 35, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        *(u128_t *)&up = 0;
        up.z = D_001DF410_sda;
        offset = up;
        func_L04_003ECF50(moby, (u8 *)moby + 0x10, &offset);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L04_003ED190 */
