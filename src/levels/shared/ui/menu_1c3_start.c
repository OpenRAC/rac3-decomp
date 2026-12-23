#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7058 - 0x4958];
    u8 fX[1];
} S_func_00498868;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockEntry;
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern void *image_loader_get(s32);
extern s32 *list_widget_get(s32);
extern s32 text_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void menu_1c3_start();

/* localdecomp:start func_L01_0049C688 */
typedef struct Menu1c3Row {
    s32 label_id;
    u8 pad[16];
    u8 enabled;
    u8 tail[3];
} Menu1c3Row;
extern s32 menu_1c3_shown_row, D_L01_001D9470, menu_1c3_saved_selection, menu_1c3_selected_row;
__asm__(".extern D_L01_001D9468, 4");
__asm__(".extern D_L01_001D9470, 4");
__asm__(".extern D_L01_001D9474, 4");
__asm__(".extern D_L01_001D9478, 4");
extern f32 gui_screen_width_l01;
extern Menu1c3Row menu_1c3_rows[];
extern u8 menu_1c3_layout_table[];
extern void menu_1c3_image_loader_start(void);
extern s32 font_string_width(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void menu_1c3_gui_table_create(void *);
extern void gui_slot_assign(s32, s32);
extern void gui_sprite_set_image_loader_by_id(s32, void *);
extern void menu_1c3_refresh_rows(void);
extern void menu_1c3_list_create(void);
extern void list_widget_select_row(s32 *, s32);
extern void gui_sprite_set_fade_frames_by_id(s32, s32, s32);

/* Enter callback of the menu titled with text 0x1C3: builds the frame (shrinking a title that is
   too wide), the layout and the list of unlocked rows, selects a first row and restores the list
   position saved on the last visit. */
void menu_1c3_start(void) {
    s32 i = 0;
    s32 title_shrunk = 0;
    f32 frame_width;
    f32 title_width;
    f32 max_title_width = 0.49f;
    f32 min_frame_width = 6.0f;
    f32 max_frame_width = 11.0f;
    f32 title_scale = 0.0f;
    f32 zero = 0.0f;
    s32 first_enabled;
    Menu1c3Row *row;
    Menu1c3Row *first_row;
    menu_1c3_image_loader_start();
    title_width = (f32)font_string_width(text_get(0x1C3), -1, 1.2f) / gui_screen_width_l01;
    if (title_width > max_title_width) {
        title_shrunk = 1;
        title_scale = 0.58800006f / title_width;
        title_width = max_title_width;
    }
    frame_width = lerp(min_frame_width, max_frame_width, (title_width - zero) / max_title_width);
    if (frame_width > max_frame_width) frame_width = max_frame_width;
    else if (frame_width < min_frame_width) frame_width = min_frame_width;
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get(0x1C3), 0xD0006, 0x124, 0xD0007, 0xCD5, frame_width);
    if (title_shrunk) gui_element_set_size(0xD0005, title_scale, title_scale);
    menu_1c3_gui_table_create(menu_1c3_layout_table);
    gui_slot_assign(0x11, 0x4E0000);
    gui_sprite_set_image_loader_by_id(0x4E0003, image_loader_get(1));
    gui_element_set_sprite(0x4E0003, 0);
    menu_1c3_refresh_rows();
    menu_1c3_list_create();
    menu_1c3_selected_row = -1;
    first_row = &menu_1c3_rows[i];
    if (first_row->label_id) {
        row = first_row;
        first_enabled = -1;
        while (row->label_id && first_enabled < 0) {
            if (row->enabled) first_enabled = i;
            row++;
            i++;
        }
        menu_1c3_selected_row = first_enabled;
    }
    if (menu_1c3_selected_row < 0 && D_L01_001D9470 != 0) menu_1c3_selected_row = 0;
    if (menu_1c3_saved_selection >= 0) list_widget_select_row(list_widget_get(0), menu_1c3_saved_selection);
    menu_1c3_saved_selection = -1;
    menu_1c3_shown_row = -1;
    gui_element_set_visible(0x4E0003, 0);
    gui_sprite_set_fade_frames_by_id(0x4E0003, 1, 8);
}
/* localdecomp:end func_L01_0049C688 */
