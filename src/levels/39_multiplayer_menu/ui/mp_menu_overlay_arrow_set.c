#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0068A8F8 */
s32 gui_element_set_position(s32, f32, f32);
s32 gui_model_set_frame(s32, f32);
s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_size(s32, f32, f32);
extern u8 mp_menu_frame_elements[];

/*
 * Places an arrow of the frame and sets its color, size and angle. Shows overlay element number
 * arg0 (0 to 5, ids 0x94 and up of the shared frame) at (fparg0, fparg1) with size (fparg2,
 * fparg3), colour arg1 and angle fparg4.
 */
void mp_menu_overlay_arrow_set(s32 index, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 angle) {
    s32 *element;

    element = ((index + 0x94) * 4) + mp_menu_frame_elements;
    gui_element_set_flags(*element, 1, 1);
    gui_element_set_colour(*element, colour);
    gui_element_set_position(*element, x, y);
    gui_element_set_size(*element, width, height);
    gui_model_set_frame(*element, angle);
}
/* localdecomp:end func_L39_0068A8F8 */

/* localdecomp:start func_L39_0068A9B8 */
s32 gui_element_set_flags(s32, s32, s32);

/*
 * Shows the parts of the menu frame again, with or without the title bar. Resets the shared frame
 * for a new screen: hides every shared element (ids 0 to 14 are shown according to arg0 (the six
 * title bar pieces when it is non-zero, the others when it is 0), ids 20 to 151 hidden), and then
 * shows the two backdrop strips (ids 4 and 5).
 */
void mp_menu_frame_reset(s32 with_title_bar) {
    struct MpMenuFrameElement *ids = (struct MpMenuFrameElement *)mp_menu_frame_elements;
    struct MpMenuFrameElement *frame_ids;
    s32 i;
    gui_element_set_flags(ids->element_id_3C, 1, 0);
    for (i = 0; i < 15; i++) {
        gui_element_set_flags(((s32 *)ids)[i], 1, (i < 6 && with_title_bar != 0) || (i >= 6 && with_title_bar == 0));
    }
    for (i = 20; i < 152; i++) {
        gui_element_set_flags(((s32 *)mp_menu_frame_elements)[i], 1, 0);
    }
    frame_ids = (struct MpMenuFrameElement *)mp_menu_frame_elements;
    gui_element_set_flags(frame_ids->element_id_10, 1, 1);
    gui_element_set_flags(frame_ids->element_id_14, 1, 1);
}
/* localdecomp:end func_L39_0068A9B8 */
