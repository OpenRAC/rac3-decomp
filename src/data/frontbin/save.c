#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 boot_prompt_active_us[] = {
#include "data_inc/D_U_001D568C.inc"
};

s32 boot_prompt_step_us[] = {
#include "data_inc/D_U_001D5690.inc"
};

s32 boot_prompt_frames_us[] = {
#include "data_inc/D_U_001D5694.inc"
};

s8 text_empty_string[] = {
#include "data_inc/D_001D5788.inc"
};

s32 save_card_chosen_slot[] = {
#include "data_inc/D_001D62F0.inc"
};

s32 save_card_save_start_callback[] = {
#include "data_inc/D_001D62F4.inc"
};

s32 save_card_save_done_callback[] = {
#include "data_inc/D_001D62F8.inc"
};

s32 save_card_load_start_callback[] = {
#include "data_inc/D_001D62FC.inc"
};

s32 save_card_load_done_callback[] = {
#include "data_inc/D_001D6300.inc"
};

s32 save_card_create_done_callback[] = {
#include "data_inc/D_001D6304.inc"
};

s32 save_card_request_slot[] = {
#include "data_inc/D_001D6308.inc"
};

s32 save_restore_changed_entries[] = {
#include "data_inc/D_001D6310.inc"
};

s32 save_net_section_table[] = {
#include "data_inc/D_001D6318.inc"
};

s32 front_task_current[] = {
#include "data_inc/D_001D8888.inc"
};

s32 front_task_step[] = {
#include "data_inc/D_001D888C.inc"
};

s32 card_check_prompt_delay[] = {
#include "data_inc/D_001D8894.inc"
};

s32 card_load_prompt_delay[] = {
#include "data_inc/D_001D8898.inc"
};

u8 D_U_001D88A0[] = {
#include "data_inc/D_U_001D88A0.inc"
};

u8 D_U_001D88A8[] = {
#include "data_inc/D_U_001D88A8.inc"
};

u8 D_U_001D88B8[] = {
#include "data_inc/D_U_001D88B8.inc"
};

u8 D_U_001D88D0[] = {
#include "data_inc/D_U_001D88D0.inc"
};

s32 save_screen_mode[] = {
#include "data_inc/D_001D8A18.inc"
};

s32 save_card_next_step[] = {
#include "data_inc/D_001D8A40.inc"
};

u32 D_001D8A48_003B6E78[] = {
#include "data_inc/D_001D8A48_003B6E78.inc"
};

u32 save_slot_action_handlers[] = {
#include "data_inc/D_001D8A4C.inc"
};

s32 save_preview_first_buffers[] = {
#include "data_inc/D_001D8A20.inc"
};

s32 save_preview_second_buffers[] = {
#include "data_inc/D_001D8A30.inc"
};

f32 save_row_spacing[] = {
#include "data_inc/D_001D8A68.inc"
};

f32 save_rows_top[] = {
#include "data_inc/D_001D8A6C.inc"
};

f32 save_name_x[] = {
#include "data_inc/D_001D8A70.inc"
};

f32 save_name_y[] = {
#include "data_inc/D_001D8A74.inc"
};

f32 save_date_x[] = {
#include "data_inc/D_001D8A78.inc"
};

f32 save_date_y[] = {
#include "data_inc/D_001D8A7C.inc"
};

f32 save_time_x[] = {
#include "data_inc/D_001D8A80.inc"
};

f32 save_time_y[] = {
#include "data_inc/D_001D8A84.inc"
};

f32 save_bolts_x[] = {
#include "data_inc/D_001D8A88.inc"
};

u8 save_write_started[] = {
#include "data_inc/D_001D8AB8.inc"
};

f32 save_bolts_y[] = {
#include "data_inc/D_001D8A8C.inc"
};

f32 save_row_icon_y[] = {
#include "data_inc/D_001D8A90.inc"
};

f32 save_highlight_x[] = {
#include "data_inc/D_001D8A94.inc"
};

f32 save_row_panel_y[] = {
#include "data_inc/D_001D8A98.inc"
};

s32 save_data_block[] = {
#include "data_inc/D_001D8AA0.inc"
};

s32 save_backup_block[] = {
#include "data_inc/D_001D8AA4.inc"
};

s32 save_backup_buffer[] = {
#include "data_inc/D_001D8AA8.inc"
};

s32 save_temp_block[] = {
#include "data_inc/D_001D8AAC.inc"
};

s32 save_temp_buffer[] = {
#include "data_inc/D_001D8AB0.inc"
};

s32 save_slot_selected[] = {
#include "data_inc/D_001D8AB4.inc"
};

u8 save_load_from_new_game[] = {
#include "data_inc/D_001D8AB9.inc"
};

s32 save_counter_text[] = {
#include "data_inc/D_001D8AC0.inc"
};

f32 save_picture_left[] = {
#include "data_inc/D_001D8AD0.inc"
};

f32 save_picture_right[] = {
#include "data_inc/D_001D8AD4.inc"
};

f32 save_panel_height[] = {
#include "data_inc/D_001D8AD8.inc"
};

f32 save_picture_panel_width[] = {
#include "data_inc/D_001D8ADC.inc"
};

f32 save_info_panel_width[] = {
#include "data_inc/D_001D8AE0.inc"
};

s8 save_row_name_format_us[] = {
#include "data_inc/D_U_001D8B18.inc"
};

s8 save_row_empty_date_text_us[] = {
#include "data_inc/D_U_001D8B20.inc"
};

s8 save_row_time_format_us[] = {
#include "data_inc/D_U_001D8B30.inc"
};

s8 save_row_empty_bolts_text_us[] = {
#include "data_inc/D_U_001D8B40.inc"
};

s8 save_row_date_format_us[] = {
#include "data_inc/D_U_001D8B48.inc"
};

s8 save_row_bolts_format_us[] = {
#include "data_inc/D_U_001D8B58.inc"
};

s8 save_row_counter_format_us[] = {
#include "data_inc/D_U_001D8B60.inc"
};

s32 save_preview_blocks[] = {
#include "data_inc/D_001D8B38.inc"
};

s8 save_dialog_empty_message_us[] = {
#include "data_inc/D_U_001D8B78.inc"
};

s8 save_message_format_us[] = {
#include "data_inc/D_U_001D8B80.inc"
};

s8 level_save_picture_ids[] = {
#include "data_inc/D_001D8BF0.inc"
};

u32 text_table_info[] = {
#include "data_inc/D_0031CC80.inc"
};

u8 save_global_section_table[] = {
#include "data_inc/D_00332388.inc"
};

u8 save_level_section_table[] = {
#include "data_inc/D_00332618.inc"
};

u32 save_screen_request_block[] = {
#include "data_inc/D_0037F9D0.inc"
};

s32 screen_request_code[] = {
#include "data_inc/D_0037FA44.inc"
};

u32 D_0037FA58[] = {
#include "data_inc/D_0037FA58.inc"
};
