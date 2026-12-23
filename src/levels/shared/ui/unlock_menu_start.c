#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern void *image_loader_get(s32);
extern s32 text_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void unlock_menu_start();

/* localdecomp:start func_L01_0049B5A8 */
typedef struct { s32 title_text; s32 p4; s32 image; s32 pC; s32 p10; u8 unlocked; u8 pad[3]; } UnlockMenuEntryView;
extern UnlockMenuEntryView unlock_menu_entries[];
extern u8 unlock_menu_elements[];
extern s32 unlock_menu_selected_entry;
__asm__(".extern D_L01_001D940C, 4");
extern s32 D_L01_001D9408;
__asm__(".extern D_L01_001D9408, 4");
extern s32 unlock_menu_shown_entry;
__asm__(".extern D_L01_001D9404, 4");
extern void unlock_menu_image_loader_start(void);
extern void font_select(s32);
extern void gui_title_fit_by_text_id(s32, f32 *, f32 *);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_element_set_text_scale(s32, f32);
extern void unlock_menu_create_elements(void *);
extern void gui_slot_assign(s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern void gui_sprite_set_image_loader_by_id(s32, void *);
extern void gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void unlock_menu_refresh_entries(void);
extern void unlock_menu_list_create(void);
extern void unlock_menu_follow_selection(void);

/* Start callback of the unlockable-entries menu: loads buffers, builds the frame and elements,
   fills the list and shows the picture of the first unlocked entry. */
void unlock_menu_start(void) {
    f32 title_scale;
    f32 title_angle;
    s32 i;
    s32 first_unlocked;
    UnlockMenuEntryView *p;

    i = 0;
    title_angle = 0.0f;
    title_scale = 1.2f;
    unlock_menu_image_loader_start();
    font_select(0);
    gui_title_fit_by_text_id(0x1C2, &title_scale, &title_angle);
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, 0xD0008, text_get(0x1C2), 0xD0006, 0x124, 0xD0007, 0xCD5, title_angle);
    gui_element_set_text_scale(0xD0005, title_scale);
    unlock_menu_create_elements(unlock_menu_elements);
    gui_slot_assign(0x11, 0x4E0000);
    gui_element_set_font(0x4E0005, 1);
    gui_element_set_font(0x4E0006, 1);
    gui_sprite_set_image_loader_by_id(0x4E0009, image_loader_get(0));
    gui_element_set_sprite(0x4E0009, 0);
    gui_element_set_visible(0x4E0009, 0);
    gui_sprite_set_fade_frames_by_id(0x4E0009, 1, 8);
    unlock_menu_refresh_entries();
    unlock_menu_list_create();
    unlock_menu_selected_entry = -1;
    if (unlock_menu_entries[0].title_text != 0) {
        first_unlocked = -1;
        do {
            if (unlock_menu_entries[i].unlocked) first_unlocked = i;
            i++;
        } while (unlock_menu_entries[i].title_text != 0 && first_unlocked < 0);
        unlock_menu_selected_entry = first_unlocked;
    }
    if (unlock_menu_selected_entry < 0) {
        if (D_L01_001D9408 != 0) unlock_menu_selected_entry = 0;
    }
    if (unlock_menu_selected_entry >= 0) {
        gui_element_set_sprite(0x4E0009, unlock_menu_entries[unlock_menu_selected_entry].image + 1);
        gui_element_set_visible(0x4E0009, 1);
    }
    gui_element_set_visible(0x4E0009, 0);
    unlock_menu_shown_entry = -1;
    unlock_menu_follow_selection();
}
/* localdecomp:end func_L01_0049B5A8 */
