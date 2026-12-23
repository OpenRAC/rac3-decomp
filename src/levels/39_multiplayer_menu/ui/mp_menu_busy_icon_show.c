#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00689420 */
/*
 * mp_menu_busy_icon_show: Shows the busy icon: if its elements exist (the table `mp_menu_frame_elements`
 * from +0x260), places five rings at the screen centre and rotates the sixth element by one
 * 60th of a turn per call (counter D_001DC354_sda).
 */
extern s32 mp_menu_frame_elements[];
extern s32 D_001DC354_sda;
__asm__(".extern D_001DC354_sda, 4");
extern s32 gui_element_set_flags();
extern s32 gui_element_set_position(int);
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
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
/*
 * mp_menu_busy_icon_spin: Turns the busy icon one step (a 60th of a turn) while its first
 * element reports a flag.
 */
extern s32 mp_menu_frame_elements[];
extern s32 D_001DC354_sda;
__asm__(".extern D_001DC354_sda, 4");
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
void mp_menu_busy_icon_spin(void) {
    u8 flag;
    if (mp_menu_frame_elements[0x260 / 4] > 0) {
        flag = 0;
        func_L01_00516B90(mp_menu_frame_elements[0x260 / 4], 1, (s32)&flag);
        if (flag) {
            gui_element_set_rotation(mp_menu_frame_elements[0x274 / 4],
                              (D_001DC354_sda++ % 60) * -6.2831855f / 60.0f + 3.1415927f);
        }
    }
}
/* localdecomp:end func_L39_00689570 */
