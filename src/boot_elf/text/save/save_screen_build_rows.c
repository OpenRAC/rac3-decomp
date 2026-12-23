#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_build_rows.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *image_loader_get(s32);
extern void *image_loader_get();
extern s32 text_get();
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern void temp_buffer_set_override(s32);
extern void save_data_build(s32);
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);
extern s32 save_data_block;
extern s32 save_data_buffer;
extern s32 save_temp_block;
extern s32 save_temp_buffer;
extern s32 save_backup_block;
extern s32 save_backup_buffer;
extern u8 front_end_active[];
extern u8 front_end_active_003B6DB0[];
extern s32 level_sound_play(s32, s32, s32);
typedef struct { u8 on; u8 pad[7]; } F;
typedef struct { void (*fn)(); s32 pad; } T;
extern s32 save_screen_mode;
extern F D_001D8A48_003B6E78[1];
extern T save_slot_action_handlers[1];
typedef struct { s32 a[7]; } R;
extern R memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
extern void save_slot_action_empty();

/* localdecomp:start func_003B6F48 */
__asm__(".extern D_001D8A68, 4");
__asm__(".extern D_001D8A6C, 4");
__asm__(".extern D_001D8A70, 4");
__asm__(".extern D_001D8A74, 4");
__asm__(".extern D_001D8A78, 4");
__asm__(".extern D_001D8A7C, 4");
__asm__(".extern D_001D8A80, 4");
__asm__(".extern D_001D8A84, 4");
__asm__(".extern D_001D8A88, 4");
__asm__(".extern D_001D8A8C, 4");
__asm__(".extern D_001D8A90, 4");
__asm__(".extern D_001D8A94, 4");
__asm__(".extern D_001D8A98, 4");
__asm__(".extern D_001D8AD0, 4");
__asm__(".extern D_001D8AD4, 4");
__asm__(".extern D_001D8AD8, 4");
__asm__(".extern D_001D8ADC, 4");
__asm__(".extern D_001D8AE0, 4");
__asm__(".extern D_001D8AC0, 8");
extern f32 save_row_spacing;
extern f32 save_rows_top;
extern f32 save_name_x;
extern f32 save_name_y;
extern f32 save_date_x;
extern f32 save_date_y;
extern f32 save_time_x;
extern f32 save_time_y;
extern f32 save_bolts_x;
extern f32 save_bolts_y;
extern f32 save_row_icon_y;
extern f32 save_highlight_x;
extern f32 save_row_panel_y;
extern f32 save_picture_left;
extern f32 save_picture_right;
extern f32 save_panel_height;
extern f32 save_picture_panel_width;
extern f32 save_info_panel_width;
extern s32 save_counter_text[2];
extern void save_screen_text_buffers_init(void);
extern void gui_container_create_by_id();
extern s32 save_screen_text_buffer(u32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* Builds the four save slot rows (name, date, play time, bolts, picture, panels and counter) and
   the selection highlight. */
void save_screen_build_rows(void) {
    s32 i;
    s32 row_id, name_id, counter_icon_id;
    s32 *counter_text;
    s32 text_offset;
    f32 row;
    s32 counter_text_id, no_picture_text_id, date_id, time_id, bolts_id, picture_id, panel_id, panel2_id, icon_id;
    f32 w;
    f32 h;
    f32 *highlight_x = &save_highlight_x;
    s32 r;

    save_screen_text_buffers_init();
    gui_container_create_by_id(0x4C003C);
    i = 0;
    counter_text = save_counter_text;
    text_offset = 0;
    for (; i < 4; i++) {
        row = i;
        row_id = 0x4C0034 + i;
        gui_container_create_by_id(row_id);
        name_id = 0x4C0010 + i;
        r = save_screen_text_buffer(0);
        gui_text_create(name_id, r + text_offset, 0x8066CCFF, save_name_x, save_name_y + save_rows_top + save_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(name_id, 1);
        gui_element_set_shadow_enabled(name_id, 1);
        counter_text_id = 0x4C0044 + i;
        gui_text_create(counter_text_id, (s32)counter_text, 0x8066CCFF, 0.66f, save_bolts_y + save_rows_top + save_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(counter_text_id, 1);
        gui_element_set_shadow_enabled(counter_text_id, 1);
        gui_element_set_visible_by_id(counter_text_id, 0);
        gui_element_set_alignment(counter_text_id, 1, 3);
        counter_icon_id = 0x4C0048 + i;
        gui_sprite_create(counter_icon_id, 0x706EC8FF, 0.638f, save_row_icon_y + save_row_spacing * row, 0.033203f, 0.04086523f, 0xEAA6);
        gui_element_set_visible_by_id(counter_icon_id, 0);
        no_picture_text_id = 0x4C0040 + i;
        r = text_get(0x238);
        gui_text_create(no_picture_text_id, r, 0x8066CCFF, 0.3475f, save_rows_top + 0.2195f + save_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(no_picture_text_id, 1);
        gui_element_set_shadow_enabled(no_picture_text_id, 1);
        gui_element_set_visible_by_id(no_picture_text_id, 0);
        date_id = 0x4C0014 + i;
        r = save_screen_text_buffer(1);
        gui_text_create(date_id, r + text_offset, 0x8066CCFF, save_date_x, save_date_y + save_rows_top + save_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(date_id, 1);
        gui_element_set_shadow_enabled(date_id, 1);
        gui_element_set_alignment(date_id, 2, 3);
        time_id = 0x4C0018 + i;
        r = save_screen_text_buffer(2);
        gui_text_create(time_id, r + text_offset, 0x8066CCFF, save_time_x, save_time_y + save_rows_top + save_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(time_id, 1);
        gui_element_set_shadow_enabled(time_id, 1);
        gui_element_set_alignment(time_id, 2, 3);
        bolts_id = 0x4C001C + i;
        r = save_screen_text_buffer(3);
        gui_text_create(bolts_id, r + text_offset, 0x8066CCFF, save_bolts_x, save_bolts_y + save_rows_top + save_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(bolts_id, 1);
        gui_element_set_shadow_enabled(bolts_id, 1);
        gui_element_set_alignment(bolts_id, 2, 3);
        picture_id = 0x4C0008 + i;
        w = (save_picture_left + save_picture_right) * 0.5f;
        h = save_picture_panel_width - 0.007f;
        gui_sprite_create(picture_id, 0, w, save_rows_top + save_row_panel_y + save_row_spacing * row + 0.001953f, h, save_panel_height - 0.012f - 0.001953f, 0);
        gui_element_set_flags_by_id(picture_id, 0x8000, 1);
        panel_id = 0x4C0000 + i;
        gui_outline_create(panel_id, 0x331465B7, w, save_rows_top + save_row_panel_y + save_row_spacing * row, save_picture_panel_width, save_panel_height, 0.0035f, 0.006f);
        panel2_id = 0x4C0004 + i;
        gui_outline_create(panel2_id, 0x331465B7, 0.7618f, save_rows_top + save_row_panel_y + save_row_spacing * row, save_info_panel_width, save_panel_height, 0.0035f, 0.006f);
        icon_id = 0x4C0020 + i;
        gui_sprite_create(icon_id, 0x8066CCFF, 0.883907f, save_row_icon_y + save_row_spacing * row, 0.033203f, 0.04086523f, 0);
        gui_sprite_set_sprite_by_id(icon_id, 0xED26);
        gui_container_add_seven(row_id, name_id, date_id, time_id, bolts_id, picture_id, panel_id, panel2_id);
        gui_container_add_four(row_id, icon_id, no_picture_text_id, counter_text_id, counter_icon_id);
        gui_container_add(0x4C003C, row_id);
        if (i < 4) {
            gui_sprite_set_image_loader_by_id(picture_id, (s32)image_loader_get(i));
            gui_sprite_set_sprite_by_id(picture_id, 0);
        }
        counter_text++;
        text_offset += 0x20;
    }
    gui_sprite_create(0x4C0038, 0x331465B7, *highlight_x, save_rows_top + save_row_panel_y, 0.2925f, 0.16f, 0);
    gui_container_add(0xD000B, 0x4C0038);
    gui_slot_assign(0x11, 0x4C003C);
}
/* localdecomp:end func_003B6F48 */
