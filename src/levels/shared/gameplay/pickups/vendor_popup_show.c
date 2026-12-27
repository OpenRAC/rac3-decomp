#include "common.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_004C1D38 */
extern s32 popup_show(s32 id, f32 x, f32 y, s32 a, s32 b);
/* Opens the popup with a vendor message, choosing the box size for the text id; 0x1B8 and 0x17F4
   take no button and show no prompt. Returns what `popup_show` returns. */
s32 vendor_popup_show(s32 text_id) {
    if (text_id == 0x1B8 || text_id == 0x17F4) {
        return popup_show(text_id, 0.65f, 0.25f, 0, 0);
    } else if (text_id == 0x17FD) {
        return popup_show(0x17FD, 0.65f, 0.13f, 0x40, 1);
    } else if (text_id == 0x1804) {
        return popup_show(0x1804, 0.65f, 0.16f, 0x40, 1);
    } else if (text_id == 0x1803) {
        return popup_show(0x1803, 0.65f, 0.16f, 0x40, 1);
    } else if (text_id == 0x1802) {
        return popup_show(0x1802, 0.65f, 0.16f, 0x40, 1);
    } else if (text_id == 0x17F7) {
        return popup_show(0x17F7, 0.65f, 0.32f, 0x40, 1);
    } else {
        return popup_show(text_id, 0.65f, 0.26f, 0x40, 1);
    }
}
/* localdecomp:end func_L01_004C1D38 */
