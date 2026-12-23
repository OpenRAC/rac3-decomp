#include "common.h"

/* localdecomp:start func_L39_005CBE30 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_003CD108(s32);
extern u32 func_L01_00448CC0(f32, f32, f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_0019D510(void);
extern u8 *D_L39_00296848 __attribute__((section(".data")));

/* Spawns a type 42 particle with a random one of eight textures; kinds below 5 get a random size
   and lifetime, others fixed ones. */
u8 *func_L39_005CBE30(void *position, void *velocity, u8 kind, s32 user_arg) {
    u8 *particle = func_003CD108(0x2A);
    u8 *data;
    f32 random_turn;
    if (particle) {
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        data = particle + 0x20;
        *(u128_t *)(particle + 0x20) = *(u128_t *)velocity;
        *(u32 *)(particle + 4) = func_L01_00448CC0(0.7f, 0.7f, 0.7f, 0.08f);
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        random_turn = func_L39_005B4410(0.0f, 1.0f);
        *(f32 *)(data + 0x10) = random_turn;
        particle[8] = (s32)(random_turn * 256.0f);
        particle[2] = D_L39_00296848[func_0019D510() & 7];
        data[0x18] = kind;
        *(s16 *)(data + 0x14) = 0;
        *(s16 *)(data + 0x16) = 0;
        if (kind < 5) {
            *(f32 *)(particle + 0xC) = func_L39_005B4410(7000.0f, 10000.0f);
            *(s16 *)(particle + 0xA) = 15 - func_0019D510() % 12;
        } else {
            *(s16 *)(particle + 0xA) = 15;
            *(f32 *)(particle + 0xC) = 10000.0f;
        }
        *(s32 *)(data + 0x1C) = user_arg;
    }
    return particle;
}
/* localdecomp:end func_L39_005CBE30 */
