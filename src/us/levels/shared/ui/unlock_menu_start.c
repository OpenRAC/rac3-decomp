#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_0049B5A8 (src/levels/shared/L01_0049B5A8.c): 8 -> 10 */
extern void *func_003AED40(s32);
extern s32 func_0037DF98(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void unlock_menu_start_us();

/* localdecomp:start func_L01_00497D48 */
typedef struct { s32 f0; s32 p4; s32 f8; s32 pC; s32 p10; u8 flag; u8 pad[3]; } UnlockMenuEntryView;
extern UnlockMenuEntryView unlock_menu_entries_us[];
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
extern void func_003B3DB8(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void gui_element_set_text_scale(s32, f32);
extern void unlock_menu_create_elements(void *);
extern void func_003E2DE0(s32, s32);
extern s32 func_003E29B8(s32, s32);
extern void func_003E31A8(s32, void *);
extern void func_003E3250(s32, s32, s32);
extern void unlock_menu_refresh_entries(void);
extern void unlock_menu_list_create(void);
extern void unlock_menu_follow_selection(void);

void unlock_menu_start_us(void) {
    f32 a;
    f32 b;
    s32 i;
    s32 n;
    UnlockMenuEntryView *p;

    i = 0;
    b = 0.0f;
    a = 1.2f;
    unlock_menu_image_loader_start();
    func_00389920(0);
    gui_title_fit_by_text_id(0x1C2, &a, &b);
    func_003B3DB8(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, func_0037DF98(0x1C2), 0xD0006, 0x124, 0xD0007, 0xCD5, b);
    gui_element_set_text_scale(0xD0005, a);
    unlock_menu_create_elements(unlock_menu_elements_us);
    func_003E2DE0(0x11, 0x4E0000);
    func_003E29B8(0x4E0005, 1);
    func_003E29B8(0x4E0006, 1);
    func_003E31A8(0x4E0009, func_003AED40(0));
    gui_element_set_sprite(0x4E0009, 0);
    gui_element_set_visible(0x4E0009, 0);
    func_003E3250(0x4E0009, 1, 10);
    unlock_menu_refresh_entries();
    unlock_menu_list_create();
    unlock_menu_selected_entry_us = -1;
    if (unlock_menu_entries_us[0].f0 != 0) {
        n = -1;
        do {
            if (unlock_menu_entries_us[i].flag) n = i;
            i++;
        } while (unlock_menu_entries_us[i].f0 != 0 && n < 0);
        unlock_menu_selected_entry_us = n;
    }
    if (unlock_menu_selected_entry_us < 0) {
        if (D_L01_001D9438 != 0) unlock_menu_selected_entry_us = 0;
    }
    if (unlock_menu_selected_entry_us >= 0) {
        gui_element_set_sprite(0x4E0009, unlock_menu_entries_us[unlock_menu_selected_entry_us].f8 + 1);
        gui_element_set_visible(0x4E0009, 1);
    }
    gui_element_set_visible(0x4E0009, 0);
    unlock_menu_shown_entry_us = -1;
    unlock_menu_follow_selection();
}
/* localdecomp:end func_L01_00497D48 */
