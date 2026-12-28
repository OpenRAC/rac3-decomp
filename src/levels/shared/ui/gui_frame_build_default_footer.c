#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004980C0 */
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Builds a GUI frame with gui_frame_build using the fixed footer strings 0x124 (left) and 0x177
   (right). A frame angle passed in f12 goes straight through. */
void gui_frame_build_default_footer(s32 layer, s32 root_id, s32 image33_id, s32 image34_id, s32 image35_id, s32 image36_id, s32 panel_id, s32 title_id, s32 border_id, s32 title, s32 left_id, s32 right_id) {
    gui_frame_build(layer, root_id, image33_id, image34_id, image35_id, image36_id, panel_id, title_id, border_id, title, left_id, ASIA_OR(0x1FE1, 0x124), right_id, 0x177);
}
/* localdecomp:end func_L01_004980C0 */
