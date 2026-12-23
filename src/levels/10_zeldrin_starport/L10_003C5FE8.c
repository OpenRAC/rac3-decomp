#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C5FE8 */
typedef int u128_t_3C5FE8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C5FE8;
__asm__(".extern D_L10_001DE898, 4");
__asm__(".extern D_L10_001DE89C, 4");
extern f32 D_L10_001DE898;
extern f32 D_L10_001DE89C;
extern u8 D_L10_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EAB moby in its
   place, sprays particles, sets off a small explosion, drops bolts and removes itself. */
void func_L10_003C5FE8(u8 *moby) {
    V4_3C5FE8 offset;
    V4_3C5FE8 temp;
    u128_t_3C5FE8 zero;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00452460(moby, 0x1EAB, 0);
        zero = 0;
        *(u128_t_3C5FE8 *)&temp = zero;
        temp.z = D_L10_001DE898;
        offset = temp;
        func_0038CE20(&offset, &offset, 21.810249f);
        *(u128_t_3C5FE8 *)&temp = zero;
        temp.z = -0.14000002f;
        func_L02_003E2E38(moby, &offset, 0.1f, &temp, 0x14, 0, 0.18000001f, *(f32 *)(moby + 0x2C) * 32.715374f, 20.0f, 1.0f, 0);
        func_0038CE20(&offset, &offset, *(f32 *)(moby + 0x2C));
        func_0038D000(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        func_L01_003303B8(&offset, 0, 0, 0, 0, 2, 5, 0, D_L10_001DE89C * 21.810249f * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF, 0x9090FF, 0, 0, 0, 0, 0x5186FF, 0x2A5CFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C5FE8 */

/* localdecomp:start func_L10_003C6250 */
typedef int u128_t_3C6250 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C6250;
__asm__(".extern D_L10_001DE8A0, 4");
extern f32 D_L10_001DE8A0;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two particle bursts from random points along the moby's first axis, moving roughly
   along its third, then stores a random delay of 75 to 150 frames at pvars+0. */
void func_L10_003C6250(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3C6250 base_offset;
    V4_3C6250 point;
    V4_3C6250 velocity;
    V4_3C6250 temp;
    f32 scale;
    s32 i;
    s32 count;

    *(u128_t_3C6250 *)&point = 0;
    point.z = D_L10_001DE8A0;
    base_offset = point;
    scale = 21.848372f;
    func_0038CE20(&base_offset, &base_offset, scale);
    for (i = 0; i < 2; i++) {
        func_0038CE20(&velocity, moby + 0xC0, func_003824E0(-1.0f, 1.0f) * scale);
        vec_add_ab(&point, &velocity, &base_offset);
        *(u128_t_3C6250 *)&temp = 0;
        temp.x = func_003824E0(-1.0f, 1.0f);
        temp.y = func_003824E0(-1.0f, 1.0f);
        temp.z = func_003824E0(0.0f, 2.0f);
        velocity = temp;
        func_0038CE20(&temp, moby + 0xE0, 1.0f);
        vec_add_ab(&velocity, &temp, &velocity);
        func_0038CF68(&velocity, &velocity, func_003824E0(1.5f, 3.0f) * 0.020000001f);
        count = func_00382498(3, 6);
        func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, i & 1, 0.040000003f, scale * 1.5f * *(f32 *)(moby + 0x2C), 15.0f, 1.0f, 0);
    }
    *pvars = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L10_003C6250 */
