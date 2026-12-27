#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_00396740 */
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Each frame passes the moby's movement since last frame, with its old and new rotation, to the
   record at pvars +0x30, probably so that whatever stands on it is carried along. */
void moby_motion_record_update(struct Moby *moby) {
    struct MobyMotionRecordVars *pvars = moby->pvar;
    vu0_v4 movement;
    if (moby->state == 0) {
        pvars->position = moby->position;
        pvars->rot = moby->rotation;
        moby_set_state(moby, 1, -1);
    }
    vec_sub_ba(&movement, &moby->position, &pvars->position);
    moby_record_motion(pvars->unk_30, &movement, &pvars->rot, &moby->rotation);
    pvars->position = moby->position;
    pvars->rot = moby->rotation;
}
/* localdecomp:end func_L03_00396740 */
