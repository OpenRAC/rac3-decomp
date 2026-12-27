#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/ui_types.h"


extern PopupUpdateVendorPopupBox vendor_popup_box __attribute__((section(".sdata")));

/* localdecomp:start func_L01_004C1CE0 */
typedef struct {
    s32 text_id;
    u8 pad4[4];
    s32 state;
    u8 padC[4];
    f32 width;
    f32 height;
    s32 buttons;
    s32 show_prompt;
} VendorPopupRequest;
extern VendorPopupRequest vendor_popup_request __attribute__((section(".sdata")));

/* Opens the popup box with the given text, size and buttons, if it is idle. Returns 1 if it
   started opening, 0 if the popup was busy. */
s32 popup_show(s32 text_id, f32 width, f32 height, s32 buttons, s32 show_prompt) {
    if (vendor_popup_request.state == 1) {
        vendor_popup_request.text_id = text_id;
        vendor_popup_request.width = width;
        vendor_popup_request.height = height;
        vendor_popup_request.state = 2;
        vendor_popup_request.buttons = buttons;
        vendor_popup_request.show_prompt = show_prompt;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004C1CE0 */
