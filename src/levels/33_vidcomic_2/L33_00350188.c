#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_00350188 */
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_L33_0034FEE8(void *, void *, void *, s32, s32, f32, f32, f32, f32, f32);
extern u8 D_L33_001E2720[];
extern f32 D_L33_001DD7E4;
__asm__(".extern D_L33_001DD7E4, 4");

/* Breaks a glob into a random number of smaller ones, thrown back against its velocity and out
   to either side, using the splitting settings in its pvars. Does nothing when it has no split
   class. */
void func_L33_00350188(u8 *moby, void *hit_point) {
    vu0_v4 to_hit;
    vu0_v4 side;
    vu0_v4 back;
    vu0_v4 sideways;
    vu0_v4 velocity;
    vu0_v4 position;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 count;
    s32 i;
    f32 speed;
    f32 opacity;

    if (*(s32 *)(pvars + 0x3C) < 0) {
        return;
    }
    count = func_00382498(*(s32 *)(pvars + 0x38), *(s32 *)(pvars + 0x34));
    vec_sub_ab(&to_hit, hit_point, moby + 0x10);
    func_0038CE90(&side, pvars, D_L33_001E2720);
    func_0038CF68(&side, &side, 1.0f);
    for (i = 0; i < count; i++) {
        func_0038CE20(&back, pvars, -func_003824E0(0.6f, 1.0f) * *(f32 *)(pvars + 0x2C));
        func_0038CE20(&sideways, &side, func_00382498(0, 1) ? 1.0f : -1.0f);
        speed = func_0038CEA8(pvars);
        func_0038CE20(&sideways, &sideways, speed * func_003824E0(0.0f, *(f32 *)(pvars + 0x48)));
        vec_add_ab(&velocity, &back, &sideways);
        func_0038CE20(&position, &velocity, D_L33_001DD7E4);
        vec_add_ab(&position, &position, moby + 0x10);
        opacity = moby[0x23];
        opacity *= 0.0078125f;
        func_L33_0034FEE8(&position, &velocity, moby, 0, 0, opacity, *(f32 *)(pvars + 0x30), *(f32 *)(pvars + 0x40),
                          *(f32 *)(pvars + 0x44), func_003824E0(-*(f32 *)(pvars + 0x28), *(f32 *)(pvars + 0x28)));
    }
}
/* localdecomp:end func_L33_00350188 */
