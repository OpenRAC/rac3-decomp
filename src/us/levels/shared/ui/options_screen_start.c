#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0048FBF0 (src/levels/shared/L01_0048FBF0.c): 8 -> 10 */
extern void gui_element_set_sprite(s32 id, s32 v);
extern void gui_element_set_visible(s32 id, s32 v);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);

/* localdecomp:start func_L01_0048C378 */
__asm__(".extern D_L01_001D8D98, 4");
__asm__(".extern D_L01_001D8DAC, 4");
__asm__(".extern D_L01_001D8DB4, 4");
__asm__(".extern D_L01_001D8DB8, 4");
__asm__(".extern D_L01_001D8DBC, 4");
__asm__(".extern D_L01_001D8DC0, 4");
__asm__(".extern D_L01_001D8DC4, 4");
extern s32 options_screen_previous_row_us;
extern f32 options_screen_menu_top_y_us;
extern f32 options_screen_row_spacing_us;
extern f32 options_screen_list_left_x_us;
extern f32 options_screen_list_right_x_us;
extern f32 options_screen_label_column_width_us;
extern f32 options_screen_slider_height_us;
extern u8 options_screen_elements_us[];
extern void options_screen_images_load(void);
extern s32 options_screen_create_elements(void *);
extern void gui_title_fit_by_text_id(s32, s32, s32);
extern s32 func_0037DF98(s32);
extern s32 func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 func_003E2DE0(s32, s32);
extern s32 options_screen_setup_list_us(void);
extern void func_L01_00514D50_0048C378(s32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E3BD0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00512BA0(s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 func_003E3630(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E34A0(s32, s32, s32);
extern void options_screen_place_sliders(void);
extern s32 func_003AED40(s32);
extern s32 func_003E31A8(s32, s32);
extern s32 func_003E3250(s32, s32, s32);

void options_screen_start_us(void) {
    f32 scale;
    f32 val;

    scale = 1.0f;
    val = 0.0f;
    options_screen_previous_row_us = -1;
    options_screen_images_load();
    options_screen_create_elements(options_screen_elements_us);
    gui_title_fit_by_text_id(0xCBD, (s32)&scale, (s32)&val);
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                      func_0037DF98(0xCBD), 0xD0006, 0xFF, 0xD0007, 0xCD5, val);
    gui_element_set_size(0xD0005, scale, scale);
    func_003E2DE0(0x11, 0x1E0000);
    options_screen_setup_list_us();
    func_L01_00514D50_0048C378(0x1E0006);

    func_003E3D08(0x1E0009, 0x706EC8FF, options_screen_list_left_x_us + options_screen_label_column_width_us,
                      options_screen_menu_top_y_us + options_screen_row_spacing_us * 2.0f, 0.01953f, 0.040868f, 0.004f, 0.005f);
    func_003E3D08(0x1E0008, 0x332299DE,
                      (options_screen_list_left_x_us + options_screen_label_column_width_us + options_screen_list_right_x_us) * 0.5f,
                      options_screen_menu_top_y_us + options_screen_row_spacing_us * 2.0f,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us), options_screen_slider_height_us, 0.004f, 0.005f);
    func_003E3BD0(0x1E0007, 0x332299DE, 0, options_screen_list_left_x_us + options_screen_label_column_width_us + 0.004f,
                      options_screen_menu_top_y_us + options_screen_row_spacing_us * 2.0f,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us) - 0.008f, options_screen_slider_height_us - 0.01f);
    func_L01_00512BA0(0x1E0007, 1, 3);

    func_003E3D08(0x1E000C, 0x706EC8FF, options_screen_list_left_x_us + options_screen_label_column_width_us,
                      options_screen_menu_top_y_us + options_screen_row_spacing_us * 3.0f, 0.01953f, 0.040868f, 0.004f, 0.005f);
    func_003E3D08(0x1E000B, 0x332299DE,
                      (options_screen_list_left_x_us + options_screen_label_column_width_us + options_screen_list_right_x_us) * 0.5f,
                      options_screen_menu_top_y_us + options_screen_row_spacing_us * 3.0f,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us), options_screen_slider_height_us, 0.004f, 0.005f);
    func_003E3BD0(0x1E000A, 0x332299DE, 0, options_screen_list_left_x_us + options_screen_label_column_width_us + 0.004f,
                      options_screen_menu_top_y_us + options_screen_row_spacing_us * 3.0f,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us) - 0.008f, options_screen_slider_height_us - 0.01f);

    gui_element_set_colour(0x1E0008, 0x331465B7);
    gui_element_set_colour(0x1E0007, 0x60000000);
    gui_element_set_colour(0x1E000B, 0x331465B7);
    gui_element_set_colour(0x1E000A, 0x60000000);
    func_L01_00512BA0(0x1E000A, 1, 3);
    func_003E3630(0x1E0006, 0x1E0007, 0x1E0008, 0x1E000A, 0x1E0009, 0x1E000B, 0x1E000C);
    func_003E34A0(0x1E0000, 0x1E0006, 0x1E000D);
    options_screen_place_sliders();
    func_003E31A8(0x1E0003, func_003AED40(1));
    gui_element_set_sprite(0x1E0003, 0);
    gui_element_set_visible(0x1E0003, 0);
    func_003E3250(0x1E0003, 1, 10);
}
/* localdecomp:end func_L01_0048C378 */
