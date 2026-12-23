#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054D4B0 */
extern u8 *func_003C24B0(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005FF538(void *, void *, f32, f32, f32);
extern void func_003C7C38(void *);
/* Spawns a lobbed canister (class 0x1090) at position with velocity direction and random spin
   rates, and returns it. */
u8 *func_L39_0054D4B0(s32 owner, void *position, void *velocity, s32 shot_id, s32 thrower_moby, s32 hero) {
    u8 *canister = func_003C24B0(0x1090, 0x80);
    u8 *pvars;
    f32 spin_x, spin_y;
    u8 stamp;
    if (canister != 0) {
        pvars = *(u8 **)(canister + 0x68);
        stamp = 0xFF;
        *(s16 *)(canister + 0x32) = stamp;
        canister[0x30] = stamp;
        canister[0x20] = 0;
        *(s32 *)(canister + 0xB8) = owner;
        *(u128_t *)(canister + 0x10) = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(f32 *)(canister + 0x2C) = 0.01f;
        *(s32 *)(pvars + 0x40) = hero;
        spin_x = func_L39_005B4410(0.06283186f, 0.12566371f);
        *(f32 *)(pvars + 0x10) = spin_x;
        spin_y = func_L39_005B4410(0.06283186f, 0.12566371f);
        *(s32 *)(pvars + 0x30) = owner;
        *(s32 *)(pvars + 0x3C) = thrower_moby;
        *(s32 *)(pvars + 0x38) = shot_id;
        *(s32 *)(pvars + 0x18) = 0;
        *(f32 *)(pvars + 0x14) = spin_y;
        *(s32 *)(pvars + 0x34) = func_L39_005FF538(canister, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(canister);
    }
    return canister;
}
/* localdecomp:end func_L39_0054D4B0 */
