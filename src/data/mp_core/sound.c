#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s8 sound_marker_error_text[] = {
#include "data_inc/D_001C29C8.inc"
};

s8 sound_payload_overflow_text[] = {
#include "data_inc/D_001C2A20.inc"
};

s8 sound_queue_full_text[] = {
#include "data_inc/D_001C2A68.inc"
};

u32 sound_pending_reply[] = {
#include "data_inc/D_00240B80.inc"
};

s32 sound_result_count[] = {
#include "data_inc/D_00240B84.inc"
};

s32 sound_loader_reset_word[] = {
#include "data_inc/D_00240B88.inc"
};

s32 sound_streaming_active[] = {
#include "data_inc/D_00240B8C.inc"
};

s32 sound_disc_callback[] = {
#include "data_inc/D_00240B90.inc"
};

s32 sound_disc_pending[] = {
#include "data_inc/D_00240B94.inc"
};

s32 sound_disc_complete[] = {
#include "data_inc/D_00240B98.inc"
};

s32 sound_single_pending[] = {
#include "data_inc/D_00240B9C.inc"
};

u32 sound_command_buffers[] = {
#include "data_inc/D_00240BA0.inc"
};

s32 sound_bytes_free[] = {
#include "data_inc/D_00240BA8.inc"
};

u32 sound_callback_arrays[] = {
#include "data_inc/D_00240BB0.inc"
};

u32 sound_reply_buffers[] = {
#include "data_inc/D_00240BB8.inc"
};

s32 sound_write_buffer[] = {
#include "data_inc/D_00240BC0.inc"
};

s32 sound_batch_hold[] = {
#include "data_inc/D_00240BC4.inc"
};

s32 sound_loader_busy[] = {
#include "data_inc/D_00240BC8.inc"
};

s32 sound_loader_callback[] = {
#include "data_inc/D_00240BD0.inc"
};

u32 sound_loader_context[] = {
#include "data_inc/D_00240BD8_00193368.inc"
};

u32 sound_single_context[] = {
#include "data_inc/D_00240BE8.inc"
};

s32 sound_quiet_mode[] = {
#include "data_inc/D_00240BF8.inc"
};

s8 sound_bind_error_format[] = {
#include "data_inc/D_00240C00.inc"
};

s8 sound_bind_source[] = {
#include "data_inc/D_00240C28.inc"
};

s8 sound_client_busy_text[] = {
#include "data_inc/D_00240C78.inc"
};

s8 sound_bank_busy_text[] = {
#include "data_inc/D_00240D00.inc"
};

s8 sound_disc_busy_text[] = {
#include "data_inc/D_00240D30.inc"
};

s8 sound_memory_bank_busy_text[] = {
#include "data_inc/D_00240DF8.inc"
};

s8 sound_record_overflow_text[] = {
#include "data_inc/D_00241050.inc"
};

s8 sound_queue_delay_text[] = {
#include "data_inc/D_00241078.inc"
};

s8 sound_missing_stream_text[] = {
#include "data_inc/D_002410A8.inc"
};

s32 mp_listener_volume_reserve[] = {
#include "data_inc/D_002410E8.inc"
};

u8 mp_sound_serial[] = {
#include "data_inc/D_002426F4.inc"
};

s32 mp_sound_stop_timeout[] = {
#include "data_inc/D_002426FC.inc"
};
