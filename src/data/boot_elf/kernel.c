#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u8 iop_library_version[] = {
#include "data_inc/D_0013DBE4.inc"
};

s32 debug_console_initialized[] = {
#include "data_inc/D_0013DBE8.inc"
};

s32 kernel_request_thread_id[] = {
#include "data_inc/D_0013DBF0.inc"
};

s32 deci2_line_length[] = {
#include "data_inc/D_0013DBF4.inc"
};

s32 fs_async_sema_table[] = {
#include "data_inc/D_0013DC00.inc"
};

u32 fs_last_reply_bank[] = {
#include "data_inc/D_0013DC80.inc"
};

s32 fs_initialized[] = {
#include "data_inc/D_0013DC84.inc"
};

s32 fs_reply_banked[] = {
#include "data_inc/D_0013DC88.inc"
};

s32 fs_call_sema[] = {
#include "data_inc/D_0013DC8C.inc"
};

s32 fs_iob_sema[] = {
#include "data_inc/D_0013DC90.inc"
};

s32 D_0013DC94_00122A68[] = {
#include "data_inc/D_0013DC94_00122A68.inc"
};

s32 iop_library_version_alt[] = {
#include "data_inc/D_0013DC98.inc"
};

s32 iop_heap_bound[] = {
#include "data_inc/D_0013DC9C.inc"
};

s32 loadfile_bound[] = {
#include "data_inc/D_0013DCA0.inc"
};

u8 tlb_kernel_code[] = {
#include "data_inc/D_0013DCA8.inc"
};

u32 tlb_syscall3_entry[] = {
#include "data_inc/D_0013E020.inc"
};

u32 tlb_syscall_table[] = {
#include "data_inc/D_0013E028.inc"
};

u32 syscall_table_address[] = {
#include "data_inc/D_0013E2F8.inc"
};

u32 syscall_table_search_patches[] = {
#include "data_inc/D_0013E300.inc"
};

s32 malloc_lock_semaphore[] = {
#include "data_inc/D_0013E310.inc"
};

s32 second_library_lock_semaphore[] = {
#include "data_inc/D_0013E314.inc"
};

u8 exec_ps2_kernel_code[] = {
#include "data_inc/D_0013E318.inc"
};

u32 exec_ps2_syscall_patches[] = {
#include "data_inc/D_0013EAC0.inc"
};

s32 exec_args_copy_patch[] = {
#include "data_inc/D_0013EAD8.inc"
};

u8 alarm_kernel_code[] = {
#include "data_inc/D_0013EAE0.inc"
};

u8 alarm_low_memory_code[] = {
#include "data_inc/D_0013F220.inc"
};

u32 alarm_syscall_patches[] = {
#include "data_inc/D_0013F248.inc"
};

u32 timer_system_state[] = {
#include "data_inc/D_0013F288.inc"
};

u32 timer_active_list[] = {
#include "data_inc/D_0013F2A0.inc"
};

s32 extra_callback_table[] = {
#include "data_inc/D_0013F2A8.inc"
};

s32 extra_callback_count[] = {
#include "data_inc/D_0013F2AC.inc"
};

s32 dma_channel_registers[] = {
#include "data_inc/D_00141500.inc"
};

s32 pad_library_active[] = {
#include "data_inc/D_00141558.inc"
};

s32 pad_debug_enabled[] = {
#include "data_inc/D_0014155C.inc"
};

s16 scf_devkit_time_zone[] = {
#include "data_inc/D_00141830.inc"
};

u8 scf_devkit_screen_type[] = {
#include "data_inc/D_00141832.inc"
};

u8 scf_devkit_language[] = {
#include "data_inc/D_00141834.inc"
};

u8 scf_devkit_summer_time[] = {
#include "data_inc/D_00141836.inc"
};

s32 display_is_50hz[] = {
#include "data_inc/D_143950.inc"
};

s8 kernel_request_error_message[] = {
#include "data_inc/D_00150788.inc"
};

s8 kernel_request_name[] = {
#include "data_inc/D_001507B0.inc"
};

s8 tty_receive_overflow_message[] = {
#include "data_inc/D_001507E0.inc"
};

s8 tty_receive_error_message[] = {
#include "data_inc/D_00150808.inc"
};

s8 tty_send_error_message[] = {
#include "data_inc/D_00150820.inc"
};

s8 tty_unsent_message[] = {
#include "data_inc/D_00150838.inc"
};

s8 float_mantissa_format[] = {
#include "data_inc/D_00150850.inc"
};

s8 float_positive_exponent_format[] = {
#include "data_inc/D_00150858.inc"
};

s8 float_negative_exponent_format[] = {
#include "data_inc/D_00150860.inc"
};

s8 kprintf_hex_digits_lower[] = {
#include "data_inc/D_00150880.inc"
};

s8 kprintf_hex_digits_upper[] = {
#include "data_inc/D_00150898.inc"
};

s8 D_00150A50_00122A68[] = {
#include "data_inc/D_00150A50_00122A68.inc"
};

s8 D_00150A60_00122A68[] = {
#include "data_inc/D_00150A60_00122A68.inc"
};

u8 fs_call_sema_name[] = {
#include "data_inc/D_00150AD8.inc"
};

s8 fs_open_sema_name[] = {
#include "data_inc/D_00150AF0.inc"
};

s8 fs_close_sema_name[] = {
#include "data_inc/D_00150B08.inc"
};

s8 fs_read_sema_name[] = {
#include "data_inc/D_00150B38.inc"
};

u8 D_00150DC0[] = {
#include "data_inc/D_00150DC0.inc"
};

u8 D_00150DD0[] = {
#include "data_inc/D_00150DD0.inc"
};

u8 rom_version_path[] = {
#include "data_inc/D_00151540.inc"
};

s8 dma_sync_timeout_message[] = {
#include "data_inc/D_001518F0.inc"
};

s32 dma_channel_used[] = {
#include "data_inc/D_00151908.inc"
};

u8 dma_sts_control_bits[] = {
#include "data_inc/D_00151930.inc"
};

u8 dma_std_control_bits[] = {
#include "data_inc/D_00151940.inc"
};

u8 dma_mfd_control_bits[] = {
#include "data_inc/D_00151950.inc"
};

s8 mtap_bind_failed_message[] = {
#include "data_inc/D_00151A10.inc"
};

s8 mtap_version_mismatch_message[] = {
#include "data_inc/D_00151A28.inc"
};

s8 mtap_version_format[] = {
#include "data_inc/D_00151A50.inc"
};

u8 mtap_port_open_error_message[] = {
#include "data_inc/D_00151A80.inc"
};

u8 D_00151AC0_0012EBB8[] = {
#include "data_inc/D_00151AC0_0012EBB8.inc"
};

u8 mtap_module_version_error_message[] = {
#include "data_inc/D_00151B10.inc"
};

s8 pad_version_mismatch_message[] = {
#include "data_inc/D_00151B60.inc"
};

s8 pad_version_format[] = {
#include "data_inc/D_00151B88.inc"
};

s8 mpeg_invalid_motion_type_message[] = {
#include "data_inc/D_00151CF0.inc"
};

s8 mpeg_skipped_i_picture_message[] = {
#include "data_inc/D_00151D70.inc"
};

s8 mpeg_chroma_format_message[] = {
#include "data_inc/D_00151E60.inc"
};

s8 mpeg_unsupported_profile_message[] = {
#include "data_inc/D_00151E88.inc"
};

s8 mpeg_chroma_intra_matrix_message[] = {
#include "data_inc/D_00151EA8.inc"
};

s8 mpeg_chroma_non_intra_matrix_message[] = {
#include "data_inc/D_00151ED0.inc"
};

s8 mpeg_work_area_size_message[] = {
#include "data_inc/D_00152178.inc"
};

s8 csc_handler_error_message[] = {
#include "data_inc/D_001521E8.inc"
};

u32 scf_month_days[] = {
#include "data_inc/D_00152280.inc"
};

s8 boot_hex_byte_format[] = {
#include "data_inc/D_001D4D88.inc"
};

s8 boot_bopt_argument_prefix[] = {
#include "data_inc/D_001D4D90.inc"
};

s8 boot_gooey_argument[] = {
#include "data_inc/D_001D4D98.inc"
};

u32 snd_command_buffers[] = {
#include "data_inc/D_001D4DC0.inc"
};

s32 snd_command_buffer_free[] = {
#include "data_inc/D_001D4DC8.inc"
};

u32 snd_command_callbacks[] = {
#include "data_inc/D_001D4DD0.inc"
};

u32 snd_batch_reply_buffers[] = {
#include "data_inc/D_001D4DD8.inc"
};

s32 snd_load_pending[] = {
#include "data_inc/D_001D4DE8.inc"
};

s32 snd_load_callback[] = {
#include "data_inc/D_001D4DF0.inc"
};

u32 snd_load_callback_arg[] = {
#include "data_inc/D_001D4DF8_0013B3F8.inc"
};

s32 snd_quiet_errors[] = {
#include "data_inc/D_001D4E18.inc"
};

s8 snd_bind_rpc_fail_format[] = {
#include "data_inc/D_001D4E20.inc"
};

s8 snd_source_file_name[] = {
#include "data_inc/D_001D4E48.inc"
};

u8 boot_recognised_argument_count[] = {
#include "data_inc/D_001D551D.inc"
};

s32 video_wide_buffer[] = {
#include "data_inc/D_001D5520.inc"
};
