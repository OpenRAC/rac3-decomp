#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0049F2C8 (src/levels/shared/L01_0049E9F0.c): 8 -> 10 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} OptionsRowValue;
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
extern s32 func_0037DF98(s32);
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void options_menu_layout_build(void *);
extern s32 func_003E2DE0(s32, s32);
extern s32 gui_frame_set_thickness(s32, f32, f32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_003AED40(s32);
extern s32 func_003E31A8(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern s32 func_003E3250(s32, s32, s32);
extern void func_L01_00514D50_0049BA68(s32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E3BD0(s32, s32, f32, f32, f32, f32, s32);
extern void func_L01_00512BA0(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 func_003E30C8(s32, s32);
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
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, func_0037DF98(0x112), 0xD0006, 0xFF, 0xD0007, 0xCD5, 0.0f);
    options_menu_layout_build(options_menu_layout_us);
    func_003E2DE0(0x11, 0x540000);
    gui_frame_set_thickness(0x540002, 0.0035000001f, 0.006f);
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
    gui_element_set_visible(0x540003, 0);
    gui_element_set_sprite(0x540003, 0);
    func_003E3250(0x540003, 1, 10);
    options_menu_list_create();
    func_L01_00514D50_0049BA68(0x54003A);
    func_003E3D08(0x54003D, 0x706EC8FF, D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68, D_L01_001D95A8_0049BA68 + D_L01_001D95AC_0049BA68 * n3, 0.01953f, 0.040868f, 0.0035000001f, 0.006f);
    func_003E3D08(0x54003C, 0x332299DE, ((D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68) + D_L01_001D95B4_0049BA68) * 0.5f, D_L01_001D95A8_0049BA68 + D_L01_001D95AC_0049BA68 * n3, D_L01_001D95B4_0049BA68 - (D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68), options_slider_height_us, 0.0035000001f, 0.006f);
    func_003E3BD0(0x54003B, 0x332299DE, (D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68) + k1, D_L01_001D95A8_0049BA68 + D_L01_001D95AC_0049BA68 * n3, (D_L01_001D95B4_0049BA68 - (D_L01_001D95B0_0049BA68 + D_L01_001D95B8_0049BA68)) - (k1 + k1), options_slider_height_us - (k2 + k2), 0);
    func_L01_00512BA0(0x54003B, 1, 3);
    gui_container_add_three(0x54003A, 0x54003B, 0x54003C, 0x54003D);
    func_003E30C8(0x540000, 0x54003A);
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
