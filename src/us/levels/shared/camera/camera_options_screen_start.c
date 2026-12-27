#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_camera.h"
#include "structs/globals_movie.h"


/* declared by functions of L39_005E94F8.c, which this file was cut from */
extern void camera_options_screen_start_us(void);


/* localdecomp:start func_L39_005E70E8 */
extern struct MpPlayerSettings mp_player_settings_us;
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
extern s32 camera_options_entry_mode_us[] __attribute__((section(".sdata")));
extern struct CameraOptionValues camera_option_values_us[];
extern u8 D_L39_0049A498_005E70E8[];
__asm__(".extern D_001D8574_sda, 4");
__asm__(".extern D_001D8578_sda, 4");
__asm__(".extern D_001D857C_sda, 4");
__asm__(".extern D_L39_00243E10, 4");
__asm__(".extern D_L39_00243E14, 4");
__asm__(".extern D_L39_00243E18, 4");
extern f32 D_001D8574_sda;
extern f32 D_001D8578_sda;
extern f32 D_001D857C_sda;
extern f32 D_L39_00243E10;
extern f32 D_L39_00243E14;
extern f32 D_L39_00243E18;

extern s32 gui_context_index(void);
extern struct MpHero *hero_local_get_us(s32);
extern void camera_options_load_strings(void);
extern void camera_options_load_values_us(void);
extern void func_L01_0047B550(void);
extern s32 text_get_us(s32);
extern s32 gui_frame_build_mp(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void pause_menu_create_elements(void *);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 gui_frame_set_thickness(s32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 image_loader_get_us(s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern void camera_options_list_layout(void);
extern void gui_l01_container_create(s32);
extern s32 gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L39_0060EAD0_005E70E8(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern void camera_options_refresh_values(void);
extern void options_menu_layout_button_labels(void);

/* Start callback of the camera options screen: reads the player's camera mode and settings,
   builds the titled frame, the menu elements, the option list and the speed slider, and lays out
   the button labels. */
void camera_options_screen_start_us(void) {
    s32 i;
    s32 pl;
    struct MpHero *o;
    f32 fi;
    s32 m;
    f32 tw;
    f32 th;

    i = 3;
    pl = gui_context_index();
    tw = 0.0035f;
    th = 0.006f;
    o = hero_local_get_us(pl);
    m = mp_player_settings_us.time[o->player_index];
    if (m == 2) {
        camera_options_mode_us[pl] = m;
    } else if (m == 1) {
        camera_options_mode_us[pl] = m;
    } else {
        camera_options_mode_us[pl] = 0;
    }
    camera_options_entry_mode_us[pl] = camera_options_mode_us[pl];
    fi = (f32)i;
    camera_options_load_strings();
    camera_options_load_values_us();
    func_L01_0047B550();
    gui_frame_build_mp(0x10, 0.0f, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get_us(0x112), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    pause_menu_create_elements(D_L39_0049A498_005E70E8);
    gui_slot_assign_us(0x11, 0x540000);
    gui_frame_set_thickness(0x540002, 0.0035f, 0.006f);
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
    camera_options_list_layout();
    gui_l01_container_create(0x54003A);
    gui_outline_create_us(0x54003D, 0x706EC8FF, D_001D857C_sda + D_L39_00243E14, D_001D8574_sda + D_001D8578_sda * fi, 0.01953f, 0.040868f, 0.0035f, 0.006f);
    gui_outline_create_us(0x54003C, 0x332299DE, (D_001D857C_sda + D_L39_00243E14 + D_L39_00243E10) * 0.5f, D_001D8574_sda + D_001D8578_sda * fi, D_L39_00243E10 - (D_001D857C_sda + D_L39_00243E14), D_L39_00243E18, 0.0035f, 0.006f);
    gui_sprite_create_us(0x54003B, 0x332299DE, 0, D_001D857C_sda + D_L39_00243E14 + tw, D_001D8574_sda + D_001D8578_sda * fi, D_L39_00243E10 - (D_001D857C_sda + D_L39_00243E14) - tw * 2, D_L39_00243E18 - th * 2);
    func_L39_0060EAD0_005E70E8(0x54003B, 1, 3);
    gui_container_add_three(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    gui_container_add_us(0x540000, 0x54003A);
    gui_element_set_colour(0x54003C, 0x331465B7);
    gui_element_set_colour(0x54003B, 0x60000000);
    switch (mp_player_settings_us.time[o->player_index]) {
    case 0:
        camera_options_mode_us[pl] = 0;
        camera_option_values_us[pl].cur = 0;
        break;
    case 1:
        camera_options_mode_us[pl] = 1;
        camera_option_values_us[pl].cur = 2;
        break;
    case 2:
        camera_options_mode_us[pl] = 2;
        camera_option_values_us[pl].cur = 1;
        break;
    }
    camera_options_refresh_values();
    options_menu_layout_button_labels();
}
/* localdecomp:end func_L39_005E70E8 */
