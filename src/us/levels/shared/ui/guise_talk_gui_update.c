#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L22_003B6840 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 func_0037DF98(s32);
extern void text_wrap_to_buffer_us(s32);

/* Per-frame menu or help update: according to the moby's state, sets flags on a set of
 * `gui_element_set_flags` elements and shows a text from text_get via `text_wrap_to_buffer_us`. */
void guise_talk_gui_update(u8 *a0) {
    u8 *p;
    s32 i;

    p = *(u8 **)(a0 + 0x68);
    if (a0[0x20] == 0x14 || a0[0x20] == 0x12 || a0[0x20] == 0x13) {
        gui_element_set_flags(0x120094, 1, 0);
        text_wrap_to_buffer_us(func_0037DF98(0x15F3));
    } else if (a0[0x20] == 0x15) {
        gui_element_set_flags(0x12008E, 1, 0);
        gui_element_set_flags(0x12008D, 1, 0);
        for (i = 0; i < 0x10; i++) {
            gui_element_set_flags(0x120044 + i, 1, 0);
            gui_element_set_flags(0x120055 + i, 1, 0);
            gui_element_set_flags(0x120066 + i, 1, 0);
            gui_element_set_flags(0x120077 + i, 1, 0);
            gui_element_set_flags(0x120000 + i, 1, 0);
            gui_element_set_flags(0x120011 + i, 1, 0);
            gui_element_set_flags(0x120022 + i, 1, 0);
            gui_element_set_flags(0x120033 + i, 1, 0);
        }
        gui_element_set_flags(0x120094, 1, 1);
    } else if (a0[0x20] == 0x17 || a0[0x20] == 0x1A) {
        gui_element_set_flags(0x12008E, 1, 1);
        gui_element_set_flags(0x12008D, 1, 0);
        text_wrap_to_buffer_us(func_0037DF98(*(s32 *)(p + 0x4AC)));
    } else if (a0[0x20] == 0x16) {
        gui_element_set_flags(0x12008E, 1, 0);
        gui_element_set_flags(0x12008D, 1, 1);
        if (*(u16 *)(a0 + 0x96) >= 0x1F) {
            gui_element_set_flags(0x120094, 1, 0);
        }
        text_wrap_to_buffer_us(func_0037DF98(*(s32 *)(p + 0x4AC)));
    } else if (a0[0x20] == 0x18 || a0[0x20] == 0x19) {
        gui_element_set_flags(0x120094, 1, 0);
        text_wrap_to_buffer_us(func_0037DF98(*(s32 *)(p + 0x4AC)));
    }
}
/* localdecomp:end func_L22_003B6840 */
