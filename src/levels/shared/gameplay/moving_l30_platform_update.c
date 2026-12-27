#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00343398 */
#include "vu0.h"
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter;
extern void vidcomic_platform_init(struct Moby *);
extern void vidcomic_vanishing_platform_update(struct Moby *);
extern void vidcomic_rocket_platform_update(struct Moby *);
extern void vidcomic_shuttle_platform_update(struct Moby *);
extern void moby_empty_update_8(struct Moby *);
extern void vidcomic_timed_platform_update(struct Moby *);
extern void vidcomic_conveyor_platform_update(struct Moby *);
extern void vidcomic_platform_step_sound(struct Moby *);
extern void vidcomic_platform_post_update(struct Moby *);
extern void moby_record_motion(void *, void *, void *, void *);
/* Update function of a moving platform: initializes it in state 0, runs the movement mode
   selected in its pvars, applies the new position and carries whatever rides on it. */
void moving_l30_platform_update(struct Moby *moby) {
    struct VidcomicVars *pvars = moby->pvar;
    vu0_v4 previous_pos;
    vu0_v4 previous_rotation;
    vu0_v4 delta;
    if (moby->state == 0) {
        vidcomic_platform_init(moby);
    }
    previous_pos = pvars->position;
    if (pvars->unk_1B1 != 0 && pvars->unk_19C == 0) {
        pvars->unk_188 = -frame_counter;
    }
    previous_rotation = moby->rotation;
    switch (pvars->state) {
    case 0:
        vidcomic_vanishing_platform_update(moby);
        break;
    case 1:
        vidcomic_rocket_platform_update(moby);
        break;
    case 2:
        vidcomic_shuttle_platform_update(moby);
        break;
    case 3:
        moby_empty_update_8(moby);
        break;
    case 4:
        vidcomic_timed_platform_update(moby);
        break;
    case 5:
        vidcomic_conveyor_platform_update(moby);
        break;
    case 6:
        vidcomic_platform_step_sound(moby);
        break;
    }
    vidcomic_platform_post_update(moby);
    vec_sub_ab(&delta, &pvars->position, &previous_pos);
    if (pvars->state != 6 || pvars->unk_1B1 == 0) {
        moby_record_motion(pvars->unk_30, &delta, &previous_rotation, &moby->rotation);
    }
}
/* localdecomp:end func_L30_00343398 */
