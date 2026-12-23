#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C64B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C64B0;
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D328(void *, void *);
extern s32 func_00382498(s32, s32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern void func_003C7C38(u8 *);

/* Spawns a moby of class class_id as a stand-in for src: same position, relative scale and
   color, turned about its own up axis by a random multiple of 45 degrees. Returns it, or 0 if
   the spawn fails. */
u8 *func_L10_003C64B0(u8 *src, s32 class_id, s32 a2) {
    V4_3C64B0 basis[2];
    V4_3C64B0 up_axis[2];
    u8 *copy;
    f32 angle;

    copy = func_003C24B0(class_id, 0x80);
    if (copy != 0) {
        *(s16 *)(copy + 0x32) = 0xFF;
        copy[0x31] = 1;
        *(f32 *)(copy + 0x2C) = *(f32 *)(copy + 0x2C) * (*(f32 *)(src + 0x2C) / *(f32 *)(*(u8 **)(src + 0x24) + 0x24));
        *(V4_3C64B0 *)(copy + 0x10) = *(V4_3C64B0 *)(src + 0x10);
        func_0038D328(basis, src + 0xF0);
        angle = (f32)func_00382498(0, 7) * 3.1415927f * 0.25f;
        func_0038D890(&basis[0], &basis[0], up_axis, angle);
        func_0038D890(&basis[1], &basis[1], up_axis, angle);
        func_003C48A8(basis, copy + 0xF0);
        *(unsigned long *)(copy + 0x38) = *(unsigned long *)(src + 0x38);
        copy[0x30] = a2;
        *(s16 *)(copy + 0x34) = 0;
        func_003C7C38(copy);
        return copy;
    }
    return 0;
}
/* localdecomp:end func_L10_003C64B0 */

/* localdecomp:start func_L10_003C65D8 */
typedef int u128_t_3C65D8 __attribute__((mode(TI)));
__asm__(".extern D_L10_001DE8A4, 4");
extern f32 D_L10_001DE8A4;
extern u8 D_L10_001D66B0[8];
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EB2 moby turned at
   random in its place, sets off a small explosion above it, drops bolts and removes itself. */
void func_L10_003C65D8(u8 *moby) {
    V4_3C64B0 point;
    V4_3C64B0 temp;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xF, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L10_003C64B0(moby, 0x1EB2, 0);
        *(u128_t_3C65D8 *)&temp = 0;
        temp.z = D_L10_001DE8A4 * 29.976019f * *(f32 *)(moby + 0x2C);
        point = temp;
        func_0038D000(&point, &point, moby + 0xC0);
        vec_add_ab(&point, &point, moby + 0x10);
        func_L01_003303B8(&point, 0, 0, 0, 0, 2, 5, 0, *(f32 *)(moby + 0x2C) * 10.491607f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C65D8 */
