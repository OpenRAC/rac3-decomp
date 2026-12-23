#include "common.h"

/* localdecomp:start func_L39_0056C250 */
#include "vu0.h"

extern u8 D_L39_0024DFD0[];
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);

/* Recomputes the camera arm vector to a target and limits how it changes: keeps the old length
   when it grew (unless a2 is set), raises very short arms to 0.2, and returns a3 or 1. */
s32 func_L39_0056C250(u8 *camera, void *target, s32 a2, s32 a3) {
    u8 *p = *(u8 **)(camera + 0x70);
    u8 *hero_block = D_L39_0024DFD0 + *(s32 *)(camera + 0x94) * 0x460;
    u8 *arm = p + 0x180;
    u8 *w = p + 0x210;
    u8 *x = p + 0x60;
    f32 old_length;
    f32 new_length;

    old_length = func_0038CEA8(arm);
    vec_sub_ab(p + 0x180, target, p + 0xB0);
    if (*(s16 *)(w + 0x38) != 0) {
        func_0038CF68(arm, arm, *(f32 *)(arm + 0x2C) - *(f32 *)(w + 0x30));
        return a3;
    }
    new_length = func_0038CEA8(arm);
    if (__builtin_fabsf(*(f32 *)(*(u8 **)(hero_block + 0x134) + 0x100)) > 0.05f && a3 != 0) {
        *(s16 *)(w + 0x34) = 0x719;
        new_length -= 0.09f;
    }
    if (a2 == 0 && *(s32 *)(hero_block + 0x104) != 2 && old_length < new_length) {
        func_0038CE20(arm, arm, old_length / new_length);
        *(f32 *)(w + 0x30) = *(f32 *)(arm + 0x2C) - old_length;
        return a3;
    }
    if (new_length < 0.2f) {
        if (new_length <= 0.0001f) {
            func_0038CF68(arm, *(u8 **)(x + 0xE0) + 0xC0, -0.2f);
        } else {
            func_0038CE20(arm, arm, 0.2f / new_length);
        }
        new_length = 0.2f;
    }
    *(f32 *)(w + 0x30) = *(f32 *)(arm + 0x2C) - new_length;
    return 1;
}
/* localdecomp:end func_L39_0056C250 */
