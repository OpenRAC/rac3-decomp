#include "common.h"
#include "names/levels/shared.h"


/* localdecomp:start func_L01_0051E108 */
/* Sets the element's position to the center of a rectangle given as left, top, right, bottom. */
void gui_l01_frame_center_in(u8 *element, f32 *rect) {
    *(f32 *)(element + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(element + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_L01_0051E108 */
