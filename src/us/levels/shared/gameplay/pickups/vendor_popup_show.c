#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `vendor_popup_show`. Constants changed from PAL to NTSC-U: 6141 -> 6140; 6148
 * -> 6144; 6147 -> 6143; 6146 -> 6142.
 */
/* localdecomp:start func_L01_004BE190 */
extern f32 popup_text_down;
__asm__(".extern popup_text_down, 4");
extern s32 popup_show(s32 id, f32 x, f32 y, s32 a, s32 b);
/* Opens the popup with a vendor message, choosing the box size for the text id; 0x1B8 and 0x17F4
   take no button and show no prompt. Returns what `popup_show` returns. */
s32 vendor_popup_show_us(s32 id) {
    if (id == 0x1B8 || id == 0x17F4 ASIA_ONLY(|| id == 0x1B90)) {
        return popup_show(id, 0.65f, ASIA_ONLY(popup_text_down +) 0.25f, 0, 0);
    } else if (id == 0x17FC) {
        return popup_show(0x17FC, 0.65f, ASIA_ONLY(popup_text_down +) 0.13f, ASIA_OR(0x60, 0x40), 1);
    } else if (id == 0x1800) {
        return popup_show(0x1800, 0.65f, ASIA_ONLY(popup_text_down +) 0.16f, ASIA_OR(0x60, 0x40), 1);
    } else if (id == 0x17FF) {
        return popup_show(0x17FF, 0.65f, ASIA_ONLY(popup_text_down +) 0.16f, ASIA_OR(0x60, 0x40), 1);
    } else if (id == 0x17FE) {
        return popup_show(0x17FE, 0.65f, ASIA_ONLY(popup_text_down +) 0.16f, ASIA_OR(0x60, 0x40), 1);
    } else if (id == 0x17F7) {
        return popup_show(0x17F7, 0.65f, ASIA_ONLY(popup_text_down +) 0.32f, ASIA_OR(0x60, 0x40), 1);
    } else {
        return popup_show(id, 0.65f, ASIA_ONLY(popup_text_down +) 0.26f, ASIA_OR(0x60, 0x40), 1);
    }
}
/* localdecomp:end func_L01_004BE190 */
