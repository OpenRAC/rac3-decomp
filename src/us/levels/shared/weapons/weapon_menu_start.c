#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00484AF8 (src/levels/shared/L01_00484AF8.c): 100 -> 120; 8 -> 10 */
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};

/* localdecomp:start func_L01_00481298 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad4958[0x64C8 - 0x4958];
    u8 f64C8[16];
} S_160C40_00484AF8;
extern S_160C40_00484AF8 D_00160C40_00481298;
extern s32 D_L01_001D8580_00481298;
__asm__(".extern D_L01_001D8580_00481298, 4");
extern s32 D_L01_001D8584_00481298;
__asm__(".extern D_L01_001D8584_00481298, 4");
extern u8 D_L01_001D8588_00481298;
__asm__(".extern D_L01_001D8588_00481298, 1");
extern s32 D_L01_001D8594_00481298;
__asm__(".extern D_L01_001D8594_00481298, 4");
extern s32 D_L01_001D8598_00481298;
__asm__(".extern D_L01_001D8598_00481298, 4");
extern f32 D_L01_001D859C_00481298;
__asm__(".extern D_L01_001D859C_00481298, 4");
extern f32 D_L01_001D85A0_00481298;
__asm__(".extern D_L01_001D85A0_00481298, 4");
extern f32 D_L01_001D85A4_00481298;
__asm__(".extern D_L01_001D85A4_00481298, 4");
extern f32 D_L01_001D85A8_00481298;
__asm__(".extern D_L01_001D85A8_00481298, 4");
extern f32 D_L01_001D85AC_00481298;
__asm__(".extern D_L01_001D85AC_00481298, 4");
extern f32 D_L01_001D85B0_00481298;
__asm__(".extern D_L01_001D85B0_00481298, 4");
extern f32 D_L01_001D85B4_00481298;
__asm__(".extern D_L01_001D85B4_00481298, 4");
extern f32 D_L01_001D85B8_00481298;
__asm__(".extern D_L01_001D85B8_00481298, 4");
extern f32 D_L01_001D85BC_00481298;
__asm__(".extern D_L01_001D85BC_00481298, 4");
extern f32 D_L01_001D85C0_00481298;
__asm__(".extern D_L01_001D85C0_00481298, 4");
extern f32 D_L01_001D85C4_00481298;
__asm__(".extern D_L01_001D85C4_00481298, 4");
extern f32 D_L01_001D85C8_00481298;
__asm__(".extern D_L01_001D85C8_00481298, 4");
extern f32 D_L01_001D85CC_00481298;
__asm__(".extern D_L01_001D85CC_00481298, 4");
extern f32 D_L01_001D85D0_00481298;
__asm__(".extern D_L01_001D85D0_00481298, 4");
extern f32 D_L01_001D85D4_00481298;
__asm__(".extern D_L01_001D85D4_00481298, 4");
extern f32 D_L01_001D85D8_00481298;
__asm__(".extern D_L01_001D85D8_00481298, 4");
extern f32 D_L01_001D85DC_00481298;
__asm__(".extern D_L01_001D85DC_00481298, 4");
extern f32 D_L01_001D85E0_00481298;
__asm__(".extern D_L01_001D85E0_00481298, 4");
extern f32 D_L01_001D85E4_00481298;
__asm__(".extern D_L01_001D85E4_00481298, 4");
extern f32 D_L01_001D85E8_00481298;
__asm__(".extern D_L01_001D85E8_00481298, 4");
extern f32 D_L01_001D85EC_00481298;
__asm__(".extern D_L01_001D85EC_00481298, 4");
extern f32 D_L01_001D85F0_00481298;
__asm__(".extern D_L01_001D85F0_00481298, 4");
extern f32 D_L01_001D85F4_00481298;
__asm__(".extern D_L01_001D85F4_00481298, 4");
extern f32 D_L01_001D85F8_00481298;
__asm__(".extern D_L01_001D85F8_00481298, 4");
extern f32 D_L01_001D85FC_00481298;
__asm__(".extern D_L01_001D85FC_00481298, 4");
extern f32 D_L01_001D8600_00481298;
__asm__(".extern D_L01_001D8600_00481298, 4");
extern f32 D_L01_001D8604_00481298;
__asm__(".extern D_L01_001D8604_00481298, 4");
extern f32 D_L01_001D8608_00481298;
__asm__(".extern D_L01_001D8608_00481298, 4");
extern f32 D_L01_001D860C_00481298;
__asm__(".extern D_L01_001D860C_00481298, 4");
extern f32 D_L01_001D8610_00481298;
__asm__(".extern D_L01_001D8610_00481298, 4");
extern f32 D_L01_001D8614_00481298;
__asm__(".extern D_L01_001D8614_00481298, 4");
extern f32 D_L01_001D8618_00481298;
__asm__(".extern D_L01_001D8618_00481298, 4");
extern f32 D_L01_001D861C_00481298;
__asm__(".extern D_L01_001D861C_00481298, 4");
extern f32 D_L01_001D8620_00481298;
__asm__(".extern D_L01_001D8620_00481298, 4");
extern f32 D_L01_001D8624_00481298;
__asm__(".extern D_L01_001D8624_00481298, 4");
extern f32 D_L01_001D8628_00481298;
__asm__(".extern D_L01_001D8628_00481298, 4");
extern f32 D_L01_001D862C_00481298;
__asm__(".extern D_L01_001D862C_00481298, 4");
extern f32 D_L01_001D8630_00481298;
__asm__(".extern D_L01_001D8630_00481298, 4");
extern f32 D_L01_001D8634_00481298;
__asm__(".extern D_L01_001D8634_00481298, 4");
extern f32 D_L01_001D8638_00481298;
__asm__(".extern D_L01_001D8638_00481298, 4");
extern f32 D_L01_001D863C_00481298;
__asm__(".extern D_L01_001D863C_00481298, 4");
extern f32 D_L01_001D8640_00481298;
__asm__(".extern D_L01_001D8640_00481298, 4");
extern f32 D_L01_001D8644;
__asm__(".extern D_L01_001D8644, 4");
extern f32 D_L01_001D8648_00481298;
__asm__(".extern D_L01_001D8648_00481298, 4");
extern f32 D_L01_001D864C;
__asm__(".extern D_L01_001D864C, 4");
extern f32 D_L01_001D8650_00481298;
__asm__(".extern D_L01_001D8650_00481298, 4");
extern f32 weapon_menu_ammo_x_us;
__asm__(".extern D_L01_001D8654, 4");
extern f32 weapon_menu_ammo_y_us;
__asm__(".extern D_L01_001D8658, 4");
extern f32 weapon_menu_level_x_us;
__asm__(".extern D_L01_001D865C, 4");
extern f32 D_L01_001D8660_00481298;
__asm__(".extern D_L01_001D8660_00481298, 4");
extern f32 D_L01_001D8664;
__asm__(".extern D_L01_001D8664, 4");
extern f32 D_L01_001D8668_00481298;
__asm__(".extern D_L01_001D8668_00481298, 4");
extern f32 weapon_menu_name_x_us;
__asm__(".extern D_L01_001D866C, 4");
extern f32 D_L01_001D8670_00481298;
__asm__(".extern D_L01_001D8670_00481298, 4");
extern f32 D_L01_001E07F0_00481298;
__asm__(".extern D_L01_001E07F0_00481298, 4");
extern s32 weapon_menu_damage_text_x_is_set_us;
__asm__(".extern D_L01_001E07F4, 4");
extern f32 weapon_menu_damage_text_y_us;
__asm__(".extern D_L01_001E07F8, 4");
extern s32 weapon_menu_damage_text_y_is_set_us;
__asm__(".extern D_L01_001E07FC, 4");
extern f32 weapon_menu_xp_text_x_us;
__asm__(".extern D_L01_001E0800, 4");
extern s32 weapon_menu_xp_text_x_is_set_us;
__asm__(".extern D_L01_001E0804, 4");
extern f32 weapon_menu_xp_text_y_us;
__asm__(".extern D_L01_001E0808, 4");
extern s32 weapon_menu_xp_text_y_is_set_us;
__asm__(".extern D_L01_001E080C, 4");
extern f32 D_L01_001E0810_00481298;
__asm__(".extern D_L01_001E0810_00481298, 4");
extern s32 weapon_menu_description_x_is_set_us;
__asm__(".extern D_L01_001E0814, 4");
extern f32 weapon_menu_description_y_us;
__asm__(".extern D_L01_001E0818, 4");
extern s32 weapon_menu_description_y_is_set_us;
__asm__(".extern D_L01_001E081C, 4");
extern f32 weapon_menu_description_width_us;
__asm__(".extern D_L01_001E0820, 4");
extern s32 weapon_menu_description_width_is_set_us;
__asm__(".extern D_L01_001E0824, 4");
extern f32 weapon_menu_description_height_us;
__asm__(".extern D_L01_001E0828, 4");
extern s32 weapon_menu_description_height_is_set_us;
__asm__(".extern D_L01_001E082C, 4");
extern char D_L01_001E0850_00481298[] __attribute__((section(".sdata")));
extern char D_L01_001E0868_00481298[] __attribute__((section(".sdata")));
extern char D_L01_001E0870_00481298[] __attribute__((section(".sdata")));
extern char D_L01_001E0890_00481298[] __attribute__((section(".sdata")));
extern char D_L01_00233CD8_00481298[];
extern char weapon_menu_description_text_us[];
extern void *func_003B5EC8(s32);
extern s32 func_0037DF98(s32);
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_003E3A80(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_003E34A0(s32, s32, s32);
extern s32 func_003AFAA8(s32);
extern s32 func_003E3DF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E3BD0(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 func_L01_00512BA0(s32, s32, s32);
extern s32 func_003E3988(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 func_L01_00514490_00481298(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 func_003E2DE0(s32, s32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 func_003E30C8(s32, s32);
extern void weapon_menu_set_icons(void);
extern s32 func_003E3700(s32, s32, s32, s32, s32, s32, s32, s32);
extern Obj *func_003AED40(s32);
extern s32 func_003AEF70(void *, s32, s32, s32, s32);
extern s32 func_003E31A8(s32, s32);
extern s32 func_003E3250(s32, s32, s32);

void weapon_menu_start_us(void) {
    s32 i;
    s32 h;

    D_L01_001D8594_00481298 = -1;
    D_L01_001D8598_00481298 = -1;
    D_L01_001D8588_00481298 = 1;
    D_L01_001D8584_00481298 = (s32)func_003B5EC8(0);
    D_L01_001D8580_00481298 = D_L01_001D8584_00481298 + 0x9600;
    func_003B3DB8(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008, func_0037DF98(0x102), 0xD0006, 0x124, 0xD0007, 0xCD5, 8.7f);
    func_003E3A80(0xD0009, func_0037DF98(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD0009, 1);
    func_003E3A80(0xD000A, func_0037DF98(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    func_003E29B8(0xD000A, 1);
    func_003E34A0(0xD000B, 0xD0009, 0xD000A);

    if (weapon_menu_damage_text_x_is_set_us == 0) {
        weapon_menu_damage_text_x_is_set_us = 1;
        D_L01_001E07F0_00481298 = D_L01_001D85EC_00481298;
    }
    if (weapon_menu_damage_text_y_is_set_us == 0) {
        weapon_menu_damage_text_y_is_set_us = 1;
        weapon_menu_damage_text_y_us = D_L01_001D8600_00481298;
    }
    if (weapon_menu_xp_text_x_is_set_us == 0) {
        weapon_menu_xp_text_x_is_set_us = 1;
        weapon_menu_xp_text_x_us = D_L01_001D85FC_00481298;
    }
    if (weapon_menu_xp_text_y_is_set_us == 0) {
        weapon_menu_xp_text_y_is_set_us = 1;
        weapon_menu_xp_text_y_us = D_L01_001D8600_00481298;
    }
    if (weapon_menu_description_x_is_set_us == 0) {
        weapon_menu_description_x_is_set_us = 1;
        D_L01_001E0810_00481298 = D_L01_001D862C_00481298;
    }
    if (weapon_menu_description_y_is_set_us == 0) {
        weapon_menu_description_y_is_set_us = 1;
        weapon_menu_description_y_us = (D_L01_001D8630_00481298 + D_L01_001D8634_00481298) * 0.5f - 0.007212f;
    }
    if (weapon_menu_description_width_is_set_us == 0) {
        weapon_menu_description_width_is_set_us = 1;
        weapon_menu_description_width_us = D_L01_001D863C_00481298 - 0.017577f;
    }
    if (weapon_menu_description_height_is_set_us == 0) {
        weapon_menu_description_height_is_set_us = 1;
        weapon_menu_description_height_us = (D_L01_001D8630_00481298 - D_L01_001D8634_00481298) - 0.036059998f;
    }

    func_003AFAA8(0xE0001);
    func_003AFAA8(0xE0002);
    func_003E3A80(0xE0003, (s32)D_L01_001E0850_00481298, 0x8066CCFF, weapon_menu_ammo_x_us, weapon_menu_ammo_y_us, 1.0f, 1.0f);
    func_003E3A80(0xE0004, (s32)D_L01_001E0868_00481298, 0x8066CCFF, weapon_menu_level_x_us, D_L01_001D8660_00481298, 1.0f, 1.0f);
    func_003E3A80(0xE0005, func_0037DF98(0xBF4), 0x8066CCFF, D_L01_001D8664, D_L01_001D8668_00481298, 1.0f, 1.0f);
    func_003E3A80(0xE0000, (s32)D_L01_00233CD8_00481298, 0x8066CCFF, weapon_menu_name_x_us, D_L01_001D8670_00481298, 1.0f, 1.0f);
    func_003E29B8(0xE0000, 1);
    func_003E3A80(0xE0006, (s32)D_L01_001E0870_00481298, 0x8066CCFF, D_L01_001E07F0_00481298, weapon_menu_damage_text_y_us, 1.0f, 1.0f);
    func_003E3A80(0xE0007, (s32)D_L01_001E0890_00481298, 0x8066CCFF, weapon_menu_xp_text_x_us, weapon_menu_xp_text_y_us, 1.0f, 1.0f);
    func_003E3DF0(0xE0008, (s32)weapon_menu_description_text_us, 0x8066CCFF, D_L01_001E0810_00481298, weapon_menu_description_y_us, weapon_menu_description_width_us, weapon_menu_description_height_us, 1.0f);
    func_003E3BD0(0xE0009, 0x332299DE, D_L01_001D859C_00481298, D_L01_001D85A0_00481298, D_L01_001D85AC_00481298, D_L01_001D85B0_00481298, 0);
    func_003E3BD0(0xE0013, 0x192299DE, 0.0f, 0.0f, 0.07f, 0.08615385f, 0);
    func_003E3D08(0xE000A, 0x332299DE, D_L01_001D85FC_00481298, D_L01_001D85A0_00481298, D_L01_001D85A4_00481298, D_L01_001D85A8_00481298, 0.005f, 0.004f);
    func_003E3D08(0xE0010, 0x332299DE, D_L01_001D85EC_00481298, D_L01_001D85F0_00481298, D_L01_001D85F4_00481298, D_L01_001D85F8_00481298, 0.005f, 0.004f);
    func_003E3D08(0xE0014, 0x332299DE, D_L01_001D860C_00481298, D_L01_001D8610_00481298, D_L01_001D8614_00481298, D_L01_001D8618_00481298, 0.005f, 0.004f);
    func_003E3D08(0xE0011, 0x332299DE, D_L01_001D85FC_00481298, D_L01_001D8600_00481298, D_L01_001D8604_00481298, D_L01_001D8608_00481298, 0.005f, 0.004f);
    func_003E3D08(0xE000C, 0x332299DE, D_L01_001D862C_00481298, D_L01_001D8630_00481298, D_L01_001D863C_00481298, D_L01_001D8640_00481298, 0.005f, 0.004f);
    func_003E3D08(0xE000D, 0x332299DE, D_L01_001D862C_00481298, D_L01_001D8634_00481298, D_L01_001D863C_00481298, D_L01_001D8640_00481298, 0.005f, 0.004f);
    func_003E3D08(0xE000E, 0x332299DE, D_L01_001D862C_00481298, D_L01_001D8638_00481298, D_L01_001D863C_00481298, D_L01_001D8640_00481298, 0.005f, 0.004f);
    func_003E3BD0(0xE000F, 0x332299DE, D_L01_001D8644, D_L01_001D8648_00481298, D_L01_001D864C, D_L01_001D8650_00481298, 0);
    func_003E3BD0(0xE0012, 0x80808080, D_L01_001D861C_00481298, D_L01_001D8620_00481298, D_L01_001D8624_00481298, D_L01_001D8628_00481298, 0);
    gui_element_set_corner_colours(0xE0009, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
    func_L01_00512BA0(0xE0009, 1, 3);
    func_003E29B8(0xE0006, 1);
    func_003E3988(0xE000B, 0x37, 0x332299DE, D_L01_001D85B4_00481298 + 0.0f * D_L01_001D85B8_00481298, D_L01_001D85BC_00481298, 1.0f, 1.0f, 0.0f);
    gui_element_set_flags(0xE0003, 0x40, 1);
    gui_element_set_flags(0xE0004, 0x40, 1);
    gui_element_set_flags(0xE0005, 0x40, 1);
    gui_element_set_flags(0xE0000, 0x40, 1);
    gui_element_set_flags(0xE0008, 0x40, 1);
    gui_element_set_flags(0xE0007, 0x40, 1);
    gui_element_set_flags(0xE0006, 0x40, 1);
    func_003E29B8(0xE0003, 1);
    func_003E29B8(0xE0008, 1);
    func_003E29B8(0xE0004, 1);
    func_003E29B8(0xE0007, 1);
    func_003E29B8(0xE0008, 1);
    func_L01_00514490_00481298(0xE0001, 0xE0003, 0xE0004, 0xE0000, 0xE000B, 0xE0009, 0xE000C, 0xE000D, 0xE000E);
    func_L01_00514490_00481298(0xE0001, 0xE0010, 0xE0011, 0xE0006, 0xE0007, 0xE0008, 0xE000F, 0xE0012, 0xE0002);
    func_003E34A0(0xE0002, 0xE0014, 0xE000A);
    gui_element_set_position(0xE000B, 0.1f, 0.1f);
    func_003E2DE0(0x13, 0xE0001);
    gui_textbox_set_options(0xE0008, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0xE0008, 0x78, 0, 0.0005f);
    func_003E3BD0(0xE0058, 0x706EC8FF, 0.630249f, 0.195417f, 0.07f, 0.08615385f, 0);
    func_003E3BD0(0xE0059, 0x706EC8FF, 0.630249f, 0.195417f, 0.07f, 0.08615385f, 0);
    func_003E3BD0(0xE005A, 0x706EC8FF, 0.630249f, 0.195417f, 0.07f, 0.08615385f, 0);
    gui_element_set_sprite(0xE0058, 0xED54);
    gui_element_set_sprite(0xE0059, 0xED52);
    gui_element_set_sprite(0xE005A, 0xED53);
    gui_element_set_visible(0xE0058, 0);
    gui_element_set_visible(0xE0059, 0);
    gui_element_set_visible(0xE005A, 0);
    gui_container_add_three(0xE0002, 0xE0058, 0xE0059, 0xE005A);

    func_003AFAA8(0xE0016);
    for (i = 0; i < 10; i++) {
        h = i + 0xE0017;
        func_003E3988(h, 0x37, 0x332299DE, D_L01_001D85B4_00481298 + (f32)i * D_L01_001D85B8_00481298, D_L01_001D85BC_00481298, 1.0f, 1.0f, 0.0f);
        func_003E30C8(0xE0016, h);
    }
    func_003AFAA8(0xE0021);
    for (i = 0; i < 10; i++) {
        h = i + 0xE0022;
        func_003E3988(h, 0x37, 0x332299DE, D_L01_001D85B4_00481298 + (f32)i * D_L01_001D85B8_00481298, D_L01_001D85C0_00481298, 1.0f, 1.0f, 0.0f);
        func_003E30C8(0xE0021, h);
    }
    func_003AFAA8(0xE002C);
    for (i = 0; i < 10; i++) {
        h = i + 0xE002D;
        func_003E3BD0(h, 0x706EC8FF, D_L01_001D85DC_00481298 + (f32)i * D_L01_001D85E0_00481298 + 0.001953f, D_L01_001D85E4_00481298 + -0.004808f, 0.07f, 0.08615385f, 0);
        func_003E30C8(0xE002C, h);
    }
    func_003AFAA8(0xE0037);
    for (i = 0; i < 10; i++) {
        h = i + 0xE0038;
        func_003E3BD0(h, 0x706EC8FF, D_L01_001D85DC_00481298 + (f32)i * D_L01_001D85B8_00481298 + 0.001953f, D_L01_001D85E8_00481298 + -0.004808f, 0.07f, 0.08615385f, 0);
        func_003E30C8(0xE0037, h);
    }
    func_003AFAA8(0xE0042);
    for (i = 0; i < 10; i++) {
        f32 x;
        f32 y;
        h = i + 0xE0043;
        x = D_L01_001D85C4_00481298 + (f32)i * D_L01_001D85C8_00481298;
        y = x + ((i == 6 || i == 8) ? 0.001953f : 0.0f);
        func_003E3BD0(h, 0x706EC8FF, y, D_L01_001D85CC_00481298 - 0.004808f, D_L01_001D85D4_00481298, D_L01_001D85D8_00481298, 0);
        gui_element_set_corner_colours(h, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
        func_L01_00512BA0(h, 1, 3);
        func_003E30C8(0xE0042, h);
    }
    func_003AFAA8(0xE004D);
    for (i = 0; i < 10; i++) {
        f32 x;
        f32 y;
        h = i + 0xE004E;
        x = D_L01_001D85C4_00481298 + (f32)i * D_L01_001D85C8_00481298;
        y = x + ((i == 6 || i == 8) ? 0.001953f : 0.0f);
        func_003E3BD0(h, 0x706EC8FF, y, D_L01_001D85D0_00481298 - 0.004808f, D_L01_001D85D4_00481298, D_L01_001D85D8_00481298, 0);
        gui_element_set_corner_colours(h, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
        func_L01_00512BA0(h, 1, 3);
        func_003E30C8(0xE004D, h);
    }
    weapon_menu_set_icons();
    func_003AFAA8(0xE0015);
    func_003E3700(0xE0015, 0xE0013, 0xE0016, 0xE0021, 0xE002C, 0xE0037, 0xE0042, 0xE004D);
    func_003E2DE0(0x11, 0xE0015);
    func_003AEF70(func_003AED40(0), D_L01_001D8584_00481298, D_L01_001D8580_00481298, D_00160C40_00481298.f4954, (s32)D_00160C40_00481298.f64C8);
    func_003E31A8(0xE0012, (s32)func_003AED40(0));
    gui_element_set_sprite(0xE0012, 0);
    gui_element_set_visible(0xE0012, 0);
    func_003E3250(0xE0012, 1, 10);
}
/* localdecomp:end func_L01_00481298 */
