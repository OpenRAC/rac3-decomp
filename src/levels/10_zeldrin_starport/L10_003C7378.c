#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C7378 */
typedef int u128_t_3C7378 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7378;
__asm__(".extern D_L10_001DE8F8, 4");
__asm__(".extern D_L10_001DE8FC, 4");
extern f32 D_L10_001DE8F8;
extern f32 D_L10_001DE8FC;
extern u8 D_L10_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EBE moby in its
   place, sprays particles, sets off a small explosion, drops bolts and removes itself. */
void func_L10_003C7378(u8 *moby) {
    V4_3C7378 offset;
    V4_3C7378 temp;
    u128_t_3C7378 zero;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, D_L10_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0, 0, 0x23, 0, 3,
                          1.0f, 1.0f);
        func_L01_00452460(moby, 0x1EBE, 0);
        zero = 0;
        *(u128_t_3C7378 *)&temp = zero;
        temp.z = D_L10_001DE8F8;
        offset = temp;
        func_0038CE20(&offset, &offset, 5.05025f);
        *(u128_t_3C7378 *)&temp = zero;
        temp.z = -0.14000002f;
        func_L02_003E2E38(moby, &offset, 0.1f, &temp, 0x14, 0, 0.18000001f, 2.525125f, 20.0f, 1.0f, 0);
        func_0038CE20(&offset, &offset, *(f32 *)(moby + 0x2C));
        func_0038D000(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        func_L01_003303B8(&offset, 0, 0, 0, 0, 2, 5, 0, D_L10_001DE8FC * 5.05025f * 0.19801f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C7378 */

/* localdecomp:start func_L10_003C75E8 */
#include "vu0.h"
typedef int u128_t_3C75E8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C75E8;
typedef struct { u8 pad0[0x10]; u8 *f10; u8 pad14[0xD4 - 0x14]; u8 *fD4; } S_3C75E8;
__asm__(".extern D_L10_001DE900, 4");
__asm__(".extern D_L10_001DE904, 4");
__asm__(".extern D_L10_001DE908, 4");
__asm__(".extern D_L10_001DE90C, 4");
__asm__(".extern D_L10_001DE910, 4");
__asm__(".extern D_L10_001DE914, 4");
extern f32 D_L10_001DE900;
extern f32 D_L10_001DE904;
extern f32 D_L10_001DE908;
extern f32 D_L10_001DE90C;
extern f32 D_L10_001DE910;
extern f32 D_L10_001DE914;
extern S_3C75E8 D_L10_0021EB98;
extern u8 D_L10_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Update for a breakable prop: on damage it throws debris, bursts into green rising sprites
   around itself, drops bolts and removes itself. */
void func_L10_003C75E8(u8 *moby) {
    V4_3C75E8 point;
    V4_3C75E8 velocity;
    V4_3C75E8 up;
    s32 i;
    s32 color;
    u8 *particle;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, D_L10_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0, 0, 0x23, 0, 3, 1.0f, 1.0f);
        *(u128_t_3C75E8 *)&up = 0;
        up.z = 1.0f;
        for (i = 0; i < 10; i++) {
            color = 0x7F00CF88;
            func_00382580(&point, D_L10_001DE900 * 0.2f, D_L10_001DE900);
            vec_add_ab(&point, &point, moby + 0x10);
            func_0038CE20(&velocity, &up, func_003824E0(D_L10_001DE904 * 0.5f, D_L10_001DE904) * 0.020000001f);
            if (func_00382468(2) != 0) {
                color = 0x7F097A46;
            }
            particle = func_L01_00475C60(&point, &velocity, 0x25, func_00382498(-2, 2), color, 0xCF88, 0,
                                  D_L10_001DE908 * 0.5f * 210000.0f, D_L10_001DE908 * 210000.0f, D_L10_001DE910);
            if (particle != 0) {
                particle[2] = *D_L10_0021EB98.f10;
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
            }
            if (func_00382468(3) == 0) {
                particle = func_L01_00475C60(&point, &velocity, 0x25, func_00382498(-2, 2), 0x7F4DBE8A, 0x4DBE8A, 0,
                                      D_L10_001DE90C * 0.7f * 210000.0f, D_L10_001DE90C * 210000.0f, D_L10_001DE914);
                if (particle != 0) {
                    particle[2] = *D_L10_0021EB98.fD4;
                    particle[3] = func_00382468(2) ? 0x48 : 0x44;
                }
            }
        }
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C75E8 */

/* localdecomp:start func_L10_003C78B8 */
typedef int u128_t_3C78B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C78B8;
__asm__(".extern D_L10_001DE918, 4");
extern f32 D_L10_001DE918;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two particle bursts from random points on the moby's plane of its first two axes, with
   random downward velocities, then stores a random delay of 75 to 150 frames at pvars+0. */
void func_L10_003C78B8(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3C78B8 base_offset;
    V4_3C78B8 point;
    V4_3C78B8 velocity;
    V4_3C78B8 temp;
    f32 scale;
    s32 i;
    s32 count;

    *(u128_t_3C78B8 *)&point = 0;
    point.z = D_L10_001DE918;
    base_offset = point;
    scale = 5.05025f;
    func_0038CE20(&base_offset, &base_offset, scale);
    for (i = 0; i < 2; i++) {
        func_0038CE20(&velocity, moby + 0xC0, func_003824E0(-1.7f, 1.7f) * scale);
        vec_add_ab(&point, &velocity, &base_offset);
        func_0038CE20(&velocity, moby + 0xD0, func_003824E0(-0.6f, 0.6f) * scale);
        vec_add_ab(&point, &velocity, &point);
        *(u128_t_3C78B8 *)&temp = 0;
        temp.x = func_003824E0(-1.0f, 1.0f);
        temp.y = func_003824E0(-1.0f, 1.0f);
        temp.z = func_003824E0(-2.0f, 0.0f);
        velocity = temp;
        func_0038CE20(&temp, moby + 0xE0, -1.0f);
        vec_add_ab(&velocity, &temp, &velocity);
        func_0038CF68(&velocity, &velocity, func_003824E0(1.5f, 3.0f) * 0.020000001f);
        count = func_00382498(3, 6);
        func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.040000003f, scale * 0.5f, 15.0f, 1.0f, 0);
    }
    *pvars = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L10_003C78B8 */
