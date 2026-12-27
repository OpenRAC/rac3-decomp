#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_effects_records.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `camera_arm_length_limit_mp`. Constants changed from PAL to NTSC-U: 1817 ->
 * 2180; 0.09 -> 0.075.
 */
/* localdecomp:start func_L39_0056B560 */
#include "vu0.h"

extern u8 mp_game_camera_heroes_us[];
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);


/* Computes a clamped offset vector in the hero's data from a1 minus the stored point, limiting its
 * length (minimum 0.2) and storing the remaining slack; returns a3 when the length is kept below
 * the limit, else 1. */
s32 camera_arm_length_limit_mp_us(struct CameraArmLengthLimitRecord *a0, void *a1, s32 a2, s32 a3) {
    u8 *p = a0->follow_block;
    struct CameraArmLengthLimitHeroBlock *e = mp_game_camera_heroes_us + a0->player * 0x460;
    struct DebrisBallStepRecord *v = p + 0x180;
    struct CameraArmLengthRecord *w = p + 0x210;
    CameraArmLengthLimitMpData *x = p + 0x60;
    f32 len;
    f32 d;

    len = vec_length_us(v);
    vec_sub_ab(p + 0x180, a1, p + 0xB0);
    if (w->unk_38 != 0) {
        vec_set_length_us(v, v, v->unk_2C - w->unk_30);
        return a3;
    }
    d = vec_length_us(v);
    if (__builtin_fabsf(((CameraArmLengthLimitHeroBlockUnk134 *)e->unk_134)->unk_100) > 0.05f && a3 != 0) {
        w->unk_34 = 0x884;
        d -= 0.075000003f;
    }
    if (a2 == 0 && e->unk_104 != 2 && len < d) {
        vec_scale_us(v, v, len / d);
        w->unk_30 = v->unk_2C - len;
        return a3;
    }
    if (d < 0.2f) {
        if (d <= 0.0001f) {
            vec_set_length_us(v, x->unk_E0 + 0xC0, -0.2f);
        } else {
            vec_scale_us(v, v, 0.2f / d);
        }
        d = 0.2f;
    }
    w->unk_30 = v->unk_2C - d;
    return 1;
}
/* localdecomp:end func_L39_0056B560 */
