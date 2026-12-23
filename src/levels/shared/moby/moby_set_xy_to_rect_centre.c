#include "common.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L40_004EB9F8);

/* localdecomp:start func_L40_004EBA00 */
/* moby_set_xy_to_rect_centre: Puts a moby's x and y at the centre of a rectangle given as x0, y0, x1, y1.
 * @param a0 the moby.
 * @param r the rectangle.
 */
void moby_set_xy_to_rect_centre(u8 *moby, f32 *rect) {
    *(f32 *)(moby + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(moby + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_L40_004EBA00 */
