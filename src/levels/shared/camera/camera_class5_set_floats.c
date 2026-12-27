#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L04_003FDBF0 */

extern struct CameraTransform camera_transform_marcadia[];
extern u8 *camera_find_by_class(s32 a0, s32 a1);

/* Sets two floats in the variables of a viewport's class 5 camera, using the current camera if
   it already is one. */
void camera_class5_set_floats(s32 viewport, f32 value_a, f32 value_b) {
    struct CameraTransform *camera_state = &camera_transform_marcadia[viewport];
    struct CameraScriptedRecord *camera;

    if (camera_state->object->unk_86 != 5) {
        camera = camera_find_by_class(viewport, 5);
    } else {
        camera = camera_state->object;
    }
    camera = ((u8 *)camera->camera_data) + 224;
    camera->from.y = value_a;
    camera->from.z = value_b;
}
/* localdecomp:end func_L04_003FDBF0 */
