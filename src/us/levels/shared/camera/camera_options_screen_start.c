#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L39_005E94F8.c, which this file was cut from */
extern void camera_options_screen_start_us(void);


/* localdecomp:start func_L39_005E70E8 */
typedef struct { u8 pad[0xA4]; u8 bA4[10]; } CameraModeSettings;
typedef struct { s32 cur; s32 reset; s32 max; } CameraOptionValue;
extern CameraModeSettings mp_player_settings_us;
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
extern s32 camera_options_entry_mode_us[] __attribute__((section(".sdata")));
extern CameraOptionValue camera_option_values_us[];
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
extern u8 *hero_local_get(s32);
extern void camera_options_load_strings(void);
extern void camera_options_load_values_us(void);
extern void func_L01_0047B550(void);
extern s32 func_0037DF98(s32);
extern s32 gui_frame_build_mp(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void pause_menu_create_elements(void *);
extern s32 func_003E2DE0(s32, s32);
extern s32 gui_frame_set_thickness(s32, f32, f32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_003AED40(s32);
extern s32 func_003E31A8(s32, s32);
extern void camera_options_list_layout(void);
extern void gui_l01_container_create(s32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E3BD0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L39_0060EAD0_005E70E8(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 func_003E30C8(s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern void camera_options_refresh_values(void);
extern void options_menu_layout_button_labels(void);

void camera_options_screen_start_us(void) {
    s32 i;
    s32 pl;
    u8 *o;
    f32 fi;
    s32 m;
    f32 tw;
    f32 th;

    i = 3;
    pl = gui_context_index();
    tw = 0.0035f;
    th = 0.006f;
    o = hero_local_get(pl);
    m = mp_player_settings_us.bA4[*(s32 *)(o + 0x2544)];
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
    gui_frame_build_mp(0x10, 0.0f, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, func_0037DF98(0x112), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    pause_menu_create_elements(D_L39_0049A498_005E70E8);
    func_003E2DE0(0x11, 0x540000);
    gui_frame_set_thickness(0x540002, 0.0035f, 0.006f);
    func_003E29B8(0x54000A, 1);
    func_003E29B8(0x54000E, 1);
    func_003E29B8(0x540012, 1);
    func_003E29B8(0x540016, 1);
    func_003E29B8(0x54001A, 1);
    func_003E29B8(0x54001E, 1);
    func_003E29B8(0x540022, 1);
    func_003E29B8(0x540026, 1);
    func_003E29B8(0x54002A, 1);
    func_003E29B8(0x54002E, 1);
    func_003E29B8(0x540032, 1);
    func_003E29B8(0x540036, 1);
    func_003E31A8(0x540003, func_003AED40(0));
    camera_options_list_layout();
    gui_l01_container_create(0x54003A);
    func_003E3D08(0x54003D, 0x706EC8FF, D_001D857C_sda + D_L39_00243E14, D_001D8574_sda + D_001D8578_sda * fi, 0.01953f, 0.040868f, 0.0035f, 0.006f);
    func_003E3D08(0x54003C, 0x332299DE, (D_001D857C_sda + D_L39_00243E14 + D_L39_00243E10) * 0.5f, D_001D8574_sda + D_001D8578_sda * fi, D_L39_00243E10 - (D_001D857C_sda + D_L39_00243E14), D_L39_00243E18, 0.0035f, 0.006f);
    func_003E3BD0(0x54003B, 0x332299DE, 0, D_001D857C_sda + D_L39_00243E14 + tw, D_001D8574_sda + D_001D8578_sda * fi, D_L39_00243E10 - (D_001D857C_sda + D_L39_00243E14) - tw * 2, D_L39_00243E18 - th * 2);
    func_L39_0060EAD0_005E70E8(0x54003B, 1, 3);
    gui_container_add_three(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    func_003E30C8(0x540000, 0x54003A);
    gui_element_set_colour(0x54003C, 0x331465B7);
    gui_element_set_colour(0x54003B, 0x60000000);
    switch (mp_player_settings_us.bA4[*(s32 *)(o + 0x2544)]) {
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
