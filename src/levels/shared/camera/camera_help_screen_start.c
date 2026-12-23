#include "common.h"
#include "names/levels/boot_elf.h"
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
extern void camera_help_screen_start();

/* localdecomp:start func_L01_00499CD8 */
extern u8 camera_setting[];
extern s32 camera_help_entry_count;
__asm__(".extern D_L01_001D92EC, 4");
extern E_496DC0 *camera_help_entries;
__asm__(".extern D_L01_001D92E8, 4");
extern char D_L01_001D9330[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9330, 8");
extern E_496DC0 camera_help_third_person_entries[];
extern E_496DC0 camera_help_lock_strafe_entries[];
extern E_496DC0 camera_help_first_person_entries[];
extern u8 camera_help_layout[];
extern void camera_help_image_loader_start(void);
extern void camera_help_list_create(void);
extern void font_select(s32);
extern void gui_title_fit_text(s32, f32 *, f32 *);
extern s32 text_get(s32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_element_set_text(s32, s32);
extern void gui_create_from_table(void *);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_slot_assign(s32, s32);
extern void gui_element_set_font(s32, s32);
extern void *image_loader_get(s32);
extern void gui_sprite_set_image_loader_by_id(s32, void *);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern void gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_textbox_restart(s32);

/* Start callback of the camera-dependent help list (probably controls help): picks the entry
   table for the camera option (third person, lock-strafe or first person), builds the frame and
   elements and attaches the image loader to the picture. */
void camera_help_screen_start(void) {
    f32 title_scale = 1.0f;
    f32 title_angle = 0.0f;

    switch (camera_setting[0]) {
    case 0:
        camera_help_entry_count = 14;
        camera_help_entries = camera_help_third_person_entries;
        break;
    case 1:
        camera_help_entry_count = 9;
        camera_help_entries = camera_help_lock_strafe_entries;
        break;
    case 2:
        camera_help_entry_count = 6;
        camera_help_entries = camera_help_first_person_entries;
        break;
    }
    camera_help_image_loader_start();
    camera_help_list_create();
    font_select(0);
    gui_title_fit_text(0x113, &title_scale, &title_angle);
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get(0x113), 0xD0006, 0x124, 0xD0007, 0xCD5, title_angle);
    gui_element_set_text(0xD0006, (s32)D_L01_001D9330);
    gui_create_from_table(camera_help_layout);
    gui_element_set_size(0xD0005, title_scale, title_scale);
    gui_slot_assign(0x11, 0x4B0000);
    gui_element_set_font(0x4B0005, 1);
    gui_element_set_font(0x4B0006, 1);
    gui_sprite_set_image_loader_by_id(0x4B0009, image_loader_get(0));
    gui_element_set_sprite(0x4B0009, 0);
    gui_element_set_visible(0x4B0009, 0);
    gui_sprite_set_fade_frames_by_id(0x4B0009, 1, 8);
    gui_textbox_set_options(0x4B0006, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x4B0006, 0x78, 0, 0.0005f);
    gui_textbox_restart(0x4B0006);
}
/* localdecomp:end func_L01_00499CD8 */
