#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/starship_phoenix_records.h"


/* localdecomp:start func_L03_0032CE38 */
/* m2c3 */
void *camera_volume_add(s32, s32);              /* extern */
void camera_volume_remove(s32, void *);             /* extern */

/* Keeps a camera volume claimed, with its three settings, while the course is in states 5 to 8,
   and frees it otherwise. */
void vr_course_camera_update(struct Moby *moby) {
    struct VrCourseVars *vars;
    struct CameraZoneVolume *volume;
    struct CameraZoneVolume *old_volume;

    vars = (moby->pvar);
    if ((u32) ((moby->state) - 5) < 4U) {
        volume = (vars->volume);
        if (volume == 0) {
            (vars->volume) = camera_volume_add(0, 5);
            return;
        }
        (volume->volume) = 8.0f;
        (((struct VrCourseCameraVolume *)vars->volume)->unk_04) = 4.0f;
        (((struct VrCourseCameraVolume *)vars->volume)->unk_08) = 1.0f;
        return;
    }
    old_volume = (vars->volume);
    if (old_volume != 0) {
        camera_volume_remove(0, old_volume);
        (vars->volume) = 0;
    }
}
/* localdecomp:end func_L03_0032CE38 */
