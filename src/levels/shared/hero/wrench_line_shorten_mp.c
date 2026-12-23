#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0055B418 */
/* `wrench_line_shorten_mp`: exact except the 2 nops retail pads before div.s (divs_nops table has no level support: config/levels has no divs_nops.txt)
   Size 188, 15 places (shared/L39_0055B418.c), flags file line has -mno-split-addresses; checked with --as ps2as (14 diff = the 2 nops + shift)
   Draft is the full body; if levels get a divs_nops mechanism it should match as is. */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
/* Shortens a wrench hit vector by its angle off the hero's facing: full length straight ahead,
   falling evenly to 70% at 105 degrees and beyond. */
void wrench_line_shorten_mp(u8 *ratchet, f32 *offset) {
    f32 angle_off = angle_between(*(f32 *)(ratchet + 0xB8), fast_atan2(offset[0], offset[1]));
    if (1.8325957f < angle_off) {
        angle_off = 1.8325957f;
    }
    vec_set_length(offset, offset, vec_length(offset) * ((1.8325957f - angle_off) / 1.8325957f * 0.3f + 0.7f));
}
/* localdecomp:end func_L39_0055B418 */
