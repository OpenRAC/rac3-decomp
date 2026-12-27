#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

extern void options_menu_enter_us(void);

/* localdecomp:start func_L01_0049BA68 */
extern u8 display_is_50hz_us[];
extern s32 D_L01_001E0D50[2];
__asm__(".extern D_L01_001E0D50_0049BA68, 4");
extern s32 D_L01_001E0D50_0049BA68;
extern s32 D_L01_001E0D40[2];
extern OptionsRowValue D_L01_002ED780_0049BA68[];
extern u8 options_menu_layout_us[];
extern void options_menu_build_label_tables(void);
extern void options_menu_load(void);
extern void options_menu_image_load(void);
extern void options_menu_list_create(void);
extern void options_menu_refresh_values(void);
extern void options_menu_layout_button_labels(void);
extern s32 text_get_us(s32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void options_menu_layout_build(void *);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 gui_frame_set_thickness(s32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 image_loader_get_us(s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern void func_L01_00514D50_0049BA68(s32);
extern s32 gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create_us(s32, s32, f32, f32, f32, f32, s32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
__asm__(".extern D_L01_001D95A8_0049BA68, 4");
extern f32 D_L01_001D95A8_0049BA68;
__asm__(".extern D_L01_001D95AC_0049BA68, 4");
extern f32 D_L01_001D95AC_0049BA68;
__asm__(".extern D_L01_001D95B0_0049BA68, 4");
extern f32 D_L01_001D95B0_0049BA68;
__asm__(".extern D_L01_001D95B4_0049BA68, 4");
extern f32 D_L01_001D95B4_0049BA68;
__asm__(".extern D_L01_001D95B8_0049BA68, 4");
extern f32 D_L01_001D95B8_0049BA68;
__asm__(".extern D_L01_001D95BC, 4");
extern f32 options_slider_height_us;

/* Enter callback of the options menu: reads the camera setting, builds the value and button label
   tables, loads the current values, creates the frame, layout, list and camera speed slider, and
   selects the control scheme value matching the camera setting. */
void options_menu_enter_us(void) {
    s32 i = 0;
    f32 k1 = 0.0035000001f;
    f32 k2 = 0.006f;
    s32 n3 = 3;
    u8 t = display_is_50hz_us[0xA4];
    if (t == 2) {
        D_L01_001E0D50[0] = t;
    } else if (t == 1) {
        D_L01_001E0D50[0] = t;
    } else {
        D_L01_001E0D50_0049BA68 = 0;
    }
    D_L01_001E0D40[i] = D_L01_001E0D50[i];
    options_menu_build_label_tables();
    options_menu_load();
    options_menu_image_load();
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get_us(0x112), 0xD0006, 0xFF, 0xD0007, 0xCD5, 0.0f);
    options_menu_layout_build(options_menu_layout_us);
    gui_slot_assign_us(0x11, 0x540000);
    gui_frame_set_thickness(0x540002, 0.0035000001f, 0.006f);
    gui_element_set_font_us(0x54000A, 1);
    gui_element_set_font_us(0x54000E, 1);
    gui_element_set_font_us(0x540012, 1);
    gui_element_set_font_us(0x540016, 1);
    gui_element_set_font_us(0x54001A, 1);
    gui_element_set_font_us(0x54001E, 1);
    gui_element_set_font_us(0x540022, 1);
    gui_element_set_font_us(0x540026, 1);
    gui_element_set_font_us(0x54002A, 1);
    gui_element_set_font_us(0x54002E, 1);
    gui_element_set_font_us(0x540032, 1);
    gui_element_set_font_us(0x540036, 1);
    gui_sprite_set_image_loader_by_id_us(0x540003, image_loader_get_us(0));
    gui_element_set_visible(0x540003, 0);
    gui_element_set_sprite(0x540003, 0);
    gui_sprite_set_fade_frames_by_id_us(0x540003, 1, 10);
    options_menu_list_create();
    func_L01_00514D50_0049BA68(0x54003A);
    gui_outline_create_us(0x54003D, 0x706EC8FF, D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68, D_L01_001D95A8_0049BA68 + D_L01_001D95AC_0049BA68 * n3, 0.01953f, 0.040868f, 0.0035000001f, 0.006f);
    gui_outline_create_us(0x54003C, 0x332299DE, ((D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68) + D_L01_001D95B4_0049BA68) * 0.5f, D_L01_001D95A8_0049BA68 + D_L01_001D95AC_0049BA68 * n3, D_L01_001D95B4_0049BA68 - (D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68), options_slider_height_us, 0.0035000001f, 0.006f);
    gui_sprite_create_us(0x54003B, 0x332299DE, (D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68) + k1, D_L01_001D95A8_0049BA68 + D_L01_001D95AC_0049BA68 * n3, (D_L01_001D95B4_0049BA68 - (D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68)) - (k1 + k1), options_slider_height_us - (k2 + k2), 0);
    gui_element_set_flags_level(0x54003B, 1, 3);
    gui_container_add_three(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    gui_container_add_us(0x540000, 0x54003A);
    gui_element_set_colour(0x54003C, 0x331465B7);
    gui_element_set_colour(0x54003B, 0x60000000);
    t = display_is_50hz_us[0xA4];
    switch (t) {
    case 0:
        D_L01_001E0D50[i] = 0;
        D_L01_002ED780_0049BA68[i].a = 0;
        break;
    case 1:
        D_L01_001E0D50[i] = 1;
        D_L01_002ED780_0049BA68[i].a = 2;
        break;
    case 2:
        D_L01_001E0D50[i] = 2;
        D_L01_002ED780_0049BA68[i].a = 1;
        break;
    }
    options_menu_refresh_values();
    options_menu_layout_button_labels();
}
/* localdecomp:end func_L01_0049BA68 */
