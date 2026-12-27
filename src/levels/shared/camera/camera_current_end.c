#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003F3698 */

extern struct CameraTransform camera_transform[];

/*
 * Asks the player's current camera object to end: sets its ending flag and clears its asked_for
 * flag.
 */
void camera_current_end(s32 player) {
    struct CameraTransform *camera = &camera_transform[player];
    *(s16 *)&camera->object->unk_7D[1] = 1;
    *(camera->object->unk_7D) = 0;
}
/* localdecomp:end func_L01_003F3698 */
