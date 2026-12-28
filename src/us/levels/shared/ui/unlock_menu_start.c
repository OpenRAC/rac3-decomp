#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* NTSC-U version of `unlock_menu_start`. Constants changed from PAL to NTSC-U: 8 -> 10. */
extern void *image_loader_get_us(s32);
extern s32 text_get_us(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void unlock_menu_start_us();

/* localdecomp:start func_L01_00497D48 */
extern struct UnlockMenuEntries unlock_menu_entries_us[];
extern u8 unlock_menu_elements_us[];
extern s32 unlock_menu_selected_entry_us;
__asm__(".extern D_L01_001D943C, 4");
extern s32 D_L01_001D9438;
__asm__(".extern D_L01_001D9438, 4");
extern s32 unlock_menu_shown_entry_us;
__asm__(".extern D_L01_001D9434, 4");
extern void unlock_menu_image_loader_start(void);
extern void func_00389920(s32);
extern void gui_title_fit_by_text_id(s32, f32 *, f32 *);
extern void gui_frame_build_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void gui_element_set_text_scale(s32, f32);
extern void unlock_menu_create_elements(void *);
extern void gui_slot_assign_us(s32, s32);
extern s32 gui_element_set_font_us(s32, s32);
extern void gui_sprite_set_image_loader_by_id_us(s32, void *);
extern void gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);
extern void unlock_menu_refresh_entries(void);
extern void unlock_menu_list_create(void);
extern void unlock_menu_follow_selection(void);

/* Start callback of the unlockable-entries menu: loads buffers, builds the frame and elements,
   fills the list and shows the picture of the first unlocked entry. */
void unlock_menu_start_us(void) {
    f32 a;
    f32 b;
    s32 i;
    s32 n;
    struct UnlockMenuEntries *p;

    i = 0;
    b = 0.0f;
    a = 1.2f;
    unlock_menu_image_loader_start();
    func_00389920(0);
    gui_title_fit_by_text_id(0x1C2, &a, &b);
    gui_frame_build_us(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get_us(0x1C2), 0xD0006, ASIA_OR(0x1FE1, 0x124), 0xD0007, 0xCD5, b);
    gui_element_set_text_scale(0xD0005, a);
    unlock_menu_create_elements(unlock_menu_elements_us);
    gui_slot_assign_us(0x11, 0x4E0000);
    gui_element_set_font_us(0x4E0005, 1);
    gui_element_set_font_us(0x4E0006, 1);
    gui_sprite_set_image_loader_by_id_us(0x4E0009, image_loader_get_us(0));
    gui_element_set_sprite(0x4E0009, 0);
    gui_element_set_visible(0x4E0009, 0);
    gui_sprite_set_fade_frames_by_id_us(0x4E0009, 1, 10);
    unlock_menu_refresh_entries();
    unlock_menu_list_create();
    unlock_menu_selected_entry_us = -1;
    if (unlock_menu_entries_us[0].title_text != 0) {
        n = -1;
        do {
            if (unlock_menu_entries_us[i].unlocked) n = i;
            i++;
        } while (unlock_menu_entries_us[i].title_text != 0 && n < 0);
        unlock_menu_selected_entry_us = n;
    }
    if (unlock_menu_selected_entry_us < 0) {
        if (D_L01_001D9438 != 0) unlock_menu_selected_entry_us = 0;
    }
    if (unlock_menu_selected_entry_us >= 0) {
        gui_element_set_sprite(0x4E0009, unlock_menu_entries_us[unlock_menu_selected_entry_us].image + 1);
        gui_element_set_visible(0x4E0009, 1);
    }
    gui_element_set_visible(0x4E0009, 0);
    unlock_menu_shown_entry_us = -1;
    unlock_menu_follow_selection();
}
/* localdecomp:end func_L01_00497D48 */
