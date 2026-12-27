#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

LINKER_REMNANT("asm/levels", func_L40_004EB9F8);

/* localdecomp:start func_L40_004EBA00 */
/*
 * Puts a moby's x and y at the centre of a rectangle given as x0, y0, x1, y1.
 * @param a0 the moby.
 * @param r the rectangle.
 */
void moby_set_xy_to_rect_centre(struct Moby *moby, f32 *rect) {
    moby->position.x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    moby->position.y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_L40_004EBA00 */
