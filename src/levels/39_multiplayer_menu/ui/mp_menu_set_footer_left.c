#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_set_footer_left.h"

/* declared by functions of L39_00688400.c, which this file was cut from */
extern s32 mp_menu_frame_elements[];
extern void gui_element_set_flags();
extern u8 mp_menu_timeout_enabled;
extern void gui_element_set_position(int);
void gui_element_set_flags(s32);

/* localdecomp:start func_L39_00689D28 */
/*
 * mp_menu_set_footer_left: Sets the left footer text of the shared frame (at most 31
 * characters) and places it near the bottom (y 0.93); it is clipped to 0.24 width. a0 is not
 * used.
 */
extern s32 mp_menu_frame_elements[];
extern u8 mp_footer_left_text[8];
extern f32 D_001DC330_sda;
__asm__(".extern D_001DC330_sda, 4");
__asm__(".extern D_001DC30A_sda, 1");
extern void mp_strncpy();
extern void gui_element_set_text();
extern void gui_text_set_shrink_to_fit();
extern void gui_text_set_fit(s32, f32, f32);
void mp_menu_set_footer_left(s32 unused, s32 text) {
    if (mp_menu_timeout_enabled) {
        mp_strncpy(mp_footer_left_text, text, 0x1F);
        mp_footer_left_text[0x1F] = 0;
        gui_element_set_text(mp_menu_frame_elements[0x34 / 4], mp_footer_left_text);
        ((void (*)(s32, f32, f32))gui_element_set_position)(mp_menu_frame_elements[0x34 / 4], D_001DC330_sda, 0.93f);
        gui_text_set_shrink_to_fit(mp_menu_frame_elements[0x34 / 4], 1);
        gui_text_set_fit(mp_menu_frame_elements[0x34 / 4], 0.24f, 0.0f);
    }
}
/* localdecomp:end func_L39_00689D28 */

/* localdecomp:start func_L39_00689DB8 */
/*
 * mp_menu_set_footer_right: Sets the right footer text of the shared frame (at most 31
 * characters), shows it near the bottom (y 0.93) and clips it to 0.24 width. a0 is not used.
 */
extern s32 mp_menu_frame_elements[];
extern u8 mp_footer_right_text[8];
extern f32 D_001DC32C_sda;
extern void mp_strncpy();
extern void gui_element_set_text();
extern void gui_text_set_shrink_to_fit();
extern void gui_text_set_fit(s32, f32, f32);
__asm__(".extern D_001DC32C_sda, 4");
__asm__(".extern D_001DC30A_sda, 1");
void mp_menu_set_footer_right(s32 unused, s32 text) {
    if (mp_menu_timeout_enabled) {
        mp_strncpy(mp_footer_right_text, text, 0x1F);
        mp_footer_right_text[0x1F] = 0;
        gui_element_set_text(mp_menu_frame_elements[0x38 / 4], mp_footer_right_text);
        ((void (*)(s32, s32, s32))gui_element_set_flags)(mp_menu_frame_elements[0x38 / 4], 1, 1);
        ((void (*)(s32, f32, f32))gui_element_set_position)(mp_menu_frame_elements[0x38 / 4], D_001DC32C_sda, 0.93f);
        gui_text_set_shrink_to_fit(mp_menu_frame_elements[0x38 / 4], 1);
        gui_text_set_fit(mp_menu_frame_elements[0x38 / 4], 0.24f, 0.0f);
    }
}
/* localdecomp:end func_L39_00689DB8 */

/* localdecomp:start func_L39_00689E58 */
/*
 * mp_menu_footer_centre_set: Sets the centre footer text of the shared frame (at most 63
 * characters) with colour a2, shows it and clips it to 0.37 width. a0 is not used.
 */
extern s32 mp_menu_frame_elements[];
extern u8 mp_footer_centre_text[8];
extern void mp_strncpy();
extern void gui_element_set_text();
extern void gui_text_set_shrink_to_fit();
extern void gui_element_set_colour(s32, s32);
extern void gui_text_set_fit(s32, f32, f32);
__asm__(".extern D_001DC30A_sda, 1");
void mp_menu_footer_centre_set(s32 unused, s32 text, s32 colour) {
    if (mp_menu_timeout_enabled) {
        mp_strncpy(mp_footer_centre_text, text, 0x3F);
        mp_footer_centre_text[0x3F] = 0;
        ((void (*)(s32, s32, s32))gui_element_set_flags)(mp_menu_frame_elements[0x3C / 4], 1, 1);
        gui_element_set_text(mp_menu_frame_elements[0x3C / 4], mp_footer_centre_text);
        gui_element_set_colour(mp_menu_frame_elements[0x3C / 4], colour);
        gui_text_set_shrink_to_fit(mp_menu_frame_elements[0x3C / 4], 1);
        gui_text_set_fit(mp_menu_frame_elements[0x3C / 4], 0.37f, 0.0f);
    }
}
/* localdecomp:end func_L39_00689E58 */
