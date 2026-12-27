#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L01_004C17E8 */
extern PopupUpdateVendorPopupBox vendor_popup_box __attribute__((section(".sdata")));

/* Sets up the popup box: records the GUI ids of its text, button prompt and frame pieces and the
   frame's padding, and puts it in the idle state (1). */
void popup_init(s32 text_element, s32 prompt_element, s32 panel_element, s32 frame_element, s32 border_element, s32 extra_element, f32 padding) {
    vendor_popup_box.a = text_element;
    vendor_popup_box.c = panel_element;
    vendor_popup_box.d = frame_element;
    vendor_popup_box.e = border_element;
    vendor_popup_box.f = extra_element;
    vendor_popup_box.b = prompt_element;
    vendor_popup_box.g = padding;
    vendor_popup_box.state = 1;
}
/* localdecomp:end func_L01_004C17E8 */
