#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L22_003B6840 */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 text_get_us(s32);
extern void text_wrap_to_buffer_us(s32);

/* Per-frame menu or help update: according to the moby's state, sets flags on a set of
 * `gui_element_set_flags` elements and shows a text from text_get via `text_wrap_to_buffer_us`. */
void guise_talk_gui_update_us(struct Moby *a0) {
    struct GuiseTalkerVars *p;
    s32 i;

    p = a0->pvar;
    if (a0->state == 0x14 || a0->state == 0x12 || a0->state == 0x13) {
        gui_element_set_flags(0x120094, 1, 0);
        text_wrap_to_buffer_us(text_get_us(0x15F3));
    } else if (a0->state == 0x15) {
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
    } else if (a0->state == 0x17 || a0->state == 0x1A) {
        gui_element_set_flags(0x12008E, 1, 1);
        gui_element_set_flags(0x12008D, 1, 0);
        text_wrap_to_buffer_us(text_get_us(p->unk_4AC));
    } else if (a0->state == 0x16) {
        gui_element_set_flags(0x12008E, 1, 0);
        gui_element_set_flags(0x12008D, 1, 1);
        if (a0->state_time >= 0x1F) {
            gui_element_set_flags(0x120094, 1, 0);
        }
        text_wrap_to_buffer_us(text_get_us(p->unk_4AC));
    } else if (a0->state == 0x18 || a0->state == 0x19) {
        gui_element_set_flags(0x120094, 1, 0);
        text_wrap_to_buffer_us(text_get_us(p->unk_4AC));
    }
}
/* localdecomp:end func_L22_003B6840 */
