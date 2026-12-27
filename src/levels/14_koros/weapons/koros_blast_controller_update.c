#include "common.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_00353F00 */
extern u8 D_L14_002B4E60[];
extern u8 camera_transform_koros[];
extern s32 *class_vtable_get(s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
/* Moby update: on the first frame calls the set-up function that class 0x194C exports, then
   rests with no collision and its sounds stopped. State 3 returns to rest after 500 frames.
   While drawn and within 24 units of the camera it probes the ground under it. */
void koros_blast_controller_update(struct Moby *moby) {
    s32 *exports;
    s32 frames;
    switch (moby->state) {
    case 0:
        exports = class_vtable_get(0x194C, 0, 4);
        if (exports != 0) {
            ((void (*)(void *, void *))exports[0])(moby, D_L14_002B4E60);
        }
        goto trans;
    case 3:
        frames = moby->state_time + 1;
        moby->state_time = frames;
        if ((u16)frames < 0x1F5) {
            break;
        }
    trans:
        moby_set_state(moby, 1, -1);
    case 1:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby->mode_flags |= 2;
        break;
    case 2:
        break;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_koros, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_L14_00353F00 */
