#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00686F20 */
extern u8 D_001DC2EA_sda;
__asm__(".extern D_001DC2EA_sda, 1");
extern s32 D_001DC2F0_sda;
__asm__(".extern D_001DC2F0_sda, 4");
extern s32 mp_menu_frame_elements_us[];
extern u8 mp_menu_status_line_format_us[];
extern u8 mp_menu_status_line_text_us[8];
__asm__(".extern D_L39_0024D8B0, 16");
extern void gui_element_set_flags(s32, s32, s32);
extern s32 text_get_us(s32);
extern s32 mp_sprintf_us(void *, void *, ...);
extern void gui_element_set_text(s32, void *);

/* When the global flag is set, sets a 180-tick timer and builds the text of a message from text_get
 * string 0xF69 and the argument, and shows it in a menu. */
void mp_menu_status_line_set_us(s32 a0, s32 a1) {
    if (D_001DC2EA_sda != 0) {
        D_001DC2F0_sda = 0xB4;
        gui_element_set_flags(mp_menu_frame_elements_us[0x40 / 4], 1, 1);
        mp_sprintf_us(mp_menu_status_line_text_us, mp_menu_status_line_format_us, text_get_us(0xF69), a1);
        gui_element_set_text(mp_menu_frame_elements_us[0x40 / 4], mp_menu_status_line_text_us);
    }
}
/* localdecomp:end func_L39_00686F20 */
