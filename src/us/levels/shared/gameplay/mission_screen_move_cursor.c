#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0048E0C0 (src/levels/shared/L01_0048E0C0.c): 100 -> 120; 8 -> 10 */
typedef struct OptionsImageLoaderVtable { u8 p0[12]; void (*f12)(void *); } OptionsImageLoaderVtable;
typedef struct OptionsImageLoader { u8 p0[4]; OptionsImageLoaderVtable *vt; } OptionsImageLoader;
extern char *func_0037DF98(s32 id);
extern void gui_element_set_visible(s32 id, s32 v);
extern OptionsImageLoader *func_003AED40(s32);
extern s32 mission_screen_mode_us;
extern s32 mission_screen_rows_us;
extern void mission_screen_gather(void);
extern f32 D_L01_001D8CD4;
extern f32 D_L01_001D8CD8_0048A848;

/* localdecomp:start func_L01_0048A848 */
typedef struct {
    u8 p0[0x4954];
    s32 f4954;
    u8 p4958[0x5950 - 0x4958];
    u8 f5950[0x7080 - 0x5950];
    u8 f7080[10];
} MissionScreenDiscToc;

extern void func_L01_00434488(void);
extern void func_00399F90(void);
extern void mission_list_init(void);
extern u8 func_L01_00434480(void);
extern void mission_screen_gather(void);
extern char *func_0037DF98(s32 id);
extern s32 func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 pause_menu_screen(void);
extern s32 func_003E3A80(s32, char *, s32, f32, f32, f32, f32);
extern s32 func_003E29B8(s32, s32);
extern s32 func_003E30C8(s32, s32);
extern void func_L01_00514D50_0048A848(s32);
extern void gui_container_set_flags(s32, s32, s32);
extern s32 func_003E3BD0(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E3330(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 func_003E3DF0(s32, void *, s32, f32, f32, f32, f32, f32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void func_L01_00514680(s32, s32, s32);
extern s32 func_003E34A0(s32, s32, s32);
extern void gui_element_set_visible(s32 id, s32 v);
extern s32 gui_element_set_rotation(s32, f32);
extern void *func_003B5EC8(s32);
extern OptionsImageLoader *func_003AED40(s32);
extern s32 func_003AEF70(void *, s32, s32, s32, s32);
extern s32 func_003E31A8(s32, s32);
extern s32 func_003E2560(s32, s32);
extern void func_L01_00512BA0(s32, s32, s32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E34F0(s32, s32, s32, s32, s32);
extern s32 func_003E2DE0(s32, s32);
extern s32 func_003E3250(s32, s32, s32);

__asm__(".extern D_L01_001D8CB0_0048A848, 4");
__asm__(".extern D_L01_001D8C60, 4");
__asm__(".extern D_L01_001D8CB4, 4");
__asm__(".extern D_L01_001D8CB8_0048A848, 4");
__asm__(".extern D_L01_001D8CBC, 4");
__asm__(".extern D_L01_001D8CC0_0048A848, 4");
__asm__(".extern D_L01_001D8CC4_0048A848, 4");
__asm__(".extern D_L01_001D8CD4, 4");
__asm__(".extern D_L01_001D8CD8_0048A848, 4");
__asm__(".extern D_L01_001D8CF0_0048A848, 4");
__asm__(".extern D_L01_001D8CF4_0048A848, 4");
__asm__(".extern D_L01_001D8CF8_0048A848, 4");
__asm__(".extern D_L01_001D8D14, 4");
__asm__(".extern D_L01_001D8D18, 4");
__asm__(".extern D_L01_001D8D20, 4");
__asm__(".extern D_L01_001D8D28, 4");
__asm__(".extern D_L01_001D8D24, 16");
__asm__(".extern D_L01_001D8D2C, 16");
extern s32 D_L01_001D8CB0_0048A848;
extern s32 mission_screen_mode_us;
extern s32 mission_screen_rows_us;
extern s32 D_L01_001D8CB8_0048A848;
extern s32 mission_screen_first_loader_buffer_us;
extern s32 D_L01_001D8CC0_0048A848;
extern s32 D_L01_001D8CC4_0048A848;
extern f32 D_L01_001D8CD4;
extern f32 D_L01_001D8CD8_0048A848;
extern f32 D_L01_001D8CF0_0048A848;
extern f32 D_L01_001D8CF4_0048A848;
extern f32 D_L01_001D8CF8_0048A848;
extern f32 D_L01_001D8D14;
extern f32 D_L01_001D8D18;
extern f32 D_L01_001D8D20;
extern f32 D_L01_001D8D28;
extern f32 D_L01_001D8D24;
extern f32 D_L01_001D8D2C;
extern u8 D_L01_001D8D30[];
extern u8 D_L01_002BCB40[];
extern MissionScreenDiscToc D_00160C40_0048A848;

void mission_screen_start_us(void) {
    s32 i;
    s32 t;
    s32 a;
    s32 b;

    func_L01_00434488();
    func_00399F90();
    D_L01_001D8CB0_0048A848 = 0;
    mission_list_init();
    if (func_L01_00434480() != 0) {
        mission_screen_gather();
        func_L01_00434488();
    }
    func_003B3DB8(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008, func_0037DF98(0x174), 0xD0006, 0, 0xD0007, 0xCD5, 8.5f);
    if (mission_screen_mode_us == 0) {
        if (pause_menu_screen() != 2) {
            func_003E3A80(0xD000A, func_0037DF98(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
            func_003E29B8(0xD000A, 1);
            func_003E30C8(0xD000B, 0xD000A);
        }
    }
    func_L01_00514D50_0048A848(0x160000);
    func_L01_00514D50_0048A848(0x160002);
    gui_container_set_flags(0x160000, 1, 1);
    func_003E3BD0(0x160008, 0x332299DE, 0.5f, 0.5f, 0.8f, 0.05f, 0);
    func_003E30C8(0x160000, 0x160008);
    for (i = 0; i < 4; i++) {
        func_003E3A80(0x160011 + i, func_0037DF98(*(s32 *)(mission_screen_rows_us + i * 20)), 0x8066CCFF, D_L01_001D8CD8_0048A848, D_L01_001D8CD4, 1.0f, 1.0f);
        func_003E3330(0x160011 + i, 0.8f, 0.8f);
        gui_text_set_shrink_to_fit(0x160011 + i, 1);
        func_003E30C8(0x160000, 0x160011 + i);
        gui_element_set_flags(0x160011 + i, 0x40, 1);
        func_003E3BD0(0x160016 + i, 0x332299DE, D_L01_001D8CD8_0048A848, D_L01_001D8CD4, 0.77500004f, 0.006667f, 0);
        func_003E30C8(0x160000, 0x160016 + i);
    }
    func_003E3DF0(0x160003, D_L01_002BCB40, 0x8066CCFF, D_L01_001D8D20, D_L01_001D8D24, D_L01_001D8D28, D_L01_001D8D2C, 1.0f);
    gui_element_set_flags(0x160003, 0x40, 1);
    gui_textbox_set_options(0x160003, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x160003, 0x78, 0, 0.0005f);
    func_003E29B8(0x160003, 1);
    func_003E3DF0(0x160006, D_L01_001D8D30, 0x8066CCFF, D_L01_001D8D14, D_L01_001D8D18, D_L01_001D8D28, 0.061332f, 0.9f);
    gui_element_set_flags(0x160006, 0x40, 1);
    func_L01_00514680(0x160006, 1, 1);
    func_003E34A0(0x160002, 0x160003, 0x160006);
    func_003E3BD0(0x16000F, 0x332299DE, 0.322916f, 0.359167f, 0.432999f, 0.006667f, 0);
    func_003E30C8(0x160002, 0x16000F);
    func_003E3BD0(0x160009, 0x706EC8FF, D_L01_001D8CF0_0048A848, D_L01_001D8CF4_0048A848, 0.035f, 0.043076925f, 0x7569);
    gui_element_set_visible(0x160009, 0);
    gui_element_set_rotation(0x160009, 4.712389f);
    gui_element_set_flags(0x160009, 0x40, 1);
    func_003E3BD0(0x16000A, 0x706EC8FF, D_L01_001D8CF0_0048A848, D_L01_001D8CF8_0048A848, 0.035f, 0.043076925f, 0x7569);
    gui_element_set_rotation(0x16000A, 1.5707964f);
    gui_element_set_flags(0x16000A, 0x40, 1);
    gui_element_set_visible(0x16000A, 0);
    func_003E34A0(0x160000, 0x160009, 0x16000A);
    a = (s32)func_003B5EC8(0);
    b = (s32)func_003B5EC8(0);
    D_L01_001D8CB8_0048A848 = b;
    mission_screen_first_loader_buffer_us = (a + 0xF) & 0xFFFFFFF0;
    func_003AEF70(func_003AED40(0), mission_screen_first_loader_buffer_us, D_L01_001D8CB8_0048A848, D_00160C40_0048A848.f4954, (s32)D_00160C40_0048A848.f5950);
    t = (s32)func_003B5EC8(0);
    D_L01_001D8CC0_0048A848 = t;
    D_L01_001D8CC4_0048A848 = (t + 0x8C0F) & 0xFFFFFFF0;
    func_003AEF70(func_003AED40(1), D_L01_001D8CC0_0048A848, D_L01_001D8CC4_0048A848, D_00160C40_0048A848.f4954, (s32)D_00160C40_0048A848.f7080);
    func_003E3BD0(0x160004, 0x80808080, 0.742f, 0.437f, 0.3399f, 0.3415f, 0);
    func_003E31A8(0x160004, (s32)func_003AED40(0));
    func_003E30C8(0x160002, 0x160004);
    func_003E3BD0(0x160010, 0x80808080, 0.5025f, 0.195f, 0.8175f, 0.10576f, 0);
    func_003E31A8(0x160010, (s32)func_003AED40(1));
    gui_element_set_flags(0x160010, 0x8000, 1);
    func_003E30C8(0x160002, 0x160010);
    func_003E3A80(0x160007, 0, 0xC066CCFF, 0.89f, 0.22f, 1.0f, 1.0f);
    func_003E29B8(0x160007, 1);
    func_003E2560(0x160007, 1);
    func_L01_00512BA0(0x160007, 2, 3);
    func_003E30C8(0x160002, 0x160007);
    func_003E3D08(0x16000D, 0x332299DE, 0.5f, 0.195f, 0.825f, 0.1145f, 0.0035f, 0.006f);
    func_003E3D08(0x16000B, 0x332299DE, 0.3245f, 0.43433f, 0.475f, 0.352f, 0.0035f, 0.006f);
    func_003E3D08(0x16000C, 0x332299DE, 0.74f, 0.43433f, 0.34425f, 0.352f, 0.0035f, 0.006f);
    func_003E3D08(0x16000E, 0x332299DE, 0.5f, 0.739f, 0.825f, 0.246f, 0.0035f, 0.006f);
    func_003E34F0(0x160002, 0x16000B, 0x16000C, 0x16000E, 0x16000D);
    func_003E2DE0(0x11, 0x160000);
    func_003E2DE0(0x12, 0x160002);
    gui_element_set_visible(0x160004, 0);
    func_003E3250(0x160004, 1, 10);
}
/* localdecomp:end func_L01_0048A848 */
