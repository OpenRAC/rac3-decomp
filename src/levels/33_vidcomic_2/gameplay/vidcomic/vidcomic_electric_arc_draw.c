#include "common.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L33_003AF628 */
__asm__(".extern D_L33_001E2190, 16");
extern void vidcomic_electric_arc_animate(void *);
extern void curve_handles_wobble(void *, void *);
extern void jagged_curve_draw(void *, void *);
extern char vidcomic_electric_arc_style;

/* Draw callback of the electric arc: animates it, then wobbles and draws the jagged curve. */
void vidcomic_electric_arc_draw(struct Moby *moby) {
    char *curve = moby->pvar;
    vidcomic_electric_arc_animate(moby);
    curve += 0x30;
    curve_handles_wobble(curve, &vidcomic_electric_arc_style);
    jagged_curve_draw(curve, &vidcomic_electric_arc_style);
}
/* localdecomp:end func_L33_003AF628 */
