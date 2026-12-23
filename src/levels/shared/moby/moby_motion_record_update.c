#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_00396740 */
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Each frame passes the moby's movement since last frame, with its old and new rotation, to the
   record at pvars +0x30, probably so that whatever stands on it is carried along. */
void moby_motion_record_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 movement;
    if (moby[0x20] == 0) {
        *(vu0_q *)(pvars + 0x70) = *(vu0_q *)(moby + 0x10);
        *(vu0_q *)(pvars + 0x80) = *(vu0_q *)(moby + 0xF0);
        moby_set_state(moby, 1, -1);
    }
    vec_sub_ba(&movement, moby + 0x10, pvars + 0x70);
    moby_record_motion(pvars + 0x30, &movement, pvars + 0x80, moby + 0xF0);
    *(vu0_q *)(pvars + 0x70) = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(pvars + 0x80) = *(vu0_q *)(moby + 0xF0);
}
/* localdecomp:end func_L03_00396740 */
