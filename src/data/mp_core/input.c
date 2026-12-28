#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 mp_pad_active[] = {
#include "data_inc/D_001A1858.inc"
};

s32 mp_pad_diagnostics[] = {
#include "data_inc/D_001A185C.inc"
};

s32 mp_pad_callback[] = {
#include "data_inc/D_001A1860.inc"
};

s32 mp_pad_start_mode[] = {
#include "data_inc/D_001A1864.inc"
};

u8 keyboard_modifier_codes[] = {
#include "data_inc/D_001A34A8.inc"
};

u32 keyboard_default_key_table[] = {
#include "data_inc/D_1A34B0.inc"
};

u32 input_timer_wraps[] = {
#include "data_inc/D_001A37A8.inc"
};

s32 input_timer_handler_id[] = {
#include "data_inc/D_001A37B0.inc"
};

u8 mp_multitap_status_message[] = {
#include "data_inc/D_001B6290_0013C190.inc"
};

s8 mp_multitap_bind_message[] = {
#include "data_inc/D_001B61E0.inc"
};

s8 mp_multitap_version_message[] = {
#include "data_inc/D_001B61F8.inc"
};

s8 mp_multitap_version_format[] = {
#include "data_inc/D_001B6220.inc"
};

u8 mp_multitap_open_message[] = {
#include "data_inc/D_001B6250.inc"
};

s8 mp_multitap_close_message[] = {
#include "data_inc/D_001B6270.inc"
};

u8 mp_multitap_query_version_message[] = {
#include "data_inc/D_001B62E0.inc"
};

s8 mp_pad_version_message[] = {
#include "data_inc/D_001B6330.inc"
};

s8 mp_pad_version_format[] = {
#include "data_inc/D_001B6358.inc"
};

s8 mp_pad_transfer_message[] = {
#include "data_inc/D_001B6380.inc"
};

s8 mp_pad_alignment_message[] = {
#include "data_inc/D_001B63A0.inc"
};

s8 mp_pad_already_open_message[] = {
#include "data_inc/D_001B63D0.inc"
};

s8 keyboard_held_key_format[] = {
#include "data_inc/D_001C2688.inc"
};

s8 input_server_version_text[] = {
#include "data_inc/D_001C2690.inc"
};

s8 input_mismatch_text[] = {
#include "data_inc/D_001C26B0.inc"
};

s8 input_patch_mismatch_text[] = {
#include "data_inc/D_001C26F0.inc"
};

s8 input_reply_error_text[] = {
#include "data_inc/D_001C2750.inc"
};

s8 input_lock_error_text[] = {
#include "data_inc/D_001C2798.inc"
};

s8 input_already_initialized_text[] = {
#include "data_inc/D_001C2810.inc"
};

s8 input_client_version_text[] = {
#include "data_inc/D_001C2858.inc"
};

s32 mp_current_mode[] = {
#include "data_inc/D_00241128.inc"
};

u32 mp_second_port_pad[] = {
#include "data_inc/D_00241168.inc"
};

u32 mp_second_port_pad_backup[] = {
#include "data_inc/D_0024116C.inc"
};

s32 mp_reset_pad_mask[] = {
#include "data_inc/D_00241DF0.inc"
};

s32 D_U_00241F70[] = {
#include "data_inc/D_U_00241F70.inc"
};

u8 mp_neutral_pad_report[] = {
#include "data_inc/D_00242510.inc"
};
