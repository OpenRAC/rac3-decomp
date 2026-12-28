#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `mission_screen_start`. Constants changed from PAL to NTSC-U: 100 -> 120; 8 ->
 * 10.
 */
extern char *text_get_us(s32 id);
extern void gui_element_set_visible(s32 id, s32 v);
extern OptionsImageLoader *image_loader_get_us(s32);
extern s32 mission_screen_mode_us;
extern s32 mission_screen_rows_us;
extern void mission_screen_gather(void);
extern f32 D_L01_001D8CD4;
extern f32 D_L01_001D8CD8_0048A848;

/* localdecomp:start func_L01_0048A848 */
typedef struct {
    u8 unk_00[0x4954 + DISC_TOC_SHIFT];
    s32 unk_4954;
    u8 unk_4958[0x5950 - 0x4958];
    u8 unk_5950[0x7080 - 0x5950];
    u8 unk_7080[10];
} MissionScreenDiscToc;

extern void func_L01_00434488(void);
extern void objectives_refresh_all_us(void);
extern void mission_list_init(void);
extern u8 func_L01_00434480(void);
extern s32 gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 pause_menu_screen(void);
extern s32 gui_text_create_us(s32, char *, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern void func_L01_00514D50_0048A848(s32);
extern void gui_container_set_flags(s32, s32, s32);
extern s32 gui_sprite_create_us(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_text_box_create_us(s32, void *, s32, f32, f32, f32, f32, f32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_container_set_flags_l01(s32, s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern s32 gui_element_set_rotation(s32, f32);
extern void *buffer_pool_take_us(s32);
extern s32 image_loader_configure_us(void *, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id_us(s32, s32);
extern s32 gui_element_set_shadow_enabled_us(s32, s32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern s32 gui_outline_create_us(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_four_us(s32, s32, s32, s32, s32);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);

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
extern s32 D_L01_001D8CB8_0048A848;
extern s32 mission_screen_first_loader_buffer_us;
extern s32 D_L01_001D8CC0_0048A848;
extern s32 D_L01_001D8CC4_0048A848;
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


/* Start callback of the mission screen: gathers the list and builds the frame, the four rows, the
   highlight, the detail pane, the scroll arrows and the outlines, and sets up two image loaders
   with their buffers. */
void mission_screen_start_us(void) {
    s32 i;
    s32 t;
    s32 a;
    s32 b;

    func_L01_00434488();
    objectives_refresh_all_us();
    D_L01_001D8CB0_0048A848 = 0;
    mission_list_init();
    if (func_L01_00434480() != 0) {
        mission_screen_gather();
        func_L01_00434488();
    }
    gui_frame_build_us(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008, text_get_us(0x174), 0xD0006, 0, 0xD0007, 0xCD5, 8.5f);
    if (mission_screen_mode_us == 0) {
        if (pause_menu_screen() != 2) {
            gui_text_create_us(0xD000A, text_get_us(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
            gui_element_set_font_us(0xD000A, 1);
            gui_container_add_us(0xD000B, 0xD000A);
        }
    }
    func_L01_00514D50_0048A848(0x160000);
    func_L01_00514D50_0048A848(0x160002);
    gui_container_set_flags(0x160000, 1, 1);
    gui_sprite_create_us(0x160008, 0x332299DE, 0.5f, 0.5f, 0.8f, 0.05f, 0);
    gui_container_add_us(0x160000, 0x160008);
    for (i = 0; i < 4; i++) {
        gui_text_create_us(0x160011 + i, text_get_us(((MissionScreenRowEntry *)mission_screen_rows_us)[i].unk_00), 0x8066CCFF, D_L01_001D8CD8_0048A848, D_L01_001D8CD4, 1.0f, 1.0f);
        gui_text_set_fit_us(0x160011 + i, 0.8f, 0.8f);
        gui_text_set_shrink_to_fit(0x160011 + i, 1);
        gui_container_add_us(0x160000, 0x160011 + i);
        gui_element_set_flags(0x160011 + i, 0x40, 1);
        gui_sprite_create_us(0x160016 + i, 0x332299DE, D_L01_001D8CD8_0048A848, D_L01_001D8CD4, 0.77500004f, 0.006667f, 0);
        gui_container_add_us(0x160000, 0x160016 + i);
    }
    gui_text_box_create_us(0x160003, D_L01_002BCB40, 0x8066CCFF, D_L01_001D8D20, D_L01_001D8D24, D_L01_001D8D28, D_L01_001D8D2C, 1.0f);
    gui_element_set_flags(0x160003, 0x40, 1);
    gui_textbox_set_options(0x160003, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x160003, 0x78, 0, 0.0005f);
    gui_element_set_font_us(0x160003, 1);
    gui_text_box_create_us(0x160006, D_L01_001D8D30, 0x8066CCFF, D_L01_001D8D14, D_L01_001D8D18, D_L01_001D8D28, 0.061332f, 0.9f);
    gui_element_set_flags(0x160006, 0x40, 1);
    gui_container_set_flags_l01(0x160006, 1, 1);
    gui_container_add_two_us(0x160002, 0x160003, 0x160006);
    gui_sprite_create_us(0x16000F, 0x332299DE, 0.322916f, 0.359167f, 0.432999f, 0.006667f, 0);
    gui_container_add_us(0x160002, 0x16000F);
    gui_sprite_create_us(0x160009, 0x706EC8FF, D_L01_001D8CF0_0048A848, D_L01_001D8CF4_0048A848, 0.035f, 0.043076925f, 0x7569);
    gui_element_set_visible(0x160009, 0);
    gui_element_set_rotation(0x160009, 4.712389f);
    gui_element_set_flags(0x160009, 0x40, 1);
    gui_sprite_create_us(0x16000A, 0x706EC8FF, D_L01_001D8CF0_0048A848, D_L01_001D8CF8_0048A848, 0.035f, 0.043076925f, 0x7569);
    gui_element_set_rotation(0x16000A, 1.5707964f);
    gui_element_set_flags(0x16000A, 0x40, 1);
    gui_element_set_visible(0x16000A, 0);
    gui_container_add_two_us(0x160000, 0x160009, 0x16000A);
    a = (s32)buffer_pool_take_us(0);
    b = (s32)buffer_pool_take_us(0);
    D_L01_001D8CB8_0048A848 = b;
    mission_screen_first_loader_buffer_us = (a + 0xF) & 0xFFFFFFF0;
    image_loader_configure_us(image_loader_get_us(0), mission_screen_first_loader_buffer_us, D_L01_001D8CB8_0048A848, D_00160C40_0048A848.unk_4954, (s32)D_00160C40_0048A848.unk_5950);
    t = (s32)buffer_pool_take_us(0);
    D_L01_001D8CC0_0048A848 = t;
    D_L01_001D8CC4_0048A848 = (t + 0x8C0F) & 0xFFFFFFF0;
    image_loader_configure_us(image_loader_get_us(1), D_L01_001D8CC0_0048A848, D_L01_001D8CC4_0048A848, D_00160C40_0048A848.unk_4954, (s32)D_00160C40_0048A848.unk_7080);
    gui_sprite_create_us(0x160004, 0x80808080, 0.742f, 0.437f, 0.3399f, 0.3415f, 0);
    gui_sprite_set_image_loader_by_id_us(0x160004, (s32)image_loader_get_us(0));
    gui_container_add_us(0x160002, 0x160004);
    gui_sprite_create_us(0x160010, 0x80808080, 0.5025f, 0.195f, 0.8175f, 0.10576f, 0);
    gui_sprite_set_image_loader_by_id_us(0x160010, (s32)image_loader_get_us(1));
    gui_element_set_flags(0x160010, 0x8000, 1);
    gui_container_add_us(0x160002, 0x160010);
    gui_text_create_us(0x160007, 0, 0xC066CCFF, 0.89f, 0.22f, 1.0f, 1.0f);
    gui_element_set_font_us(0x160007, 1);
    gui_element_set_shadow_enabled_us(0x160007, 1);
    gui_element_set_flags_level(0x160007, 2, 3);
    gui_container_add_us(0x160002, 0x160007);
    gui_outline_create_us(0x16000D, 0x332299DE, 0.5f, 0.195f, 0.825f, 0.1145f, 0.0035f, 0.006f);
    gui_outline_create_us(0x16000B, 0x332299DE, 0.3245f, 0.43433f, 0.475f, 0.352f, 0.0035f, 0.006f);
    gui_outline_create_us(0x16000C, 0x332299DE, 0.74f, 0.43433f, 0.34425f, 0.352f, 0.0035f, 0.006f);
    gui_outline_create_us(0x16000E, 0x332299DE, 0.5f, 0.739f, 0.825f, 0.246f, 0.0035f, 0.006f);
    gui_container_add_four_us(0x160002, 0x16000B, 0x16000C, 0x16000E, 0x16000D);
    gui_slot_assign_us(0x11, 0x160000);
    gui_slot_assign_us(0x12, 0x160002);
    gui_element_set_visible(0x160004, 0);
    gui_sprite_set_fade_frames_by_id_us(0x160004, 1, 10);
}
/* localdecomp:end func_L01_0048A848 */
