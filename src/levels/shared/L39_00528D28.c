#include "common.h"

/* localdecomp:start func_L39_00528D28 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_003C24B0(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_003C7C38(void *);
extern s32 func_L39_005F33E0(s32, s32, void *);

/* from L39_0054D4B0 (same constructor shape) */
/* Spawns a projectile (class 0x15A5) for owner at position that steers toward target_point, with
   the given yaw, pitch, speed and damage, then plays its sound. Returns the moby, or 0 when none
   is free. */
u8 *func_L39_00528D28(s32 owner, void *position, void *target_point, s32 a3, s32 a4, f32 yaw, f32 pitch, f32 speed, f32 damage) {
    u8 *moby = func_003C24B0(0x15A5, 0x80);
    u8 *pvars;
    f32 lo;
    f32 hi;
    if (moby == 0) {
        return 0;
    }
    lo = -0.785398f;
    hi = 0.785398f;
    moby[0x30] = 0xFF;
    *(f32 *)(moby + 0xF8) = yaw;
    *(f32 *)(moby + 0xF4) = pitch;
    *(s16 *)(moby + 0x32) = 0xFF;
    moby[0x31] = 1;
    moby[0x20] = 0;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.25f;
    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x30) = owner;
    *(s32 *)(pvars + 0x64) = a4;
    *(u128_t *)(moby + 0x10) = *(u128_t *)position;
    *(u128_t *)(pvars + 0x20) = *(u128_t *)position;
    *(u128_t *)(pvars + 0x10) = *(u128_t *)target_point;
    *(f32 *)(pvars + 0x50) = func_L39_005B4410(-0.007736f, 0.007736f);
    *(f32 *)(pvars + 0x54) = func_L39_005B4410(-0.019248f, 0.019248f);
    *(f32 *)(pvars + 0x38) = speed;
    *(f32 *)(pvars + 0x5C) = damage;
    *(s32 *)(pvars + 0x3C) = 0;
    *(s32 *)(pvars + 0x40) = 0;
    *(s32 *)(pvars + 0x44) = 0;
    *(f32 *)(pvars + 0x48) = func_L39_005B4410(lo, hi);
    *(f32 *)(pvars + 0x4C) = func_L39_005B4410(lo, hi);
    *(s32 *)(pvars + 0x60) = a3;
    *(s32 *)(pvars + 0x34) = 0xD0;
    func_003C7C38(moby);
    func_L39_005F33E0(0, 0, moby);
    return moby;
}
/* localdecomp:end func_L39_00528D28 */
