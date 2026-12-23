#include "common.h"

/* localdecomp:start func_L39_0055B418 */
/* func_L39_0055B418: exact except the 2 nops retail pads before div.s (divs_nops table has no level support: config/levels has no divs_nops.txt)
   Size 188, 15 places (shared/L39_0055B418.c), flags file line has -mno-split-addresses; checked with --as ps2as (14 diff = the 2 nops + shift)
   Draft is the full body; if levels get a divs_nops mechanism it should match as is. */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
/* Shortens a wrench hit vector by its angle off the hero's facing: full length straight ahead,
   falling evenly to 70% at 105 degrees and beyond. */
void func_L39_0055B418(u8 *hero, f32 *offset) {
    f32 angle_off = func_0038DBA0(*(f32 *)(hero + 0xB8), func_0038D160(offset[0], offset[1]));
    if (1.8325957f < angle_off) {
        angle_off = 1.8325957f;
    }
    func_0038CF68(offset, offset, func_0038CEA8(offset) * ((1.8325957f - angle_off) / 1.8325957f * 0.3f + 0.7f));
}
/* localdecomp:end func_L39_0055B418 */
