#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"

extern void moby_pack_render_fields_us(struct Moby *, s32, s32, s32, s32);

/* localdecomp:start func_L03_003AC560 */
extern f32 angle_add_us(f32, f32);
extern s32 PulseColor(s32, s32, f32);

/* Advances a phase angle in the moby's state block and recolours two render commands with
 * PulseColor from the two given colours and that phase. */
void ring_game_pulse_ring_us(struct Moby *a0, s32 a1, s32 a2) {
    struct RingGameVars *pv = a0->pvar;
    f32 x = angle_add_us(pv->phase, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    pv->phase = x;
    moby_pack_render_fields_us((struct Moby *)pv->ring, PulseColor(a1, a2, x), 14, 14, 14);
    moby_pack_render_fields_us(pv->moby, PulseColor(a1, a2, pv->phase), 14, 14, 14);
}
/* localdecomp:end func_L03_003AC560 */
