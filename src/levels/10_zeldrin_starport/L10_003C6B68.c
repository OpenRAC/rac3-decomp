#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C6B68 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C6B68;
__asm__(".extern D_L10_001DE8AC, 4");
__asm__(".extern D_L10_001DE8D8, 4");
extern s32 D_L10_001DE8AC;
extern f32 D_L10_001DE8D8;
extern void func_00382580(void *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L08_003C73B8(void *, void *, void *);
extern s32 func_0038CAD0(void *);

/* A spinning-sprite emitter with a limited life: picks a base velocity on its first frame, then
   emits from a point offset along its third axis until the timer runs out, and idles after that. */
void func_L10_003C6B68(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C6B68 point;
    V4_3C6B68 offset;
    s32 state;
    s32 lifetime;
    f32 reach;

    state = moby[0x20];
    switch (state) {
    case 0:
        func_00382580(pvars, 1.0f, 1.0f);
        func_0038CE20(&point, moby + 0xE0, -1.0f);
        vec_add_ab(pvars, &point, pvars);
        func_0038CF68(pvars, pvars, 1.0f);
        lifetime = (D_L10_001DE8AC * 5 + 2) / 6;
        reach = *(f32 *)(moby + 0x2C) / D_L10_001DE8D8;
        *(f32 *)(pvars + 0x14) = reach;
        *(s32 *)(pvars + 0x10) = lifetime;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        func_0038CE20(&offset, moby + 0xE0, -*(f32 *)(pvars + 0x14));
        vec_add_ab(&point, &offset, moby + 0x10);
        func_L08_003C73B8(moby, &point, pvars);
        if (func_0038CAD0(pvars + 0x10) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C6B68 */

/* localdecomp:start func_L10_003C6CB8 */
__asm__(".extern D_L10_001DE8DC, 4");
__asm__(".extern D_L10_001DE8E0, 4");
extern f32 D_L10_001DE8DC;
extern s32 D_L10_001DE8E0;
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern u8 D_L10_001D66B0[8];
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for a breakable that sprays when broken: on damage it throws debris, hides itself and
   drops bolts, then emits spinning sprites in a random horizontal direction until its timer ends
   and removes itself. */
void func_L10_003C6CB8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;
    s32 lifetime;
    f32 reference_scale;

    switch (moby[0x20]) {
    case 0:
        angle = func_00382538();
        *(f32 *)(pvars + 0) = func_0038D098(angle);
        *(f32 *)(pvars + 4) = func_0038D0B0(angle);
        *(f32 *)(pvars + 8) = func_003824E0(-0.5f, 0.5f);
        *(f32 *)(pvars + 0xC) = 0.0f;
        func_0038CF68(pvars, pvars, 1.0f);
        lifetime = (D_L10_001DE8E0 * 5 + 2) / 6;
        reference_scale = D_L10_001DE8DC;
        *(s32 *)(pvars + 0x10) = lifetime;
        *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0x2C) / reference_scale;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_003A52A0(0, 0, moby);
            func_L01_00451FE0(moby, 0xF, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                              3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_L01_00451E78(moby, 1, 0.0f);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        func_L08_003C73B8(moby, moby + 0x10, pvars);
        if (func_0038CAD0(pvars + 0x10) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        func_003C2880(moby);
        return;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C6CB8 */

/* localdecomp:start func_L10_003C6ED0 */
typedef int u128_t_3C6ED0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C6ED0;
__asm__(".extern D_L10_001DE8E4, 4");
__asm__(".extern D_L10_001DE8E8, 4");
__asm__(".extern D_L10_001DE8EC, 4");
extern f32 D_L10_001DE8E4;
extern f32 D_L10_001DE8E8;
extern f32 D_L10_001DE8EC;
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

/* Update for a breakable prop: on damage it throws debris, leaves a class 0x1EBA moby in its
   place, sprays particles, sets off a small explosion, drops bolts and removes itself. */
void func_L10_003C6ED0(u8 *moby) {
    V4_3C6ED0 offset;
    V4_3C6ED0 temp;
    u128_t_3C6ED0 zero;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00452460(moby, 0x1EBA, 0);
        zero = 0;
        *(u128_t_3C6ED0 *)&temp = zero;
        temp.y = D_L10_001DE8E4;
        temp.z = D_L10_001DE8E8;
        offset = temp;
        func_0038CE20(&offset, &offset, 3.2523499f);
        *(u128_t_3C6ED0 *)&temp = zero;
        temp.z = -0.14000002f;
        func_L02_003E2E38(moby, &offset, 0.1f, &temp, 0x14, 0, 0.18000001f, 1.6261749f, 20.0f, 1.0f, 0);
        func_0038CE20(&offset, &offset, *(f32 *)(moby + 0x2C));
        func_0038D000(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        func_L01_003303B8(&offset, 0, 0, 0, 0, 2, 5, 0, D_L10_001DE8EC * 3.2523499f * 0.30747f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C6ED0 */

/* localdecomp:start func_L10_003C7148 */
typedef int u128_t_3C7148 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7148;
__asm__(".extern D_L10_001DE8F0, 4");
__asm__(".extern D_L10_001DE8F4, 4");
extern f32 D_L10_001DE8F0;
extern f32 D_L10_001DE8F4;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Sprays two particle bursts from a fixed point on the moby with random velocities biased upward
   and along its first axis, then stores a random delay of 75 to 150 frames at pvars+0. */
void func_L10_003C7148(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_3C7148 point;
    V4_3C7148 velocity;
    V4_3C7148 temp;
    f32 scale;
    s32 i;
    s32 count;

    *(u128_t_3C7148 *)&velocity = 0;
    velocity.y = D_L10_001DE8F0;
    velocity.z = D_L10_001DE8F4;
    point = velocity;
    scale = 3.2523499f;
    func_0038CE20(&point, &point, scale);
    for (i = 0; i < 2; i++) {
        *(u128_t_3C7148 *)&temp = 0;
        temp.x = func_003824E0(-1.0f, 1.0f);
        temp.y = func_003824E0(-1.0f, 1.0f);
        temp.z = func_003824E0(0.0f, 2.0f);
        velocity = temp;
        vec_add_ba(&velocity, &velocity, moby + 0xC0);
        func_0038CF68(&velocity, &velocity, func_003824E0(1.5f, 3.0f) * 0.020000001f);
        count = func_00382498(3, 6);
        func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.040000003f, scale * 0.5f, 15.0f, 1.0f, 0);
    }
    *pvars = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L10_003C7148 */
