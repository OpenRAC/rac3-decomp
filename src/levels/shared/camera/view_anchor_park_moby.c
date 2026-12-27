#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_00303E30 */
extern struct CameraTransform camera_transform[];
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 angle_between(f32, f32);

/* Places the moby at the anchor of entry +0xBC in `camera_transform` (probably a per-view camera
   record), then either parks it at (15, 15, 15) or shifts it along that record's axis to the
   record's position; without an anchor it sits at (5, 5, 5). */
void view_anchor_park_moby(struct Moby *moby) {
    vu0_v4 offset, along_vector;
    struct CameraTransform *record = &camera_transform[moby->class_byte];
    f32 along;
    if (record->object) {
        *(vu0_q *)&moby->position = *(vu0_q *)&record->object->unk_10[32];
        vec_sub_ba(&offset, &moby->position, &record->position);
        along = vec3_dot(&offset, record->frame + 0xE0);
        vec_scale(&along_vector, record->frame + 0xE0, along);
        vec_sub_ab(&offset, &offset, &along_vector);
        if (fabs_asm(along) < 2.5f) {
            if (vec_length(&offset) < 0.1f || angle_between(record->unk_1A8, record->yaw) < 2.3561945f || record->unk_260 < 0.0020000001f) {
                moby->position.z = 15.0f;
                moby->position.y = 15.0f;
                moby->position.x = 15.0f;
            } else {
                along = vec3_dot(&moby->position, record->frame + 0xE0);
                vec_scale(&along_vector, record->frame + 0xE0, along);
                vec_sub_ba(&offset, &moby->position, &along_vector);
                along = vec3_dot(&record->position, record->frame + 0xE0);
                vec_scale(&along_vector, record->frame + 0xE0, along);
                vec_add_ab(&moby->position, &offset, &along_vector);
            }
        }
    } else {
        moby->position.z = 5.0f;
        moby->position.y = 5.0f;
        moby->position.x = 5.0f;
    }
}
/* localdecomp:end func_L01_00303E30 */
