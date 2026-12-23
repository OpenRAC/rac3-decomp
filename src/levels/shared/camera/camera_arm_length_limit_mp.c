#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0056C250 */
#include "vu0.h"

extern u8 mp_game_camera_heroes[];
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);

/* Recomputes the camera arm vector to a target and limits how it changes: keeps the old length
   when it grew (unless a2 is set), raises very short arms to 0.2, and returns a3 or 1. */
s32 camera_arm_length_limit_mp(u8 *camera, void *target, s32 a2, s32 a3) {
    u8 *p = *(u8 **)(camera + 0x70);
    u8 *hero_block = mp_game_camera_heroes + *(s32 *)(camera + 0x94) * 0x460;
    u8 *arm = p + 0x180;
    u8 *w = p + 0x210;
    u8 *x = p + 0x60;
    f32 old_length;
    f32 new_length;

    old_length = vec_length(arm);
    vec_sub_ab(p + 0x180, target, p + 0xB0);
    if (*(s16 *)(w + 0x38) != 0) {
        vec_set_length(arm, arm, *(f32 *)(arm + 0x2C) - *(f32 *)(w + 0x30));
        return a3;
    }
    new_length = vec_length(arm);
    if (__builtin_fabsf(*(f32 *)(*(u8 **)(hero_block + 0x134) + 0x100)) > 0.05f && a3 != 0) {
        *(s16 *)(w + 0x34) = 0x719;
        new_length -= 0.09f;
    }
    if (a2 == 0 && *(s32 *)(hero_block + 0x104) != 2 && old_length < new_length) {
        vec_scale(arm, arm, old_length / new_length);
        *(f32 *)(w + 0x30) = *(f32 *)(arm + 0x2C) - old_length;
        return a3;
    }
    if (new_length < 0.2f) {
        if (new_length <= 0.0001f) {
            vec_set_length(arm, *(u8 **)(x + 0xE0) + 0xC0, -0.2f);
        } else {
            vec_scale(arm, arm, 0.2f / new_length);
        }
        new_length = 0.2f;
    }
    *(f32 *)(w + 0x30) = *(f32 *)(arm + 0x2C) - new_length;
    return 1;
}
/* localdecomp:end func_L39_0056C250 */
