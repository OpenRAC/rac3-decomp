#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00528D28 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void moby_update_bounds(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);

/* from L39_0054D4B0 (same constructor shape) */
/* Spawns a projectile (class 0x15A5) for owner at position that steers toward target_point, with
   the given yaw, pitch, speed and damage, then plays its sound. Returns the moby, or 0 when none
   is free. */
u8 *homing_l39_projectile_spawn(s32 owner, void *position, void *target_point, s32 a3, s32 a4, f32 yaw, f32 pitch, f32 speed, f32 damage) {
    u8 *moby = moby_spawn(0x15A5, 0x80);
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
    *(f32 *)(pvars + 0x50) = rand_range_mp(-0.007736f, 0.007736f);
    *(f32 *)(pvars + 0x54) = rand_range_mp(-0.019248f, 0.019248f);
    *(f32 *)(pvars + 0x38) = speed;
    *(f32 *)(pvars + 0x5C) = damage;
    *(s32 *)(pvars + 0x3C) = 0;
    *(s32 *)(pvars + 0x40) = 0;
    *(s32 *)(pvars + 0x44) = 0;
    *(f32 *)(pvars + 0x48) = rand_range_mp(lo, hi);
    *(f32 *)(pvars + 0x4C) = rand_range_mp(lo, hi);
    *(s32 *)(pvars + 0x60) = a3;
    *(s32 *)(pvars + 0x34) = 0xD0;
    moby_update_bounds(moby);
    moby_play_sound_mp(0, 0, moby);
    return moby;
}
/* localdecomp:end func_L39_00528D28 */
