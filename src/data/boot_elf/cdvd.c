#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 cd_debug_level[] = {
#include "data_inc/D_0013F910.inc"
};

s32 cd_scmd_current_command[] = {
#include "data_inc/D_0013F918.inc"
};

s32 cd_ncmd_current_command[] = {
#include "data_inc/D_0013F91C.inc"
};

s32 cd_init_in_progress[] = {
#include "data_inc/D_0013F924.inc"
};

s32 cd_scmd_semaphore[] = {
#include "data_inc/D_0013F92C.inc"
};

s32 cd_read_flags[] = {
#include "data_inc/D_0013F938.inc"
};

s32 cd_ncmd_bind_state[] = {
#include "data_inc/D_0013F93C.inc"
};

s32 cd_old_disk_ready_used[] = {
#include "data_inc/D_0013F940.inc"
};

s32 cd_initialized[] = {
#include "data_inc/D_0013F944.inc"
};

s32 cd_poweroff_handler_installed[] = {
#include "data_inc/D_0013F948.inc"
};

s32 D_0013F94C[] = {
#include "data_inc/D_0013F94C.inc"
};

s32 cd_disk_ready_bind_state[] = {
#include "data_inc/D_0013F950.inc"
};

s32 cd_scmd_bind_state[] = {
#include "data_inc/D_0013F954.inc"
};

s32 cd_init_bind_state[] = {
#include "data_inc/D_0013F958.inc"
};

s32 cd_init_call_count[] = {
#include "data_inc/D_0013F95C.inc"
};

u8 cd_ncmd_reply[] = {
#include "data_inc/D_0013F980.inc"
};

u32 cd_read_packet[] = {
#include "data_inc/D_0013FA00.inc"
};

u8 cd_read_end_buffer[] = {
#include "data_inc/D_00140A00.inc"
};

s32 cd_read_result[] = {
#include "data_inc/D_00140AC0.inc"
};

u32 cd_ncmd_client[] = {
#include "data_inc/D_00140AD0.inc"
};

s32 cd_scmd_receive_buffer[] = {
#include "data_inc/D_00140B00.inc"
};

s32 cd_scmd_send_buffer[] = {
#include "data_inc/D_00140F40.inc"
};

s32 cd_disk_ready_reply[] = {
#include "data_inc/D_00141380.inc"
};

u8 cd_scmd_client[] = {
#include "data_inc/D_00141480.inc"
};

s32 cd_mmode_command[] = {
#include "data_inc/D_001414A8.inc"
};

s32 cd_mmode_send_size[] = {
#include "data_inc/D_001414AC.inc"
};

s32 cd_mmode_receive_size[] = {
#include "data_inc/D_001414B0.inc"
};

s8 cd_ncmd_semaphore_name[] = {
#include "data_inc/D_00151300.inc"
};

s8 cd_scmd_semaphore_name[] = {
#include "data_inc/D_00151310.inc"
};

s8 cd_rcmd_semaphore_name[] = {
#include "data_inc/D_00151320.inc"
};

s8 cd_callback_semaphore_name[] = {
#include "data_inc/D_00151330.inc"
};

s8 cd_ncmd_sema_fail_format[] = {
#include "data_inc/D_001513B8.inc"
};

s8 cd_ncmd_bind_error_message[] = {
#include "data_inc/D_001513E0.inc"
};

u8 cd_ncmd_wait_message[] = {
#include "data_inc/D_001513F8.inc"
};

s8 D_00151408_0012B138[] = {
#include "data_inc/D_00151408_0012B138.inc"
};

s8 cd_scmd_sema_fail_format[] = {
#include "data_inc/D_00151418.inc"
};

s8 cd_scmd_bind_error_message[] = {
#include "data_inc/D_00151440.inc"
};

s8 cd_init_bind_error_format[] = {
#include "data_inc/D_00151458.inc"
};

s8 cd_exit_message[] = {
#include "data_inc/D_00151478.inc"
};

s8 cd_old_disk_ready_message[] = {
#include "data_inc/D_00151488.inc"
};

s8 cd_disk_ready_bind_error_message[] = {
#include "data_inc/D_001514A0.inc"
};

s8 cd_disk_ready_ended_message[] = {
#include "data_inc/D_001514C0.inc"
};

s8 cd_new_disk_ready_message[] = {
#include "data_inc/D_001514D8.inc"
};

s8 cd_read_call_message[] = {
#include "data_inc/D_001514F0.inc"
};

s8 cd_read_end_message[] = {
#include "data_inc/D_00151508.inc"
};
