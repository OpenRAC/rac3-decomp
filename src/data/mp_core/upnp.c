#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 upnp_discovery_cached[] = {
#include "data_inc/D_001A27E4.inc"
};

s32 upnp_device_cached[] = {
#include "data_inc/D_001A27E8.inc"
};

s32 upnp_ip_cached[] = {
#include "data_inc/D_001A27EC.inc"
};

s32 upnp_ppp_cached[] = {
#include "data_inc/D_001A27F0.inc"
};

s32 upnp_discovery_status_short[] = {
#include "data_inc/D_1A27F4.inc"
};

s32 upnp_device_status[] = {
#include "data_inc/D_001A27F8.inc"
};

s32 upnp_ip_status[] = {
#include "data_inc/D_001A27FC.inc"
};

s32 upnp_ppp_status[] = {
#include "data_inc/D_001A2800.inc"
};

u32 upnp_status_names[] = {
#include "data_inc/D_001A2808.inc"
};

u32 upnp_device_namespace[] = {
#include "data_inc/D_001A2824.inc"
};

u32 upnp_device_type_bit_0[] = {
#include "data_inc/D_001A2828.inc"
};

u32 upnp_device_type_bit_1[] = {
#include "data_inc/D_001A282C.inc"
};

u32 upnp_product_device_type[] = {
#include "data_inc/D_001A2830.inc"
};

u32 upnp_device_type_bit_4[] = {
#include "data_inc/D_001A2834.inc"
};

u32 upnp_service_namespace[] = {
#include "data_inc/D_001A2838.inc"
};

u32 upnp_layer3_forwarding_type[] = {
#include "data_inc/D_001A283C.inc"
};

u32 upnp_wan_common_type[] = {
#include "data_inc/D_001A2840.inc"
};

u32 upnp_service_type_bit_7[] = {
#include "data_inc/D_001A2844.inc"
};

u32 upnp_service_type_bit_8[] = {
#include "data_inc/D_001A2848.inc"
};

u32 upnp_service_type_bit_9[] = {
#include "data_inc/D_001A284C.inc"
};

u32 upnp_service_type_bit_10[] = {
#include "data_inc/D_001A2850.inc"
};

u32 upnp_ppp_service_type[] = {
#include "data_inc/D_001A2854.inc"
};

u32 upnp_ip_service_type[] = {
#include "data_inc/D_001A2858.inc"
};

u32 upnp_service_type_bit_13[] = {
#include "data_inc/D_001A285C.inc"
};

u32 upnp_envelope_namespace[] = {
#include "data_inc/D_001A2860.inc"
};

u32 upnp_encoding_value[] = {
#include "data_inc/D_001A2864.inc"
};

u32 upnp_action_namespace_prefix[] = {
#include "data_inc/D_001A2868.inc"
};

u32 upnp_query_namespace[] = {
#include "data_inc/D_001A286C.inc"
};

s8 upnp_colon_separator[] = {
#include "data_inc/D_001B7250.inc"
};

u32 upnp_header_names[] = {
#include "data_inc/D_001B72D8.inc"
};

s8 upnp_header_delimiters[] = {
#include "data_inc/D_001B7308.inc"
};

s8 upnp_http_prefix[] = {
#include "data_inc/D_001B7310.inc"
};

s8 upnp_cache_separator[] = {
#include "data_inc/D_001B7318.inc"
};

s8 upnp_max_age_key[] = {
#include "data_inc/D_001B7320.inc"
};

s8 upnp_http_scheme[] = {
#include "data_inc/D_001B7358.inc"
};

s8 upnp_header_end[] = {
#include "data_inc/D_001B7360.inc"
};

s8 upnp_alternate_header_end[] = {
#include "data_inc/D_001B7368.inc"
};

s8 upnp_layer3_target[] = {
#include "data_inc/D_001B7370.inc"
};

s8 upnp_wan_common_target[] = {
#include "data_inc/D_001B73A0.inc"
};

s8 upnp_wan_ip_target[] = {
#include "data_inc/D_001B73D8.inc"
};

s8 upnp_wan_ppp_target[] = {
#include "data_inc/D_001B7408.inc"
};

s8 upnp_query_format[] = {
#include "data_inc/D_001B7438.inc"
};

s8 upnp_ip_service_name[] = {
#include "data_inc/D_001B7608.inc"
};

s8 upnp_ppp_service_name[] = {
#include "data_inc/D_001B7618.inc"
};

s8 upnp_action_format[] = {
#include "data_inc/D_001B7630.inc"
};

s8 upnp_empty_text[] = {
#include "data_inc/D_001B77E8.inc"
};

s8 upnp_status_field[] = {
#include "data_inc/D_001B7858.inc"
};

s8 upnp_status_action[] = {
#include "data_inc/D_001B7870.inc"
};

s8 upnp_external_ip_field[] = {
#include "data_inc/D_001B7898.inc"
};

s8 upnp_external_ip_action[] = {
#include "data_inc/D_001B78B0.inc"
};

s8 upnp_internal_client_field[] = {
#include "data_inc/D_001B78C8.inc"
};

s8 upnp_internal_port_field[] = {
#include "data_inc/D_001B78E0.inc"
};

s8 upnp_protocol_field[] = {
#include "data_inc/D_001B78F0.inc"
};

s8 upnp_mapping_protocol[] = {
#include "data_inc/D_001B7900.inc"
};

s8 upnp_external_port_field[] = {
#include "data_inc/D_001B7908.inc"
};

s8 upnp_index_format[] = {
#include "data_inc/D_001B7918.inc"
};

s8 upnp_mapping_entry_action[] = {
#include "data_inc/D_001B7948.inc"
};

s8 upnp_enabled_field[] = {
#include "data_inc/D_001B7968.inc"
};

s8 upnp_search_format[] = {
#include "data_inc/D_001B79A8.inc"
};

s8 upnp_multicast_address[] = {
#include "data_inc/D_001B79F8.inc"
};

s8 upnp_get_format[] = {
#include "data_inc/D_001B7A08.inc"
};

s8 upnp_mapping_count_variable[] = {
#include "data_inc/D_001B7A40.inc"
};

s8 upnp_mapping_arguments[] = {
#include "data_inc/D_001B7A60.inc"
};

s8 upnp_add_action[] = {
#include "data_inc/D_001B7B90.inc"
};

s8 upnp_device_root_tag[] = {
#include "data_inc/D_001B80C8.inc"
};

s8 upnp_namespace_attribute[] = {
#include "data_inc/D_001B80D0.inc"
};

s8 upnp_version_tag[] = {
#include "data_inc/D_001B80D8.inc"
};

s8 upnp_device_context_end[] = {
#include "data_inc/D_001B80E8.inc"
};

u32 upnp_device_field_names[] = {
#include "data_inc/D_001B81F8.inc"
};

s8 upnp_service_root_tag[] = {
#include "data_inc/D_001B82A0.inc"
};

s8 upnp_action_tag[] = {
#include "data_inc/D_001B82A8.inc"
};

s8 D_001B82B0[] = {
#include "data_inc/D_001B82B0.inc"
};

u32 upnp_service_field_names[] = {
#include "data_inc/D_001B82C8.inc"
};

u32 upnp_action_names[] = {
#include "data_inc/D_001B8538.inc"
};

s8 upnp_envelope_name[] = {
#include "data_inc/D_001B8608.inc"
};

s8 upnp_encoding_attribute[] = {
#include "data_inc/D_001B8618.inc"
};

s8 upnp_query_response_name[] = {
#include "data_inc/D_001B8628.inc"
};

s8 upnp_query_value_tag[] = {
#include "data_inc/D_001B8648.inc"
};

s8 upnp_response_marker[] = {
#include "data_inc/D_001B8650.inc"
};
