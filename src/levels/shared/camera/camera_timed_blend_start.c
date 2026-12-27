#include "common.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L23_003D8628 */

extern struct CameraTransform camera_transform_holostar[];

/* Starts a timed blend on entry i of `camera_transform_holostar` (probably a camera) unless one is already
   running: records the mode, sets the progress to 1 and the per-frame step to 1 / duration. */
void camera_timed_blend_start(s32 i, s32 mode, f32 duration) {
    struct CameraTransform *entry = &camera_transform_holostar[i];

    if (entry->unk_12C == 0.0f) {
        entry->mode = mode;
        entry->unk_12C = 1.0f;
        entry->rate = 1.0f / duration;
    }
}
/* localdecomp:end func_L23_003D8628 */
