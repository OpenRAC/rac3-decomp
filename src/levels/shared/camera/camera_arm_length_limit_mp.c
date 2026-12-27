#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L39_0056C250 */
#include "vu0.h"

extern u8 mp_game_camera_heroes[];
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);


/* Recomputes the camera arm vector to a target and limits how it changes: keeps the old length
   when it grew (unless a2 is set), raises very short arms to 0.2, and returns a3 or 1. */
s32 camera_arm_length_limit_mp(struct CameraUpdate *camera, void *target, s32 a2, s32 a3) {
    u8 *p = camera->follow_block;
    struct CameraArmLengthLimitHeroBlock *hero_block = mp_game_camera_heroes + camera->player * 0x460;
    struct Moby *arm = p + 0x180;
    struct CameraArmLengthRecord *w = p + 0x210;
    CameraArmLengthLimitMpData *x = p + 0x60;
    f32 old_length;
    f32 new_length;

    old_length = vec_length(arm);
    vec_sub_ab(p + 0x180, target, p + 0xB0);
    if (w->unk_38 != 0) {
        vec_set_length(arm, arm, arm->scale - w->unk_30);
        return a3;
    }
    new_length = vec_length(arm);
    if (__builtin_fabsf(((CameraArmLengthLimitHeroBlockUnk134 *)hero_block->unk_134)->unk_100) > 0.05f && a3 != 0) {
        w->unk_34 = 0x719;
        new_length -= 0.09f;
    }
    if (a2 == 0 && hero_block->unk_104 != 2 && old_length < new_length) {
        vec_scale(arm, arm, old_length / new_length);
        w->unk_30 = arm->scale - old_length;
        return a3;
    }
    if (new_length < 0.2f) {
        if (new_length <= 0.0001f) {
            vec_set_length(arm, x->unk_E0 + 0xC0, -0.2f);
        } else {
            vec_scale(arm, arm, 0.2f / new_length);
        }
        new_length = 0.2f;
    }
    w->unk_30 = arm->scale - new_length;
    return 1;
}
/* localdecomp:end func_L39_0056C250 */
