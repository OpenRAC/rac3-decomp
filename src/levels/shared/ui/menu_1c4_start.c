#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0049D5E8 */
typedef struct Menu1c4StartRow {
    s32 label_id;
    u8 pad[16];
    u8 enabled;
    u8 tail[3];
} Menu1c4StartRow;
extern char menu_1c4_prompt_format[];
extern char menu_1c4_prompt_1b84_text[8], menu_1c4_prompt_1b83_text[8];
extern s32 menu_1c4_slide_state, menu_1c4_locked_rows_browsable, menu_1c4_selected_row;
extern s32 menu_1c4_current_picture_id, menu_1c4_previous_picture_id, menu_1c4_next_picture_id;
__asm__(".extern D_L01_001D9500, 8");
__asm__(".extern D_L01_001D9520, 8");
__asm__(".extern D_L01_001D94C0, 4");
__asm__(".extern D_L01_001D94C4, 4");
__asm__(".extern D_L01_001D94C8, 4");
__asm__(".extern D_L01_001D94CC, 4");
__asm__(".extern D_L01_001D94D0, 4");
__asm__(".extern D_L01_001D94D4, 4");
extern f32 gui_screen_width_l01;
extern Menu1c4StartRow menu_1c4_rows[];
extern u8 menu_1c4_layout_table[];
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, char *);
extern void menu_1c4_image_loader_start(void);
extern s32 font_string_width(char *, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_size(s32, f32, f32);
extern void menu_1c4_gui_table_create(void *);
extern void gui_text_create(s32, char *, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_container_add(s32, s32);
extern void gui_slot_assign(s32, s32);
extern char *image_loader_get(s32);
extern void gui_sprite_set_image_loader_by_id(s32, char *);
extern void menu_1c4_refresh_rows(void);
extern s32 func_L01_00518670(s32, s32, s32);
extern void gui_element_set_font(s32, s32);
extern void menu_1c4_load_next_picture(void), menu_1c4_load_previous_picture(void);
extern s32 gui_element_set_visible(s32, s32), gui_element_set_sprite(s32, s32);
extern void gui_sprite_set_fade_frames_by_id(s32, s32, s32);

/* Enter callback of the menu titled with text 0x1C4: formats the two side prompts, builds the
   frame (shrinking a title that is too wide), layout and image widgets, selects the first
   unlocked row (or row 0 if locked rows can be browsed) and loads the pictures of the
   neighboring rows. */
void menu_1c4_start(void) {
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
    Menu1c4StartRow *row;
    Menu1c4StartRow *first_row;
    libc_sprintf(menu_1c4_prompt_1b84_text, menu_1c4_prompt_format, text_get(0x1B84));
    libc_sprintf(menu_1c4_prompt_1b83_text, menu_1c4_prompt_format, text_get(0x1B83));
    menu_1c4_slide_state = 0;
    menu_1c4_image_loader_start();
    title_width = (f32)font_string_width(text_get(0x1C4), -1, 1.2f) / gui_screen_width_l01;
    if (title_width > max_title_width) {
        title_shrunk = 1;
        title_scale = 0.58800006f / title_width;
        title_width = max_title_width;
    }
    frame_width = lerp(min_frame_width, max_frame_width, (title_width - zero) / max_title_width);
    if (frame_width > max_frame_width) frame_width = max_frame_width;
    else if (frame_width < min_frame_width) frame_width = min_frame_width;
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get(0x1C4), 0xD0006, 0x124, 0xD0007, 0xCD5, frame_width);
    gui_element_set_text(0xD0006, menu_1c4_prompt_1b84_text);
    gui_element_set_text(0xD0007, menu_1c4_prompt_1b83_text);
    if (title_shrunk) gui_element_set_size(0xD0005, title_scale, title_scale);
    menu_1c4_gui_table_create(menu_1c4_layout_table);
    gui_text_create(0x500009, text_get(0xCD5), 0x8066CCFF, 0.5f, 0.931999981f, 0.9f, 0.9f);
    gui_element_set_shadow_offset(0x500009, 0.00449999981f, 0.00449999981f);
    gui_element_set_flags(0x500009, 0x40, 1);
    gui_container_add(0x500000, 0x500009);
    gui_slot_assign(0x11, 0x500000);
    gui_sprite_set_image_loader_by_id(0x500003, image_loader_get(0));
    gui_sprite_set_image_loader_by_id(0x500004, image_loader_get(1));
    gui_sprite_set_image_loader_by_id(0x500005, image_loader_get(2));
    menu_1c4_refresh_rows();
    func_L01_00518670(0x500008, 1, 1);
    gui_element_set_font(0x500008, 1);
    menu_1c4_selected_row = -1;
    first_row = &menu_1c4_rows[i];
    if (first_row->label_id) {
        row = first_row;
        first_enabled = -1;
        while (row->label_id && first_enabled < 0) {
            if (row->enabled) first_enabled = i;
            row++;
            i++;
        }
        menu_1c4_selected_row = first_enabled;
    }
    if (menu_1c4_selected_row < 0 && menu_1c4_locked_rows_browsable != 0) menu_1c4_selected_row = 0;
    if (menu_1c4_selected_row >= 0) {
        menu_1c4_current_picture_id = 0x500003;
        menu_1c4_previous_picture_id = 0x500004;
        menu_1c4_next_picture_id = 0x500005;
        menu_1c4_load_next_picture();
        menu_1c4_load_previous_picture();
    }
    gui_element_set_visible(menu_1c4_current_picture_id, 0);
    gui_element_set_sprite(menu_1c4_current_picture_id, 0);
    gui_sprite_set_fade_frames_by_id(menu_1c4_current_picture_id, 1, 8);
}
/* localdecomp:end func_L01_0049D5E8 */
