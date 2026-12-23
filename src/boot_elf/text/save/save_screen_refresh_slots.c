#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_screen_refresh_slots.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
extern s32 save_screen_mode_003B6E78;
extern F D_001D8A48_003B6E78[1];
extern T save_slot_action_handlers[1];
typedef struct { s32 a[7]; } R;
extern R memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
extern void save_slot_action_empty();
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
extern s32 save_screen_mode_003B7640;
extern s32 text_get();
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_003B7748 */
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 level_picture_id(s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern char save_row_name_format[];
extern char save_row_empty_date_text[];
extern char save_row_time_format[];
extern char save_row_empty_bolts_text[];
extern char save_row_date_format[];
extern char save_row_bolts_format[];
extern char save_row_counter_format[];
typedef struct { s32 f0; s32 f4; } LevelNameTextIds;
extern LevelNameTextIds message_screen_text_ids[];
typedef struct {
    s32 state;
    s32 score;
    s32 count;
    s32 time;
    u8 pad10[5];
    u8 b[3];
    u8 pad18[4];
} SaveSlotSummary;
typedef struct {
    u8 pad0[0x30];
    SaveSlotSummary slots[4];
} SaveSlotListRecord;
extern SaveSlotListRecord memory_card_state_003B7748;

/* Refreshes the text and picture of all four save slots: location name, date, play time as hours
   and minutes, bolts and the counter. A slot whose level is 0 or less is shown as empty. */
void save_screen_refresh_slots(void) {
    s32 play_frames, picture;
    s32 i;
    s32 level;
    s32 text_id;
    s32 text;
    s32 hours;
    s32 minutes;
    s32 value;

    for (i = 0; i < 4; i++) {
        gui_element_set_colour_by_id(i + 0x4C0008, 0x80808080);
        level = memory_card_state_003B7748.slots[i].state;
        if (level <= 0) {
            s32 text = save_screen_text_buffer(0) + i * 0x20;
            libc_sprintf((char *)text, save_row_name_format, text_get(0x238));
            libc_sprintf((char *)(save_screen_text_buffer(1) + i * 0x20), save_row_empty_date_text);
            libc_sprintf((char *)(save_screen_text_buffer(2) + i * 0x20), save_row_time_format, 0, 0);
            libc_sprintf((char *)(save_screen_text_buffer(3) + i * 0x20), save_row_empty_bolts_text);
            gui_sprite_set_sprite_by_id(i + 0x4C0008, level_picture_id(0));
            gui_element_set_visible_by_id(i + 0x4C0040, 1);
            gui_element_set_visible_by_id(i + 0x4C0044, 0);
        } else {
            if ((u32)(level - 1) < 2 || level == 4 || level == 8 || level == 27 || level == 28 ||
                level == 9 || level == 29 || level == 5 || level == 13 || level == 23 ||
                level == 10 || level == 18 || level == 14) {
                if (level > 0) {
                    text_id = message_screen_text_ids[level % 60].f4;
                } else {
                    text_id = message_screen_text_ids[1].f4;
                }
            } else {
                if (level > 0) {
                    text_id = message_screen_text_ids[level % 60].f0;
                } else {
                    text_id = message_screen_text_ids[1].f0;
                }
            }
            text = text_get(text_id);
            libc_sprintf((char *)(save_screen_text_buffer(0) + i * 0x20), save_row_name_format, text);
            libc_sprintf((char *)(save_screen_text_buffer(1) + i * 0x20), save_row_date_format,
                          memory_card_state_003B7748.slots[i].b[0], memory_card_state_003B7748.slots[i].b[1], memory_card_state_003B7748.slots[i].b[2]);
            play_frames = memory_card_state_003B7748.slots[i].time;
            /* Play time is in frames at 60 per second. */
            hours = play_frames / 216000;
            minutes = play_frames / 3600 - hours * 60;
            if (hours >= 100) {
                hours = 99;
                minutes = 59;
            }
            libc_sprintf((char *)(save_screen_text_buffer(2) + i * 0x20), save_row_time_format, hours, minutes);
            value = memory_card_state_003B7748.slots[i].score;
            if (value > 9999999) {
                value = 9999999;
            }
            libc_sprintf((char *)(save_screen_text_buffer(3) + i * 0x20), save_row_bolts_format, value);
            picture = level_picture_id(level);
            if (picture <= 0) {
                gui_sprite_set_sprite_by_id(i + 0x4C0008, level_picture_id(0));
                gui_element_set_visible_by_id(i + 0x4C0040, 1);
            } else {
                gui_sprite_set_sprite_by_id(i + 0x4C0008, picture);
                gui_element_set_visible_by_id(i + 0x4C0040, 0);
            }
            value = memory_card_state_003B7748.slots[i].count;
            if (value >= 100) {
                value = 99;
            }
            if (value != 0) {
                gui_element_set_visible_by_id(i + 0x4C0044, 1);
                gui_element_set_visible_by_id(i + 0x4C0048, 1);
                libc_sprintf((char *)&save_counter_text[i], save_row_counter_format, value);
            } else {
                gui_element_set_visible_by_id(i + 0x4C0044, 0);
                gui_element_set_visible_by_id(i + 0x4C0048, 0);
            }
        }
    }
}
/* localdecomp:end func_003B7748 */
