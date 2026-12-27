#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L34_003BB648 */


extern struct Hero hero;
extern s16 D_001A4DC0[];
extern DropOnceObjectUpdateVidcomicView D_L34_001E2440;
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 fabsf(f32);

/* Update of an object that drops once: when the hero is in its cuboid and at least 2.5 away in
   x, it falls with rising speed to its target height, plays a sound and probably shakes the
   camera. */
void drop_once_object_update_vidcomic_3(struct Moby *moby) {
    struct DropOnceObjectVars *pvars = moby->pvar;

    switch (moby->state) {
    case 0:
        if (point_in_cuboid(&hero.pos, pvars->cuboid, 0) && hero.ground_frames != 0
            && fabsf(moby->position.x - hero.pos.x) > 2.5f) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        D_001A4DC0[0] = 2;
        pvars->fall_speed += 0.016f;
        moby->position.z -= pvars->fall_speed;
        if (moby->position.z < pvars->floor_z) {
            moby_play_sound(0, 0, moby);
            D_L34_001E2440.unk_40 = 0.07f;
            D_L34_001E2440.unk_48 = 31;
            D_L34_001E2440.unk_2C = 0;
            moby->position.z = pvars->floor_z;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L34_003BB648 */
