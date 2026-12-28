#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

u32 dme_runtime[] = {
#include "data_inc/D_001A1B38.inc"
};

s32 dme_lock_enabled[] = {
#include "data_inc/D_001A1B3C.inc"
};

u32 dme_init_count[] = {
#include "data_inc/D_001A1B40.inc"
};

u32 dme_lan_search[] = {
#include "data_inc/D_001A1B48.inc"
};

u32 dme_lan_responder[] = {
#include "data_inc/D_001A1B58.inc"
};

u32 dme_advertised_room[] = {
#include "data_inc/D_001A1B5C.inc"
};

s32 dme_advertised_port[] = {
#include "data_inc/D_001A1B60.inc"
};

u32 dme_server_api[] = {
#include "data_inc/D_001A1B64.inc"
};

u32 dme_stream_api[] = {
#include "data_inc/D_001A1B68.inc"
};

u32 dme_socket_api[] = {
#include "data_inc/D_001A1B6C.inc"
};

u32 dme_session_api[] = {
#include "data_inc/D_001A1B70.inc"
};

u32 dme_peer_api[] = {
#include "data_inc/D_001A1B74.inc"
};

u32 dme_transport_api[] = {
#include "data_inc/D_001A1B78.inc"
};

u32 dme_stream_type_22_api[] = {
#include "data_inc/D_001A1B7C.inc"
};

u32 dme_stream_type_24_api[] = {
#include "data_inc/D_001A1B80.inc"
};

u32 dme_stream_type_23_api[] = {
#include "data_inc/D_001A1B84.inc"
};

u32 dme_image_api[] = {
#include "data_inc/D_001A1B88.inc"
};

u32 dme_ready_user[] = {
#include "data_inc/D_001A1B90.inc"
};

u32 dme_close_user[] = {
#include "data_inc/D_001A1B98.inc"
};

u32 dme_status_callback[] = {
#include "data_inc/D_001A1B9C.inc"
};

u32 dme_status_user[] = {
#include "data_inc/D_001A1BA0.inc"
};

u32 dme_message_callback[] = {
#include "data_inc/D_001A1BA4.inc"
};

u32 dme_message_user[] = {
#include "data_inc/D_001A1BA8.inc"
};

u32 dme_previous_tick[] = {
#include "data_inc/D_001A1BAC.inc"
};

s32 dme_send_buffer_size[] = {
#include "data_inc/D_001A1BB0.inc"
};

s32 dme_receive_buffer_size[] = {
#include "data_inc/D_001A1BB4.inc"
};

s32 dme_discovery_active[] = {
#include "data_inc/D_001A1BB8.inc"
};

s32 dme_peer_started[] = {
#include "data_inc/D_001A1BBC.inc"
};

u32 dme_peer_handle[] = {
#include "data_inc/D_001A1BC0.inc"
};

s32 dme_peer_broadcast_enabled[] = {
#include "data_inc/D_001A1BC4.inc"
};

s32 dme_has_identity[] = {
#include "data_inc/D_001A1BC8.inc"
};

u8 dme_close_pending[] = {
#include "data_inc/D_001A1BCC.inc"
};

u32 dme_key_store[] = {
#include "data_inc/D_001A1DDC.inc"
};

u32 dme_client_api[] = {
#include "data_inc/D_001A1DE0.inc"
};

u32 dme_allocate_hook[] = {
#include "data_inc/D_001A1DE4.inc"
};

u32 dme_release_hook[] = {
#include "data_inc/D_001A1DE8.inc"
};

u32 dme_random_state[] = {
#include "data_inc/D_001A1DF0.inc"
};

u32 dme_random_right[] = {
#include "data_inc/D_001A27B8.inc"
};

u32 dme_random_left[] = {
#include "data_inc/D_001A27BC.inc"
};

u32 dme_random_output[] = {
#include "data_inc/D_001A27C0.inc"
};

u8 dme_dispatch_ready[] = {
#include "data_inc/D_001A27C4.inc"
};

u32 dme_dispatch_buffer[] = {
#include "data_inc/D_001A27C8.inc"
};

u32 dme_receive_handlers[] = {
#include "data_inc/D_001A27CC.inc"
};

u32 dme_next_handler_ids[] = {
#include "data_inc/D_001A27D0.inc"
};

u32 dme_receive_counts[] = {
#include "data_inc/D_001A27D4.inc"
};

u32 dme_receive_observer[] = {
#include "data_inc/D_001A27D8.inc"
};

u8 dme_clock_started[] = {
#include "data_inc/D_001A27DC.inc"
};

u8 dme_cycle_clock_ready[] = {
#include "data_inc/D_001A27DD.inc"
};

u32 dme_shared_socket[] = {
#include "data_inc/D_001A2A70.inc"
};

u32 dme_shared_port[] = {
#include "data_inc/D_001A2A74.inc"
};

u32 dme_shared_send_buffer_short[] = {
#include "data_inc/D_1A2A78.inc"
};

u32 dme_shared_receive_buffer_short[] = {
#include "data_inc/D_1A2A7C.inc"
};

u32 dme_shared_discovery_request[] = {
#include "data_inc/D_001A2A80.inc"
};

s32 dme_shared_discovery_started[] = {
#include "data_inc/D_001A2A84.inc"
};

u8 dme_transport_data[] = {
#include "data_inc/D_001A2A88.inc"
};

s32 dme_cached_peer_key_mode[] = {
#include "data_inc/D_001A2AA0.inc"
};

u32 dme_layout_field_count[] = {
#include "data_inc/D_001A30B8.inc"
};

s32 dme_stream_initialized[] = {
#include "data_inc/D_001A30BC.inc"
};

s32 dme_stream_users[] = {
#include "data_inc/D_001A30C0.inc"
};

s8 dme_version_format[] = {
#include "data_inc/D_001B6C48.inc"
};

s8 dme_lan_version_format[] = {
#include "data_inc/D_001B6D28.inc"
};

s8 dme_address_error_format[] = {
#include "data_inc/D_001B6E08.inc"
};

s8 dme_allocation_error_message[] = {
#include "data_inc/D_001B6E38.inc"
};

s8 dme_octet_separator[] = {
#include "data_inc/D_001B6E58.inc"
};

s8 dme_ipv4_format[] = {
#include "data_inc/D_001B6E60.inc"
};

s8 dme_server_send_error_format[] = {
#include "data_inc/D_001B6E70.inc"
};

s8 dme_server_init_error_format[] = {
#include "data_inc/D_001B6EA8.inc"
};
