#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_0035C9C8 */
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, s32);
extern void camera_volume_fill(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Update for a camera-volume trigger: while the hero is inside the cuboid named in its pvars it
   adds a camera volume and fills it, and removes the volume once the hero leaves. */
void camera_volume_trigger_update_thran(struct Moby *obj) {
    struct CameraVolumeTriggerUpdateThranVars *pvars = obj->pvar;

    switch (obj->state) {
    case 0:
        pvars->unk_28 = 0;
        obj->in_view = 0;
        obj->collision = 0;
        obj->update_dist = 0xFF;
        obj->mode_flags |= 1;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
            if (pvars->unk_28 == 0) {
                s32 volume = camera_volume_add(0, 5);

                pvars->unk_28 = 1;
                pvars->volume = volume;
                camera_volume_fill(obj);
                break;
            }
        } else if (pvars->unk_28 == 0) {
            break;
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) == 0) {
            camera_volume_remove(0, pvars->volume);
            pvars->unk_28 = 0;
        }
        break;
    }
}
/* localdecomp:end func_L19_0035C9C8 */
