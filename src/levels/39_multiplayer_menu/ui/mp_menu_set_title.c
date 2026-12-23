#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_set_title.h"

/* declared by functions of L39_00689610.c, which this file was cut from */
extern s32 mp_menu_frame_elements[];
extern u8 mp_menu_timeout_enabled;

/* localdecomp:start func_L39_00689BD8 */
/*
 * mp_menu_set_title: Sets a screen's title text (a1) in the title bar of the shared frame. The
 * text is drawn at scale 1.2; if it is wider than the bar (`mp_frame_title_width_max`) it is shrunk to fit.
 * The four title bar pieces are then stretched to a width between the minimum and maximum
 * (`mp_frame_title_blend_start` and `mp_frame_title_blend_max`) in proportion to the text's width. a0 is not used.
 */
extern s32 mp_menu_frame_elements[];
extern u8 mp_menu_title_text[8];
extern f32 mp_frame_title_width_start;
extern f32 mp_frame_title_blend_start;
extern f32 mp_frame_title_width_max;
extern f32 mp_frame_title_blend_max;
__asm__(".extern D_001DC30A_sda, 1");
__asm__(".extern D_001DC360_sda, 4");
__asm__(".extern D_001DC364_sda, 4");
__asm__(".extern D_001DC368_sda, 4");
__asm__(".extern D_001DC36C_sda, 4");
extern s32 mp_strcpy(void *, s32);
extern void gui_element_set_text();
extern s32 gui_element_set_size(s32, f32, f32);
extern void gui_element_get_rect_mp(s32, s32 *);
extern f32 lerp(f32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);
void mp_menu_set_title(s32 unused, s32 title) {
    f32 rect[4];
    f32 text_width;
    f32 bar_width;
    if (mp_menu_timeout_enabled) {
        mp_strcpy(mp_menu_title_text, title);
        gui_element_set_text(mp_menu_frame_elements[0x30 / 4], mp_menu_title_text);
        gui_element_set_size(mp_menu_frame_elements[0x30 / 4], 1.2f, 1.2f);
        gui_element_get_rect_mp(mp_menu_frame_elements[0x30 / 4], (s32 *)rect);
        text_width = rect[2] - rect[0];
        if (mp_frame_title_width_max < text_width) {
            f32 scale = mp_frame_title_width_max * 1.2f / text_width;
            gui_element_set_size(mp_menu_frame_elements[0x30 / 4], scale, scale);
            text_width = mp_frame_title_width_max;
        }
        bar_width = lerp(mp_frame_title_blend_start, mp_frame_title_blend_max,
                          (text_width - mp_frame_title_width_start) / (mp_frame_title_width_max - mp_frame_title_width_start));
        if (mp_frame_title_blend_max < bar_width) {
            bar_width = mp_frame_title_blend_max;
        } else if (bar_width < mp_frame_title_blend_start) {
            bar_width = mp_frame_title_blend_start;
        }
        gui_model_set_frame(mp_menu_frame_elements[0x18 / 4], bar_width);
        gui_model_set_frame(mp_menu_frame_elements[0x1C / 4], bar_width);
        gui_model_set_frame(mp_menu_frame_elements[0x20 / 4], bar_width);
        gui_model_set_frame(mp_menu_frame_elements[0x24 / 4], bar_width);
    }
}
/* localdecomp:end func_L39_00689BD8 */
