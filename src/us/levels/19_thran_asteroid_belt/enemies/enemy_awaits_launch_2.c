#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_003C2388 (src/levels/19_thran_asteroid_belt/L19_003C0938.c). */
#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"

/* localdecomp:start func_L19_003C0500 */
extern s32 func_0037E1D8(s32);
extern void moby_set_state(void *, s32, s32);
extern f32 D_L19_001DE878_003C0500;
__asm__(".extern D_L19_001DE878_003C0500, 4");
extern f32 D_L19_001DE87C_003C0500;
__asm__(".extern D_L19_001DE87C_003C0500, 4");

void launched_enemy_init_us(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    f32 a, b;

    p[0x58] = 10;
    p[0x5A] = 2;
    *(f32 *)(p + 0x40) = 0.3f;
    p[0x39] = 1;
    p[0x3E] = 1;
    p[0x3F] = 1;
    p[0x60] = 0;
    if (*(s16 *)(p + 0x34) == 0) {
        *(f32 *)(p + 0x30) = 1.0f;
        *(u16 *)(p + 0x34) = 1;
    }
    b = D_L19_001DE87C_003C0500;
    a = D_L19_001DE878_003C0500;
    p[0x170] = 16;
    *(f32 *)(p + 0x70) = a;
    *(f32 *)(p + 0x74) = a;
    *(f32 *)(p + 0xA4) = b;
    *(f32 *)(p + 0x78) = 0.5f;
    *(f32 *)(p + 0x7C) = 1.0f;
    *(f32 *)(p + 0x80) = 1.553343f;
    *(f32 *)(p + 0xA0) = 0.17453292f;
    *(f32 *)(p + 0x9C) = 0.00272222236f;
    *(f32 *)(p + 0x190) = a;
    *(f32 *)(p + 0x194) = a;
    *(f32 *)(p + 0x19C) = 0.15f;
    p[0x1D7] = 1;
    if (func_0037E1D8(3)) {
        p[0x176] = 17;
        p[0x1D3] = 14;
        p[0x1D2] = 7;
    } else {
        p[0x176] = 18;
        p[0x1D3] = 16;
        p[0x1D2] = 7;
    }
    p[0x171] = 16;
    p[0x1CC] = 8;
    p[0x1CD] = 17;
    p[0x1DB] = 22;
    *(f32 *)(p + 0x1B8) = 0.1f;
    *(f32 *)(p + 0x1BC) = 1.0f;
    *(f32 *)(p + 0x17C) = 0.25f;
    *(f32 *)(p + 0x180) = 0.020833334f;
    *(f32 *)(p + 0x184) = 0.00416666688f;
    *(f32 *)(p + 0x188) = 0.0069444445f;
    *(f32 *)(p + 0x18C) = 0.000555555569f;
    p[0x1A9] = 1;
    p[0x1DA] = 0;
    p[0x1D8] = 0;
    *(f32 *)(p + 0x1A0) = *(f32 *)(m + 0x18) - 10.0f;
    *(s16 *)(p + 0x414) = 0;
    *(s16 *)(p + 0x416) = 0;
    *(s32 *)(p + 0x418) = 0;
    *(s32 *)(p + 0x41C) = 0;
    *(s32 *)(p + 0x448) = 0;
    *(s32 *)(p + 0x44C) = 0;
    *(s32 *)(p + 0x438) = 0;
    *(u128_t *)(p + 0x460) = *(u128_t *)(m + 0x10);
    *(u128_t *)(p + 0x470) = *(u128_t *)(m + 0x10);
    if (!func_0037E1D8(3)) {
        *(u16 *)(m + 0x34) |= 0x8000;
    }
    if (*(s32 *)(p + 0x440)) {
        moby_set_state(m, 2, 2);
    } else if (*(s32 *)(p + 0x444)) {
        moby_set_state(m, 1, 1);
    } else if (*(s32 *)(p + 0x434)) {
        moby_set_state(m, 7, 4);
    } else {
        moby_set_state(m, 6, 4);
    }
}
/* localdecomp:end func_L19_003C0500 */
