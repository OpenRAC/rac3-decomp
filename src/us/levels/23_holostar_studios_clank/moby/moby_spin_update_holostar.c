#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `moby_spin_update_holostar`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
/* localdecomp:start func_L23_003A41F0 */
extern f32 angle_add_us(f32, f32);
extern f32 angle_wrap_us(f32);

/*
 * Steps a spinning moby: on its first run converts a rate to radians per frame and the start angle
 * to a heading, then advances the heading by that rate with angle_add_us each frame.
 */
void moby_spin_update_holostar_us(struct Moby *a0) {
    struct MobySpinUpdateHolostarVars *s = a0->pvar;
    if (a0->state == 0) {
        s->angle = s->angle * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        a0->rotation.z = angle_wrap_us(s->unk_04 * DEG_TO_RAD(1.0f));
        a0->state = 1;
    }
    a0->rotation.z = angle_add_us(a0->rotation.z, s->angle);
}
/* localdecomp:end func_L23_003A41F0 */
