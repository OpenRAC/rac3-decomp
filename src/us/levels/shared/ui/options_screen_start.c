#include "version.h"
#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of `options_screen_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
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
extern s32 text_get_us(s32);
extern s32 gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 options_screen_setup_list_us(void);
extern void func_L01_00514D50_0048C378(s32);
extern s32 gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_container_add_six_us(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern void options_screen_place_sliders(void);
extern s32 image_loader_get_us(s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);

/* The heights of the two sliders. The Korean list has one row less above them. */
#define SLIDER_A_Y (options_screen_menu_top_y_us + options_screen_row_spacing_us * BY_VERSION(2.0f, 2.0f, row))
#define SLIDER_B_Y (options_screen_menu_top_y_us + options_screen_row_spacing_us * BY_VERSION(3.0f, 3.0f, 2.0f))

/* Start callback of the options screen: creates the image loader buffers and elements, the titled
   frame, the option list and the two slider bars with their knobs. */
void options_screen_start_us(void) {
    f32 scale;
#ifdef VERSION_KR
    f32 row;
#endif
    f32 val;

#ifdef VERSION_KR
    row = 1.0f;
#endif
    scale = 1.0f;
    val = 0.0f;
    options_screen_previous_row_us = -1;
    options_screen_images_load();
    options_screen_create_elements(options_screen_elements_us);
    gui_title_fit_by_text_id(0xCBD, (s32)&scale, (s32)&val);
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008,
                      text_get_us(0xCBD), 0xD0006, 0xFF, 0xD0007, 0xCD5, val);
    gui_element_set_size(0xD0005, scale, scale);
    gui_slot_assign_us(0x11, 0x1E0000);
    options_screen_setup_list_us();
    func_L01_00514D50_0048C378(0x1E0006);

    gui_outline_create_us(0x1E0009, 0x706EC8FF, options_screen_list_left_x_us + options_screen_label_column_width_us,
                      SLIDER_A_Y, 0.01953f, 0.040868f, 0.004f, 0.005f);
    gui_outline_create_us(0x1E0008, 0x332299DE,
                      (options_screen_list_left_x_us + options_screen_label_column_width_us + options_screen_list_right_x_us) * 0.5f,
                      SLIDER_A_Y,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us), options_screen_slider_height_us, 0.004f, 0.005f);
    gui_sprite_create_us(0x1E0007, 0x332299DE, 0, options_screen_list_left_x_us + options_screen_label_column_width_us + 0.004f,
                      SLIDER_A_Y,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us) - 0.008f, options_screen_slider_height_us - 0.01f);
    gui_element_set_flags_level(0x1E0007, 1, 3);

    gui_outline_create_us(0x1E000C, 0x706EC8FF, options_screen_list_left_x_us + options_screen_label_column_width_us,
                      SLIDER_B_Y, 0.01953f, 0.040868f, 0.004f, 0.005f);
    gui_outline_create_us(0x1E000B, 0x332299DE,
                      (options_screen_list_left_x_us + options_screen_label_column_width_us + options_screen_list_right_x_us) * 0.5f,
                      SLIDER_B_Y,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us), options_screen_slider_height_us, 0.004f, 0.005f);
    gui_sprite_create_us(0x1E000A, 0x332299DE, 0, options_screen_list_left_x_us + options_screen_label_column_width_us + 0.004f,
                      SLIDER_B_Y,
                      options_screen_list_right_x_us - (options_screen_list_left_x_us + options_screen_label_column_width_us) - 0.008f, options_screen_slider_height_us - 0.01f);

    gui_element_set_colour(0x1E0008, 0x331465B7);
    gui_element_set_colour(0x1E0007, 0x60000000);
    gui_element_set_colour(0x1E000B, 0x331465B7);
    gui_element_set_colour(0x1E000A, 0x60000000);
    gui_element_set_flags_level(0x1E000A, 1, 3);
    gui_container_add_six_us(0x1E0006, 0x1E0007, 0x1E0008, 0x1E000A, 0x1E0009, 0x1E000B, 0x1E000C);
    gui_container_add_two_us(0x1E0000, 0x1E0006, 0x1E000D);
    options_screen_place_sliders();
    gui_sprite_set_image_loader_by_id_us(0x1E0003, image_loader_get_us(1));
    gui_element_set_sprite(0x1E0003, 0);
    gui_element_set_visible(0x1E0003, 0);
    gui_sprite_set_fade_frames_by_id_us(0x1E0003, 1, 10);
}
/* localdecomp:end func_L01_0048C378 */
