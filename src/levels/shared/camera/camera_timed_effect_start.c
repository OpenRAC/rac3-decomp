#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003F55D0 */
extern struct CameraViewBlocks camera_view_blocks[];

/*
 * If the player's camera has no timed effect running (+0x13C is zero), starts one: stores a1 and
 * the rates 1 / first_duration and 1 / second_duration (probably the reciprocals of durations in
 * frames).
 */
void camera_timed_effect_start(s32 player, s32 a1, f32 first_duration, f32 second_duration) {
    struct CameraViewBlocks *effect = &camera_view_blocks[player];
    if (effect->unk_DC == 0.0f) {
        effect->unk_E0 = a1;
        effect->unk_DC = 1.0f;
        effect->unk_D4 = 1.0f / first_duration;
        effect->unk_D8 = 1.0f / second_duration;
    }
}
/* localdecomp:end func_L01_003F55D0 */
