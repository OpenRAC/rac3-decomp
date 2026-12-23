#include "common.h"
#include "names/us/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054CB98 */
extern u8 *func_003BCFB0(s32, s32);
extern float rand_range_mp_us(float, float);
extern s32 gravity_slot_alloc(u8 *, u8 *, float, float, float);
extern void func_003C26C8(u8 *);

/* Spawns a moby of class 0x1090 at the given position with the given direction and parameters, sets
 * random turn rates and a scale, and returns it (or 0 if the spawn fails). */
u8 *func_L39_0054CB98(s32 a0, u8 *position, u8 *direction, s32 a3, s32 a4, s32 a5) {
    u8 *object = func_003BCFB0(0x1090, 0x80);
    u8 *state;
    float first, second;
    u8 stamp;
    if (object != 0) {
        state = *(u8 **)(object + 0x68);
        stamp = 0xFF;
        object[0x20] = 0;
        *(u16 *)(object + 0x32) = stamp;
        object[0x30] = stamp;
        *(s32 *)(object + 0xB8) = a0;
        *(u128_t *)(object + 0x10) = *(u128_t *)position;
        *(u128_t *)state = *(u128_t *)direction;
        *(float *)(object + 0x2C) = 0.01f;
        *(s32 *)(state + 0x40) = a5;
        first = rand_range_mp_us(0.0523598827f, 0.104719765f);
        *(float *)(state + 0x10) = first;
        second = rand_range_mp_us(0.0523598827f, 0.104719765f);
        *(s32 *)(state + 0x30) = a0;
        *(s32 *)(state + 0x3C) = a4;
        *(s32 *)(state + 0x38) = a3;
        *(s32 *)(state + 0x18) = 0;
        *(float *)(state + 0x14) = second;
        *(s32 *)(state + 0x34) = gravity_slot_alloc(object, 0, 1.0f, 1.0f, 1.0f);
        func_003C26C8(object);
    }
    return object;
}
/* localdecomp:end func_L39_0054CB98 */
