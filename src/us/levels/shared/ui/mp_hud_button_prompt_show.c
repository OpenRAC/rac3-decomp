#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005D8708 */
extern f32 mp_hud_button_text_down;
__asm__(".extern mp_hud_button_text_down, 4");
extern s32 gui_element_set_sprite(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);

/* Sets up two menu elements for the item a (ids 0xED36, 0xED37, 0xED4B pick small float ranges via
 * `gui_element_set_position`) and calls `gui_element_set_flags` on 0x20017 and 0x20018 when b or c are nonzero. */
void mp_hud_button_prompt_show_us(s32 a, s32 b, s32 c) {
    f32 f;

    gui_element_set_sprite(0x20016, a);
    if (a == 0xED36) {
        f = 0.1f;
        gui_element_set_position(0x20017, f, ASIA_ONLY(mp_hud_button_text_down +) 0.866f);
        gui_element_set_position(0x20018, f, ASIA_ONLY(mp_hud_button_text_down +) 0.91f);
    } else if (a == 0xED37) {
        f = 0.1f;
        gui_element_set_position(0x20017, f, ASIA_ONLY(mp_hud_button_text_down +) 0.854f);
        gui_element_set_position(0x20018, f, ASIA_ONLY(mp_hud_button_text_down +) 0.89f);
    } else if (a == 0xED4B) {
        gui_element_set_position(0x20017, 0.1f, 0.854f);
    }
    if (b != 0) {
        gui_element_set_flags(0x20017, 1, 1);
    }
    if (c != 0) {
        gui_element_set_flags(0x20018, 1, 1);
    }
}
/* localdecomp:end func_L39_005D8708 */
