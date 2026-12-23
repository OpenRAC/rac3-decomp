#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0054CF30 (src/levels/shared/L39_0054C780.c): 0.0628319 -> 0.0523599; 0.125664 -> 0.10472 */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054C618 */
extern u8 *func_003C24B0_0054C618(s32, s32);
extern float rand_range_mp_us(float, float);
extern s32 gravity_slot_alloc(u8 *, u8 *, float, float, float);
extern void func_003C7C38_0054C618(u8 *);

/* Spawns a class 0x108E moby at position with the given direction in its state, a small scale, two
 * random spin values and the three arguments stored; returns it (0 if the spawn failed). */
u8 *bomb_spawn_mp(s32 a0, u8 *position, u8 *direction, s32 a3, s32 a4, s32 a5) {
    u8 *object = func_003C24B0_0054C618(0x108E, 0x80);
    u8 *state;
    float first, second;
    u8 stamp;
    if (object != 0) {
        state = *(u8 **)(object + 0x68);
        stamp = 0xFF;
        object[0x20] = 0;
        *(u16 *)(object + 0x32) = stamp;
        object[0x30] = stamp;
        *(u128_t *)(object + 0x10) = *(u128_t *)position;
        *(u128_t *)state = *(u128_t *)direction;
        *(float *)(object + 0x2C) = 0.01f;
        *(s32 *)(state + 0x50) = a5;
        first = rand_range_mp_us(0.0523598827f, 0.104719765f);
        *(float *)(state + 0x10) = first;
        second = rand_range_mp_us(0.0523598827f, 0.104719765f);
        *(s32 *)(state + 0x4C) = a4;
        *(s32 *)(state + 0x48) = a3;
        *(s32 *)(state + 0x18) = 0;
        *(s32 *)(state + 0x40) = a0;
        *(float *)(state + 0x14) = second;
        *(s32 *)(state + 0x44) = gravity_slot_alloc(object, 0, 1.0f, 1.0f, 1.0f);
        *(s32 *)(object + 0xB8) = a0;
        func_003C7C38_0054C618(object);
    }
    return object;
}
/* localdecomp:end func_L39_0054C618 */
