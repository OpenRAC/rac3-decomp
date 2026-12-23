#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_options_screen_start.h"

typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L39_005E94F8.c, which this file was cut from */
extern void camera_options_screen_start(void);

/* localdecomp:start func_L39_005E9658 */
typedef struct { u8 pad[0xA4]; u8 bA4[10]; } CameraModeSettings;
typedef struct { s32 value; s32 min; s32 max; } CameraOptionValue;
extern CameraModeSettings mp_player_settings;
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
extern s32 camera_options_entry_mode[] __attribute__((section(".sdata")));
extern CameraOptionValue camera_option_values[];
extern u8 camera_options_elements[];
__asm__(".extern D_001D858C_sda, 4");
__asm__(".extern D_001D8590_sda, 4");
__asm__(".extern D_001D8594_sda, 4");
__asm__(".extern D_001D8598_sda, 4");
__asm__(".extern D_001D859C_sda, 4");
__asm__(".extern D_001D85A0_sda, 4");
extern f32 D_001D858C_sda;
extern f32 D_001D8590_sda;
extern f32 camera_slider_left_x;
extern f32 camera_slider_right_x;
extern f32 camera_slider_label_width;
extern f32 D_001D85A0_sda;

extern s32 gui_context_index(void);
extern u8 *hero_local_get(s32);
extern void camera_options_load_strings(void);
extern void camera_options_load_values(void);
extern void func_L01_0047EDB0_005E9658(void);
extern s32 text_get(s32);
extern s32 gui_frame_build_mp(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void pause_menu_create_elements(void *);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_frame_set_thickness(s32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 image_loader_get(s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern void camera_options_list_layout(void);
extern void pause_three_row_panel_post_draw(s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern void camera_options_refresh_values(void);
extern void options_menu_layout_button_labels(void);

/* Start callback of the camera options screen: reads the player's camera mode and settings,
   builds the titled frame, the menu elements, the option list and the speed slider, and lays out
   the button labels. */
void camera_options_screen_start(void) {
    s32 slider_row;
    s32 context;
    u8 *ratchet;
    f32 slider_row_f;
    s32 camera_mode;
    f32 border_width;
    f32 border_height;

    slider_row = 3;
    context = gui_context_index();
    border_width = 0.0035f;
    border_height = 0.006f;
    ratchet = hero_local_get(context);
    camera_mode = mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)];
    if (camera_mode == 2) {
        camera_options_mode[context] = camera_mode;
    } else if (camera_mode == 1) {
        camera_options_mode[context] = camera_mode;
    } else {
        camera_options_mode[context] = 0;
    }
    camera_options_entry_mode[context] = camera_options_mode[context];
    slider_row_f = (f32)slider_row;
    camera_options_load_strings();
    camera_options_load_values();
    func_L01_0047EDB0_005E9658();
    gui_frame_build_mp(0x10, 0.0f, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get(0x112), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    pause_menu_create_elements(camera_options_elements);
    gui_slot_assign(0x11, 0x540000);
    gui_frame_set_thickness(0x540002, 0.0035f, 0.006f);
    gui_element_set_font(0x54000A, 1);
    gui_element_set_font(0x54000E, 1);
    gui_element_set_font(0x540012, 1);
    gui_element_set_font(0x540016, 1);
    gui_element_set_font(0x54001A, 1);
    gui_element_set_font(0x54001E, 1);
    gui_element_set_font(0x540022, 1);
    gui_element_set_font(0x540026, 1);
    gui_element_set_font(0x54002A, 1);
    gui_element_set_font(0x54002E, 1);
    gui_element_set_font(0x540032, 1);
    gui_element_set_font(0x540036, 1);
    gui_sprite_set_image_loader_by_id(0x540003, image_loader_get(0));
    camera_options_list_layout();
    pause_three_row_panel_post_draw(0x54003A);
    gui_outline_create(0x54003D, 0x706EC8FF, camera_slider_left_x + camera_slider_label_width, D_001D858C_sda + D_001D8590_sda * slider_row_f, 0.01953f, 0.040868f, 0.0035f, 0.006f);
    gui_outline_create(0x54003C, 0x332299DE, (camera_slider_left_x + camera_slider_label_width + camera_slider_right_x) * 0.5f, D_001D858C_sda + D_001D8590_sda * slider_row_f, camera_slider_right_x - (camera_slider_left_x + camera_slider_label_width), D_001D85A0_sda, 0.0035f, 0.006f);
    gui_sprite_create(0x54003B, 0x332299DE, 0, camera_slider_left_x + camera_slider_label_width + border_width, D_001D858C_sda + D_001D8590_sda * slider_row_f, camera_slider_right_x - (camera_slider_left_x + camera_slider_label_width) - border_width * 2, D_001D85A0_sda - border_height * 2);
    gui_l01_element_set_alignment(0x54003B, 1, 3);
    gui_container_add_three(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    gui_container_add(0x540000, 0x54003A);
    gui_element_set_colour(0x54003C, 0x331465B7);
    gui_element_set_colour(0x54003B, 0x60000000);
    switch (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)]) {
    case 0:
        camera_options_mode[context] = 0;
        camera_option_values[context].value = 0;
        break;
    case 1:
        camera_options_mode[context] = 1;
        camera_option_values[context].value = 2;
        break;
    case 2:
        camera_options_mode[context] = 2;
        camera_option_values[context].value = 1;
        break;
    }
    camera_options_refresh_values();
    options_menu_layout_button_labels();
}
/* localdecomp:end func_L39_005E9658 */
