#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_00301F98 */
extern vu0_v4 nanotech_orbit_offsets[];
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
/* Writes to out the position of nanotech orb idx: its shared offset turned about the holder's
   axis (and scaled to the orb's radius in state 2), added to the holder's anchor and raised by
   the bob height. */
void nanotech_orb_position(u8 *moby, u8 *out, s32 orb) {
    vu0_v4 offset;
    u8 *pvars;
    u8 *orb_point;
    pvars = *(u8 **)(moby + 104);
    vec_rotate_axis(&offset, &nanotech_orbit_offsets[orb], pvars + 32, *(f32 *)(pvars + 44));
    orb_point = *(u8 **)(pvars + (orb << 2) + 48);

    if (orb_point != 0 && moby[32] == 2)
        vec_set_length(&offset, &offset, *(f32 *)(orb_point + 40));
    vec_add_ba(out, pvars + 16, &offset);
    *(f32 *)(out + 8) += *(f32 *)pvars;
}
/* localdecomp:end func_L01_00301F98 */
