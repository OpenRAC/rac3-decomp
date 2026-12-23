#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0056C250 (src/levels/shared/L39_0056C250.c): 1817 -> 2180; 0.09 -> 0.075 */
/* localdecomp:start func_L39_0056B560 */
#include "vu0.h"

extern u8 mp_game_camera_heroes_us[];
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);

/* Computes a clamped offset vector in the hero's data from a1 minus the stored point, limiting its
 * length (minimum 0.2) and storing the remaining slack; returns a3 when the length is kept below
 * the limit, else 1. */
s32 camera_arm_length_limit_mp_us(u8 *a0, void *a1, s32 a2, s32 a3) {
    u8 *p = *(u8 **)(a0 + 0x70);
    u8 *e = mp_game_camera_heroes_us + *(s32 *)(a0 + 0x94) * 0x460;
    u8 *v = p + 0x180;
    u8 *w = p + 0x210;
    u8 *x = p + 0x60;
    f32 len;
    f32 d;

    len = func_00388770(v);
    vec_sub_ab(p + 0x180, a1, p + 0xB0);
    if (*(s16 *)(w + 0x38) != 0) {
        func_00388830(v, v, *(f32 *)(v + 0x2C) - *(f32 *)(w + 0x30));
        return a3;
    }
    d = func_00388770(v);
    if (__builtin_fabsf(*(f32 *)(*(u8 **)(e + 0x134) + 0x100)) > 0.05f && a3 != 0) {
        *(s16 *)(w + 0x34) = 0x884;
        d -= 0.075000003f;
    }
    if (a2 == 0 && *(s32 *)(e + 0x104) != 2 && len < d) {
        func_003886E8(v, v, len / d);
        *(f32 *)(w + 0x30) = *(f32 *)(v + 0x2C) - len;
        return a3;
    }
    if (d < 0.2f) {
        if (d <= 0.0001f) {
            func_00388830(v, *(u8 **)(x + 0xE0) + 0xC0, -0.2f);
        } else {
            func_003886E8(v, v, 0.2f / d);
        }
        d = 0.2f;
    }
    *(f32 *)(w + 0x30) = *(f32 *)(v + 0x2C) - d;
    return 1;
}
/* localdecomp:end func_L39_0056B560 */
