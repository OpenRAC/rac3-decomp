#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_hud_button_prompt_show.h"

/* declared by functions of L39_005DA870.c, which this file was cut from */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);

/* localdecomp:start func_L39_005DAC98 */
__asm__(".extern D_001D7FD0_sda, 4");
extern f32 D_001D7FD0_sda;
extern s32 gui_element_set_sprite_005DAC98(s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);

/* Sets the text of HUD prompt 0x20016 to `text_id`, places its two button icons to suit that
   text, and shows each icon when its flag is set. */
void mp_hud_button_prompt_show(s32 text_id, s32 show_first, s32 show_second) {
    gui_element_set_sprite_005DAC98(0x20016, text_id);
    if (text_id == 0xED36) {
        gui_element_set_position(0x20017, 0.1f, D_001D7FD0_sda + 0.866f);
        gui_element_set_position(0x20018, 0.1f, D_001D7FD0_sda + 0.91f);
    } else if (text_id == 0xED37) {
        gui_element_set_position(0x20017, 0.1f, D_001D7FD0_sda + 0.854f);
        gui_element_set_position(0x20018, 0.1f, D_001D7FD0_sda + 0.89f);
    } else if (text_id == 0xED4B) {
        gui_element_set_position(0x20017, 0.1f, 0.854f);
    }
    if (show_first != 0) {
        gui_element_set_flags(0x20017, 1, 1);
    }
    if (show_second != 0) {
        gui_element_set_flags(0x20018, 1, 1);
    }
}
/* localdecomp:end func_L39_005DAC98 */
