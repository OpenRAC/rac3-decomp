#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00689420 */
extern s32 mp_menu_frame_elements[];
extern s32 D_001DC354_sda;
__asm__(".extern D_001DC354_sda, 4");
extern s32 gui_element_set_flags();
extern s32 gui_element_set_position(int);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
/* Shows the busy icon in the middle of the screen. */
void mp_menu_busy_icon_show(void) {
    s32 i;
    s32 *element;
    if (mp_menu_frame_elements[0x260 / 4] > 0) {
        element = &mp_menu_frame_elements[0x260 / 4];
        for (i = 4; i >= 0; i--) {
            gui_element_set_flags(*element, 1, 1);
            ((void (*)(s32, f32, f32))gui_element_set_position)(*element, 0.5f, 0.5f);
            gui_element_set_size(*element, 0.12f, 0.1475f);
            element++;
        }
        gui_element_set_rotation(mp_menu_frame_elements[0x274 / 4],
                          (D_001DC354_sda++ % 60) * -6.2831855f / 60.0f + 3.1415927f);
        gui_element_set_flags(mp_menu_frame_elements[0x274 / 4], 1, 1);
        ((void (*)(s32, f32, f32))gui_element_set_position)(mp_menu_frame_elements[0x274 / 4], 0.5f, 0.5f);
        gui_element_set_size(mp_menu_frame_elements[0x274 / 4], 0.1f, 0.125f);
        gui_element_set_colour(mp_menu_frame_elements[0x274 / 4], 0x80808080);
    }
}
/* localdecomp:end func_L39_00689420 */

/* localdecomp:start func_L39_00689570 */
__asm__(".extern D_001DC354_sda, 4");
extern s32 gui_element_set_flags_level(s32, s32, s32);
/* Turns the busy icon while it is shown, one turn in 60 frames. */
void mp_menu_busy_icon_spin(void) {
    u8 flag;
    if (mp_menu_frame_elements[0x260 / 4] > 0) {
        flag = 0;
        gui_element_set_flags_level(mp_menu_frame_elements[0x260 / 4], 1, (s32)&flag);
        if (flag) {
            gui_element_set_rotation(mp_menu_frame_elements[0x274 / 4],
                              (D_001DC354_sda++ % 60) * -6.2831855f / 60.0f + 3.1415927f);
        }
    }
}
/* localdecomp:end func_L39_00689570 */
