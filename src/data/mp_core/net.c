#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 mp_default_net_errors[] = {
#include "data_inc/D_0019F9E0.inc"
};

u8 mp_default_net_details[] = {
#include "data_inc/D_0019FA80.inc"
};

u8 mp_default_net_states[] = {
#include "data_inc/D_0019FB60.inc"
};

u32 mp_net_error_ranges[] = {
#include "data_inc/D_0019FBE0.inc"
};

u32 mp_net_detail_ranges[] = {
#include "data_inc/D_0019FBE4.inc"
};

u32 mp_net_state_ranges[] = {
#include "data_inc/D_0019FBE8.inc"
};

u32 net_next_socket_id[] = {
#include "data_inc/D_001A1B24.inc"
};

u32 net_receive_ring[] = {
#include "data_inc/D_001A1B28.inc"
};

u32 net_send_ring[] = {
#include "data_inc/D_001A1B2C.inc"
};

u32 net_socket_list[] = {
#include "data_inc/D_001A1B30.inc"
};

u32 net_socket_tail[] = {
#include "data_inc/D_001A1B34.inc"
};

u32 mp_network_state[] = {
#include "data_inc/D_001A5CD0.inc"
};

s32 net_saved_level[] = {
#include "data_inc/D_001A5CE4.inc"
};

u8 net_headset_present[] = {
#include "data_inc/D_001A5D78.inc"
};

u32 net_world_state[] = {
#include "data_inc/D_001A6F78.inc"
};

u8 net_world_reporting_flag[] = {
#include "data_inc/D_001A6F98.inc"
};

u8 net_session_open_flag[] = {
#include "data_inc/D_001A6F99.inc"
};

s32 net_world_id[] = {
#include "data_inc/D_001A7034.inc"
};

s32 net_world_status[] = {
#include "data_inc/D_001A703C.inc"
};

s8 mp_net_config_log_format[] = {
#include "data_inc/D_001B5270.inc"
};

s8 mp_net_config_entry_label[] = {
#include "data_inc/D_001B5380.inc"
};

s8 mp_net_config_empty_error[] = {
#include "data_inc/D_001B5398.inc"
};

s8 mp_net_config_index_error[] = {
#include "data_inc/D_001B53A8.inc"
};

s8 mp_net_control_log_format[] = {
#include "data_inc/D_001B5440.inc"
};

s8 mp_net_control_inactive_error[] = {
#include "data_inc/D_001B54A8.inc"
};

s8 mp_net_control_result_format[] = {
#include "data_inc/D_001B5520.inc"
};

s8 mp_net_control_down_label[] = {
#include "data_inc/D_001B5590.inc"
};

s8 mp_net_control_status_label[] = {
#include "data_inc/D_001B55A8.inc"
};

s8 mp_net_control_wait_label[] = {
#include "data_inc/D_001B55C0.inc"
};

s8 mp_net_range_log_format[] = {
#include "data_inc/D_001B5908.inc"
};

s8 mp_net_range_label[] = {
#include "data_inc/D_001B5910.inc"
};

s8 mp_net_range_miss_format[] = {
#include "data_inc/D_001B5920.inc"
};

s8 mp_net_status_text_prefix[] = {
#include "data_inc/D_001B5938.inc"
};

u32 mp_net_reply_names[] = {
#include "data_inc/D_001B5940.inc"
};

s8 net_rpc_capacity_message[] = {
#include "data_inc/D_001B6A40.inc"
};

s8 net_rpc_sizes_format[] = {
#include "data_inc/D_001B6A78.inc"
};

s32 net_main_thread[] = {
#include "data_inc/D_002414D0.inc"
};

s32 net_power_semaphore_copy[] = {
#include "data_inc/D_002414D4.inc"
};

s8 net_adaptor_device[] = {
#include "data_inc/D_002414D8.inc"
};

s8 net_power_message[] = {
#include "data_inc/D_002414E0.inc"
};

s8 net_module_name[] = {
#include "data_inc/D_00241500.inc"
};

s32 net_last_probe_time[] = {
#include "data_inc/D_00241514.inc"
};

s8 net_guest_name_format[] = {
#include "data_inc/D_2416A8.inc"
};

s32 voice_periodic_six[] = {
#include "data_inc/D_00241718.inc"
};

s32 voice_periodic_eight[] = {
#include "data_inc/D_0024171C.inc"
};

u8 career_stat_storage[] = {
#include "data_inc/D_002410C0.inc"
};

s32 mp_frame_count[] = {
#include "data_inc/D_0024112C.inc"
};

s32 net_pending_join_count[] = {
#include "data_inc/D_00241508.inc"
};

u8 net_keep_alive_pending[] = {
#include "data_inc/D_00241510.inc"
};

s32 D_U_00241694[] = {
#include "data_inc/D_U_00241694.inc"
};

u16 net_stats_message_id[] = {
#include "data_inc/D_00241518.inc"
};

u8 net_keep_client_flag[] = {
#include "data_inc/D_0024151A.inc"
};

s32 net_kept_client_id[] = {
#include "data_inc/D_0024151C.inc"
};

s8 net_module_9_args[] = {
#include "data_inc/D_002415B8.inc"
};

s8 net_module_13_args[] = {
#include "data_inc/D_002415E8.inc"
};

s32 mp_dme_allocated[] = {
#include "data_inc/D_00241604.inc"
};

s32 net_pending_removals[] = {
#include "data_inc/D_00241644.inc"
};

s8 net_game_option_4[] = {
#include "data_inc/D_0024164C.inc"
};

s8 net_game_option_5[] = {
#include "data_inc/D_0024164D.inc"
};

s8 net_game_option_6[] = {
#include "data_inc/D_0024164E.inc"
};

s8 net_game_option_7[] = {
#include "data_inc/D_0024164F.inc"
};

s8 net_game_option_8[] = {
#include "data_inc/D_00241650.inc"
};

s8 net_game_option_9[] = {
#include "data_inc/D_00241651.inc"
};

s8 net_game_option_10[] = {
#include "data_inc/D_00241652.inc"
};

s8 net_game_option_11[] = {
#include "data_inc/D_00241653.inc"
};

s8 net_default_game_options[] = {
#include "data_inc/D_00241660.inc"
};

s8 net_player_type_name[] = {
#include "data_inc/D_00241678.inc"
};

s8 net_settings_type_name[] = {
#include "data_inc/D_00241688.inc"
};

s8 net_player_text_format[] = {
#include "data_inc/D_002416A0.inc"
};

u8 net_world_default_option[] = {
#include "data_inc/D_002416B0.inc"
};

s32 net_headset_handle[] = {
#include "data_inc/D_002416B8.inc"
};

s32 net_capture_running[] = {
#include "data_inc/D_002416BC.inc"
};

s32 net_playback_running[] = {
#include "data_inc/D_002416C0.inc"
};

s32 net_headset_change[] = {
#include "data_inc/D_002416C4.inc"
};

s32 net_playback_bytes[] = {
#include "data_inc/D_002416D8.inc"
};

s32 voice_worker_id[] = {
#include "data_inc/D_002416E0.inc"
};

u32 voice_alarm_state[] = {
#include "data_inc/D_002416E4.inc"
};

s32 voice_playback_microseconds[] = {
#include "data_inc/D_00241700.inc"
};

s32 net_vblanks[] = {
#include "data_inc/D_00241704.inc"
};

s32 voice_transfer_bytes[] = {
#include "data_inc/D_00241708.inc"
};

s32 voice_output_bytes[] = {
#include "data_inc/D_0024170C.inc"
};

s32 voice_vblank_id[] = {
#include "data_inc/D_00241710.inc"
};

s32 voice_periodic_six_us[] = {
#include "data_inc/D_U_00241898.inc"
};

s32 voice_periodic_eight_us[] = {
#include "data_inc/D_U_0024189C.inc"
};

s32 voice_timer_installed[] = {
#include "data_inc/D_00241720.inc"
};

s32 voice_worker_running[] = {
#include "data_inc/D_00241724.inc"
};

s32 voice_playback_remaining[] = {
#include "data_inc/D_00241728.inc"
};

s32 voice_playback_read[] = {
#include "data_inc/D_0024172C.inc"
};

s32 voice_playback_write[] = {
#include "data_inc/D_00241730.inc"
};

s32 voice_capture_remaining[] = {
#include "data_inc/D_00241734.inc"
};

s32 voice_capture_read[] = {
#include "data_inc/D_00241738.inc"
};

s32 voice_capture_write[] = {
#include "data_inc/D_0024173C.inc"
};

s32 voice_output_direction[] = {
#include "data_inc/D_00241740.inc"
};

s32 voice_update_count[] = {
#include "data_inc/D_00241748.inc"
};

s32 voice_local_activity[] = {
#include "data_inc/D_0024174C.inc"
};

s32 voice_mix_frames_left[] = {
#include "data_inc/D_00241750.inc"
};

u32 net_voice_codec[] = {
#include "data_inc/D_00241754.inc"
};

s32 voice_capture_started[] = {
#include "data_inc/D_00241788.inc"
};

s32 voice_start_time[] = {
#include "data_inc/D_0024178C.inc"
};

s32 voice_current_time[] = {
#include "data_inc/D_00241790.inc"
};

u8 voice_was_active[] = {
#include "data_inc/D_00241794.inc"
};

s32 voice_last_mix_vblank[] = {
#include "data_inc/D_00241798.inc"
};

s32 voice_outgoing_size[] = {
#include "data_inc/D_0024179C.inc"
};

s16 voice_frame_activity[] = {
#include "data_inc/D_002417A0.inc"
};

s8 net_adaptor_module_path[] = {
#include "data_inc/D_00241530.inc"
};

s8 net_adaptor_module_name[] = {
#include "data_inc/D_00241548.inc"
};

s8 net_module_1_args[] = {
#include "data_inc/D_00241550.inc"
};

s8 net_module_2_args[] = {
#include "data_inc/D_00241590.inc"
};

s8 net_module_6_args[] = {
#include "data_inc/D_002415A8.inc"
};
