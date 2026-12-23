#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L31_003ABC08.c, which this file was cut from */
extern f32 func_003824E0(f32 a, f32 b);

/* localdecomp:start func_L31_003AC238 */
#include "vu0.h"

__asm__(".extern D_L31_001DEAEC, 4");
extern f32 D_L31_001DEAEC;
extern u8 D_L31_001E22A0[];
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32 a, f32 b);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern u8 *func_L31_003AC0B0(u128_t *, u128_t *, s32, s32, s32, s32, f32, f32, f32, f32);

/* Bursts a landed lump into a random number of smaller ones, thrown back against its velocity
   and spread to either side. Does nothing if no fragment class is set. */
void func_L31_003AC238(u8 *moby, u8 *hit_point) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 to_hit;
    vu0_v4 side;
    vu0_v4 rebound;
    vu0_v4 sideways;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    s32 count;
    s32 i;
    f32 speed;

    if (*(s32 *)(vars + 0x3C) < 0) {
        return;
    }
    count = func_00382498(*(s32 *)(vars + 0x38), *(s32 *)(vars + 0x34));
    vec_sub_ab(&to_hit, hit_point, moby + 0x10);
    func_0038CE90(&side, vars, D_L31_001E22A0);
    func_0038CF68(&side, &side, 1.0f);
    for (i = 0; i < count; i++) {
        func_0038CE20(&rebound, vars, -func_003824E0(0.6f, 1.0f) * *(f32 *)(vars + 0x2C));
        func_0038CE20(&sideways, &side, func_00382498(0, 1) ? 1.0f : -1.0f);
        speed = func_0038CEA8(vars);
        func_0038CE20(&sideways, &sideways, speed * func_003824E0(0.0f, *(f32 *)(vars + 0x48)));
        vec_add_ab(&velocity, &rebound, &sideways);
        func_0038CE20(&spawn_pos, &velocity, D_L31_001DEAEC);
        vec_add_ab(&spawn_pos, &spawn_pos, moby + 0x10);
        /* the call passes its arguments in this order: the same registers as the definition's */
        ((u8 *(*)(u128_t *, u128_t *, s32, f32, s32, f32, s32, s32, f32, f32))func_L31_003AC0B0)(
            (u128_t *)&spawn_pos, (u128_t *)&velocity, *(s32 *)(vars + 0x3C), *(f32 *)(vars + 0x44), *(s32 *)(vars + 0x30),
            *(f32 *)(vars + 0x18), 0, (s32)moby, *(f32 *)(vars + 0x40),
            func_003824E0(-*(f32 *)(vars + 0x28), *(f32 *)(vars + 0x28)));
    }
}
/* localdecomp:end func_L31_003AC238 */
