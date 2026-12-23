#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_build_rows.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


extern f32 save_slot_row_spacing;
extern f32 save_slot_list_top;
extern f32 save_slot_name_x;
extern f32 save_slot_name_y;
extern f32 save_slot_date_x;
extern f32 save_slot_date_y;
extern f32 save_slot_time_x;
extern f32 save_slot_time_y;
extern f32 save_slot_bolts_x;
extern f32 save_slot_bolts_y;
extern f32 save_slot_icon_y;
extern f32 save_slot_highlight_x;
extern f32 save_slot_highlight_y_offset;
extern f32 save_slot_panel_left;
extern f32 save_slot_panel_right;
extern f32 save_slot_panel_height;
extern f32 save_slot_panel_width;
extern f32 save_slot_side_panel_width;
extern s32 save_slot_counter_texts[2];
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
/* localdecomp:start func_003B6B90 */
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
extern s32 text_get(s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern void *image_loader_get(s32);

/* Builds the four save slot rows (name, date, play time, bolts, picture, panels and counter) and
   the selection highlight, and attaches them to GUI slot 0x11. */
void save_screen_build_rows(void) {
    s32 i;
    s32 row_id, name_id, counter_icon_id;
    s32 *counter_text;
    s32 text_offset;
    f32 row;
    s32 counter_text_id, no_picture_text_id, date_id, time_id, bolts_id, picture_id, panel_id, panel2_id, icon_id;
    f32 w;
    f32 h;
    f32 *highlight_x = &save_slot_highlight_x;
    s32 r;

    save_screen_text_buffers_init();
    gui_container_create_by_id(0x4C003C);
    i = 0;
    counter_text = save_slot_counter_texts;
    text_offset = 0;
    for (; i < 4; i++) {
        row = i;
        row_id = 0x4C0034 + i;
        gui_container_create_by_id(row_id);
        name_id = 0x4C0010 + i;
        r = save_screen_text_buffer(0);
        gui_text_create(name_id, r + text_offset, 0x8066CCFF, save_slot_name_x, save_slot_name_y + save_slot_list_top + save_slot_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(name_id, 1);
        gui_element_set_shadow_enabled(name_id, 1);
        counter_text_id = 0x4C0044 + i;
        gui_text_create(counter_text_id, (s32)counter_text, 0x8066CCFF, 0.66f, save_slot_bolts_y + save_slot_list_top + save_slot_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(counter_text_id, 1);
        gui_element_set_shadow_enabled(counter_text_id, 1);
        gui_element_set_visible_by_id(counter_text_id, 0);
        gui_element_set_alignment(counter_text_id, 1, 3);
        counter_icon_id = 0x4C0048 + i;
        gui_sprite_create(counter_icon_id, 0x706EC8FF, 0.638f, save_slot_icon_y + save_slot_row_spacing * row, 0.033203f, 0.04086523f, 0xEAA6);
        gui_element_set_visible_by_id(counter_icon_id, 0);
        no_picture_text_id = 0x4C0040 + i;
        r = text_get(0x238);
        gui_text_create(no_picture_text_id, r, 0x8066CCFF, 0.3475f, save_slot_list_top + 0.2195f + save_slot_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(no_picture_text_id, 1);
        gui_element_set_shadow_enabled(no_picture_text_id, 1);
        gui_element_set_visible_by_id(no_picture_text_id, 0);
        date_id = 0x4C0014 + i;
        r = save_screen_text_buffer(1);
        gui_text_create(date_id, r + text_offset, 0x8066CCFF, save_slot_date_x, save_slot_date_y + save_slot_list_top + save_slot_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(date_id, 1);
        gui_element_set_shadow_enabled(date_id, 1);
        gui_element_set_alignment(date_id, 2, 3);
        time_id = 0x4C0018 + i;
        r = save_screen_text_buffer(2);
        gui_text_create(time_id, r + text_offset, 0x8066CCFF, save_slot_time_x, save_slot_time_y + save_slot_list_top + save_slot_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(time_id, 1);
        gui_element_set_shadow_enabled(time_id, 1);
        gui_element_set_alignment(time_id, 2, 3);
        bolts_id = 0x4C001C + i;
        r = save_screen_text_buffer(3);
        gui_text_create(bolts_id, r + text_offset, 0x8066CCFF, save_slot_bolts_x, save_slot_bolts_y + save_slot_list_top + save_slot_row_spacing * row, 1.0f, 1.0f);
        gui_element_set_font(bolts_id, 1);
        gui_element_set_shadow_enabled(bolts_id, 1);
        gui_element_set_alignment(bolts_id, 2, 3);
        picture_id = 0x4C0008 + i;
        w = (save_slot_panel_left + save_slot_panel_right) * 0.5f;
        h = save_slot_panel_width - 0.007f;
        gui_sprite_create(picture_id, 0, w, save_slot_list_top + save_slot_highlight_y_offset + save_slot_row_spacing * row + 0.001953f, h, save_slot_panel_height - 0.012f - 0.001953f, 0);
        gui_element_set_flags_by_id(picture_id, 0x8000, 1);
        panel_id = 0x4C0000 + i;
        gui_outline_create(panel_id, 0x331465B7, w, save_slot_list_top + save_slot_highlight_y_offset + save_slot_row_spacing * row, save_slot_panel_width, save_slot_panel_height, 0.0035f, 0.006f);
        panel2_id = 0x4C0004 + i;
        gui_outline_create(panel2_id, 0x331465B7, 0.7618f, save_slot_list_top + save_slot_highlight_y_offset + save_slot_row_spacing * row, save_slot_side_panel_width, save_slot_panel_height, 0.0035f, 0.006f);
        icon_id = 0x4C0020 + i;
        gui_sprite_create(icon_id, 0x8066CCFF, 0.883907f, save_slot_icon_y + save_slot_row_spacing * row, 0.033203f, 0.04086523f, 0);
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
    gui_sprite_create(0x4C0038, 0x331465B7, *highlight_x, save_slot_list_top + save_slot_highlight_y_offset, 0.2925f, 0.16f, 0);
    gui_container_add(0xD000B, 0x4C0038);
    gui_slot_assign(0x11, 0x4C003C);
}
/* localdecomp:end func_003B6B90 */

extern s32 save_screen_mode_003B7288;
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003B7288 */
/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */
extern void func_00393340(s32);
extern void func_0039E9C0(s32);
extern void func_003BB5A8(s32);
extern s32 func_003BB760(s32);
extern s32 save_data_block;
extern s32 save_data_buffer;
extern s32 save_temp_block;
extern s32 save_temp_buffer;
extern s32 save_backup_block;
extern s32 save_backup_buffer;
extern u8 front_end_active_003B7288[];
extern u8 front_end_active_003B6DB0[];
extern void func_003A5748(s32, s32, s32);
typedef struct { u8 on; u8 pad[7]; } F_003B7288;
typedef struct { void (*fn)(); s32 pad; } T_003B7288;
extern s32 save_screen_mode_003B6E78;
extern F_003B7288 D_001D8A48_003B6E78[1];
extern T_003B7288 save_slot_action_handlers[1];
typedef struct { s32 a[7]; } R_003B7288;
extern R_003B7288 memory_card_state[];
extern void func_003B6C00();
extern void func_003B6CC8();
extern void func_003B6D28();
extern void func_003B6D68();
extern void func_003B6E50();
extern f32 save_slot_row_spacing_003B7288;
extern f32 save_slot_list_top_003B7288;
extern f32 save_slot_name_x_003B7288;
extern f32 save_slot_name_y_003B7288;
extern f32 save_slot_date_x_003B7288;
extern f32 save_slot_date_y_003B7288;
extern f32 save_slot_time_x_003B7288;
extern f32 save_slot_time_y_003B7288;
extern f32 save_slot_bolts_x_003B7288;
extern f32 save_slot_bolts_y_003B7288;
extern f32 save_slot_icon_y_003B7288;
extern f32 save_slot_highlight_x_003B7288;
extern f32 save_slot_highlight_y_offset_003B7288;
extern f32 save_slot_panel_left_003B7288;
extern f32 save_slot_panel_right_003B7288;
extern f32 save_slot_panel_height_003B7288;
extern f32 save_slot_panel_width_003B7288;
extern f32 save_slot_side_panel_width_003B7288;
extern s32 save_slot_counter_texts_003B7288[2];
extern void func_003BB538(void);
extern void func_003E9808();
extern s32 func_003BB4D0(u32);
extern s32 func_003E93A0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E82D8(s32, s32);
extern s32 func_003E7E80(s32, s32);
extern s32 func_003E7CE0(s32, s32, s32);
extern s32 func_003E94F0_003B6F48(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E8200(s32, s32);
extern s32 func_003E9020(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003E8E10(s32, s32, s32, s32, s32);
extern s32 func_003E89E8(s32, s32);
extern s32 func_003E8AC8(s32, s32);
extern s32 func_003E8700(s32, s32);

__asm__(".extern D_001D8A18_003B7288_003B7288, 4");
extern s32 save_screen_mode_003B7288_003B7288;
extern s32 text_get_003B7288();
extern s32 gui_frame_build_003B7288(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
/* Builds the save screen's frame, with the title for the screen's mode (`save_screen_mode`) and two
   footer texts. */
void save_screen_build_frame(void) {
    s32 title_text_id = 0;
    s32 left_text_id = 0;
    s32 right_text_id = 0;
    switch (save_screen_mode_003B7288_003B7288) {
    case 0:
        title_text_id = 0x143;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    case 1:
        title_text_id = 0x144;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    case 2:
        title_text_id = 0x14E;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    case 3:
        title_text_id = 0x1750;
        left_text_id = 0x124;
        right_text_id = 0x100;
        break;
    }
    gui_frame_build_003B7288(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 8.7f, 0xD0008, text_get_003B7288(title_text_id), 0xD0006, left_text_id, 0xD0007, right_text_id);
}
/* localdecomp:end func_003B7288 */
