#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"

/* localdecomp:start func_L22_003E94D8 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern void moby_record_motion(void *, void *, void *, void *);
/* Takes a point 0.12 units behind the moby along its matrix row at +0xD0 and passes that offset
   and the moby's rotation to `moby_record_motion` on pvars +0x30. */
void conveyor_record_motion_mylon(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 point[4];
    f32 offset[4];
    vec_set_length(point, moby + 0xD0, -0.120000005f);
    vec_add_ba(point, point, moby + 0x10);
    vec_sub_ba(offset, point, moby + 0x10);
    moby_record_motion(pvars + 0x30, offset, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L22_003E94D8 */
