#include "common.h"

/* localdecomp:start func_L39_0068A8F8 */
/*
 * mp_menu_overlay_arrow_set: Shows overlay element number arg0 (0 to 5, ids 0x94 and up of the
 * shared frame) at (fparg0, fparg1) with size (fparg2, fparg3), colour arg1 and angle fparg4.
 */
s32 func_L01_00516470(s32, f32, f32);
s32 func_L01_005169C8(s32, f32);
s32 func_L01_00516AA0(s32, s32, s32);
s32 func_L01_005170B8(s32, s32);
s32 func_L01_00517538(s32, f32, f32);
extern u8 D_L39_003D2880[];

void func_L39_0068A8F8(s32 index, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 angle) {
    s32 *element;

    element = ((index + 0x94) * 4) + D_L39_003D2880;
    func_L01_00516AA0(*element, 1, 1);
    func_L01_005170B8(*element, colour);
    func_L01_00516470(*element, x, y);
    func_L01_00517538(*element, width, height);
    func_L01_005169C8(*element, angle);
}
/* localdecomp:end func_L39_0068A8F8 */

/* localdecomp:start func_L39_0068A9B8 */
/*
 * mp_menu_frame_reset: Resets the shared frame for a new screen: hides every shared element
 * (ids 0 to 14 are shown according to arg0 (the six title bar pieces when it is non-zero, the
 * others when it is 0), ids 20 to 151 hidden), and then shows the two backdrop strips (ids 4
 * and 5).
 */
s32 func_L01_00516AA0(s32, s32, s32);
extern u8 D_L39_003D2880[];

void func_L39_0068A9B8(s32 with_title_bar) {
    s32 *ids = (s32 *)D_L39_003D2880;
    s32 *frame_ids;
    s32 i;
    func_L01_00516AA0(ids[15], 1, 0);
    for (i = 0; i < 15; i++) {
        func_L01_00516AA0(ids[i], 1, (i < 6 && with_title_bar != 0) || (i >= 6 && with_title_bar == 0));
    }
    for (i = 20; i < 152; i++) {
        func_L01_00516AA0(((s32 *)D_L39_003D2880)[i], 1, 0);
    }
    frame_ids = (s32 *)D_L39_003D2880;
    func_L01_00516AA0(frame_ids[4], 1, 1);
    func_L01_00516AA0(frame_ids[5], 1, 1);
}
/* localdecomp:end func_L39_0068A9B8 */
