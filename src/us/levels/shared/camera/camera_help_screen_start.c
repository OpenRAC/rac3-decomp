#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"

/* NTSC-U version of `camera_help_screen_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern void camera_help_screen_start_us();

/* localdecomp:start func_L01_00496498 */
extern u8 camera_setting_us[];
extern s32 camera_help_entry_count_us;
__asm__(".extern D_L01_001D931C, 4");
extern struct CameraHelpEntries *camera_help_entries_us;
__asm__(".extern D_L01_001D9318, 4");
extern char D_L01_001D9360[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9360, 8");
extern struct CameraHelpEntries camera_help_third_person_entries_us[];
extern struct CameraHelpEntries camera_help_lock_strafe_entries_us[];
extern struct CameraHelpEntries camera_help_first_person_entries_us[];
extern u8 camera_help_layout_us[];
extern void camera_help_image_loader_start(void);
extern void camera_help_list_create(void);
extern void func_00389920(s32);
extern void gui_title_fit_text(s32, f32 *, f32 *);
extern s32 text_get_us(s32);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_create_from_table(void *);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_slot_assign_us(s32, s32);
extern void gui_element_set_font_us(s32, s32);
extern void *image_loader_get_us(s32);
extern void gui_sprite_set_image_loader_by_id_us(s32, void *);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern void gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_textbox_restart(s32);

/* Start callback of the camera-dependent help list (probably controls help): picks the entry
   table for the camera option (third person, lock-strafe or first person), builds the frame and
   elements and attaches the image loader to the picture. */
void camera_help_screen_start_us(void) {
    f32 scale = 1.0f;
    f32 width = 0.0f;

    switch (camera_setting_us[0]) {
    case 0:
        camera_help_entry_count_us = 14;
        camera_help_entries_us = camera_help_third_person_entries_us;
        break;
    case 1:
        camera_help_entry_count_us = 9;
        camera_help_entries_us = camera_help_lock_strafe_entries_us;
        break;
    case 2:
        camera_help_entry_count_us = 6;
        camera_help_entries_us = camera_help_first_person_entries_us;
        break;
    }
    camera_help_image_loader_start();
    camera_help_list_create();
    func_00389920(0);
    gui_title_fit_text(0x113, &scale, &width);
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get_us(0x113), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, width);
    gui_element_set_text(0xD0006, (s32)D_L01_001D9360);
    gui_create_from_table(camera_help_layout_us);
    gui_element_set_size(0xD0005, scale, scale);
    gui_slot_assign_us(0x11, 0x4B0000);
    gui_element_set_font_us(0x4B0005, 1);
    gui_element_set_font_us(0x4B0006, 1);
    gui_sprite_set_image_loader_by_id_us(0x4B0009, image_loader_get_us(0));
    gui_element_set_sprite(0x4B0009, 0);
    gui_element_set_visible(0x4B0009, 0);
    gui_sprite_set_fade_frames_by_id_us(0x4B0009, 1, 10);
    gui_textbox_set_options(0x4B0006, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x4B0006, 0x78, 0, 0.0005f);
    gui_textbox_restart(0x4B0006);
}
/* localdecomp:end func_L01_00496498 */
