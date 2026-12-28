#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 dnas_initialized[] = {
#include "data_inc/D_L39_00453FAC.inc"
};

u8 dnas_session[] = {
#include "data_inc/D_L39_00453FB0.inc"
};

u8 dnas_client_id[] = {
#include "data_inc/D_L39_004543DC.inc"
};

u8 dnas_input_block[] = {
#include "data_inc/D_L39_004543E4.inc"
};

u8 dnas_header_token[] = {
#include "data_inc/D_L39_004644F4.inc"
};

u8 dnas_challenge[] = {
#include "data_inc/D_L39_00464514.inc"
};

u8 dnas_challenge_flag[] = {
#include "data_inc/D_L39_00464634.inc"
};

u8 dnas_result_code[] = {
#include "data_inc/D_L39_00464635.inc"
};

u8 dnas_result_detail[] = {
#include "data_inc/D_L39_00464636.inc"
};

u8 dnas_header_pair[] = {
#include "data_inc/D_L39_00464638.inc"
};

u32 dnas_request_word[] = {
#include "data_inc/D_L39_00464640.inc"
};

u32 dnas_request_size[] = {
#include "data_inc/D_L39_00464644.inc"
};

u8 dnas_ack_byte[] = {
#include "data_inc/D_L39_00464648.inc"
};

u8 dnas_tagged_status[] = {
#include "data_inc/D_L39_00464649.inc"
};

u8 dnas_payload_status[] = {
#include "data_inc/D_L39_0046464A.inc"
};

s32 dnas_request_flags[] = {
#include "data_inc/D_L39_00464668.inc"
};

s32 dnas_request_signal[] = {
#include "data_inc/D_L39_00464670.inc"
};

s32 dnas_followup_signal[] = {
#include "data_inc/D_L39_00464674.inc"
};

s32 dnas_request_waiters[] = {
#include "data_inc/D_L39_00464694.inc"
};

s32 dnas_followup_waiters[] = {
#include "data_inc/D_L39_00464698.inc"
};

s32 dnas_shutdown_requested[] = {
#include "data_inc/D_L39_004646A0.inc"
};

s32 dnas_cancel_requested[] = {
#include "data_inc/D_L39_004646A4.inc"
};

u8 dnas_public_status[] = {
#include "data_inc/D_L39_004646B0.inc"
};

u32 dnas_trust_anchors[] = {
#include "data_inc/D_L39_004646F8.inc"
};

s32 dnas_endpoint_set[] = {
#include "data_inc/D_L39_00464770.inc"
};

s32 dnas_socket[] = {
#include "data_inc/D_L39_00464774.inc"
};

s32 dnas_connected[] = {
#include "data_inc/D_L39_00464778.inc"
};

s32 dnas_network_thread[] = {
#include "data_inc/D_L39_0046477C.inc"
};

s32 dnas_resolver_gate[] = {
#include "data_inc/D_L39_00464780.inc"
};

s32 dnas_ssl_enabled[] = {
#include "data_inc/D_L39_00464788.inc"
};

u32 dnas_ssl_context[] = {
#include "data_inc/D_L39_0046478C.inc"
};

u32 dnas_ssl_connection[] = {
#include "data_inc/D_L39_00464790.inc"
};

s32 dnas_read_trace_length[] = {
#include "data_inc/D_L39_00464794.inc"
};

s32 dnas_write_trace_length[] = {
#include "data_inc/D_L39_00464798.inc"
};

s32 dnas_ssl_no_certificate[] = {
#include "data_inc/D_L39_0046479C.inc"
};

s32 dnas_ssl_trace_count[] = {
#include "data_inc/D_L39_004647A0.inc"
};

s32 dnas_trace_scratch_state[] = {
#include "data_inc/D_L39_004647A4.inc"
};

s32 dnas_ssl_trace_mode[] = {
#include "data_inc/D_L39_004647A8.inc"
};

s32 dnas_device_initialized[] = {
#include "data_inc/D_L39_00465848.inc"
};

s32 dnas_rpc_bound[] = {
#include "data_inc/D_L39_0046584C.inc"
};

u8 dnas_driver_image[] = {
#include "data_inc/D_L39_00465850.inc"
};

u8 dnas_driver_image_parameters[] = {
#include "data_inc/D_L39_00469F20.inc"
};

u8 dnas_rpc_nonce_mask[] = {
#include "data_inc/D_L39_00469F40.inc"
};

u8 dnas_driver_request_tag[] = {
#include "data_inc/D_L39_00469F50.inc"
};

u8 dnas_device_report_trailer[] = {
#include "data_inc/D_L39_00469F58.inc"
};

u8 dnas_report_outer_input[] = {
#include "data_inc/D_L39_00469F60.inc"
};

u8 dnas_report_outer_key[] = {
#include "data_inc/D_L39_00469F70.inc"
};

u8 dnas_device_record_key[] = {
#include "data_inc/D_L39_00469F78.inc"
};

u8 dnas_extended_record_key[] = {
#include "data_inc/D_L39_00469F98.inc"
};

u8 dnas_device_record_material[] = {
#include "data_inc/D_L39_00469FB8.inc"
};

u8 dnas_device_record_wrapping_key[] = {
#include "data_inc/D_L39_00469FD8.inc"
};

u8 dnas_metadata_record_material[] = {
#include "data_inc/D_L39_00469FE0.inc"
};

u8 dnas_metadata_record_wrapping_key[] = {
#include "data_inc/D_L39_0046A000.inc"
};

u8 dnas_version_record_key[] = {
#include "data_inc/D_L39_0046A008.inc"
};

u8 dnas_title_record_key[] = {
#include "data_inc/D_L39_0046A028.inc"
};

u8 dnas_report_inner_input[] = {
#include "data_inc/D_L39_0046A048.inc"
};

u8 dnas_report_inner_key[] = {
#include "data_inc/D_L39_0046A058.inc"
};

u8 dnas_challenge_material[] = {
#include "data_inc/D_L39_0046A060.inc"
};

u8 dnas_challenge_material_key[] = {
#include "data_inc/D_L39_0046A080.inc"
};

u32 dnas_random_state[] = {
#include "data_inc/D_L39_0046A088.inc"
};

u8 dnas_algorithm_mask[] = {
#include "data_inc/D_L39_0046A090.inc"
};

u8 dnas_challenge_record_key[] = {
#include "data_inc/D_L39_0046A098.inc"
};

u8 dnas_public_key_record_key[] = {
#include "data_inc/D_L39_0046A0C0.inc"
};

u8 dnas_public_key_record[] = {
#include "data_inc/D_L39_0046A0C8.inc"
};

u8 dnas_input_marker[] = {
#include "data_inc/D_L39_0046A170.inc"
};

u8 dnas_verification_record_key[] = {
#include "data_inc/D_L39_0046A190.inc"
};

u8 dnas_verification_key_record[] = {
#include "data_inc/D_L39_0046A198.inc"
};

u8 dnas_record_packing_material[] = {
#include "data_inc/D_L39_0046A240.inc"
};

u8 dnas_record_packing_key[] = {
#include "data_inc/D_L39_0046A260.inc"
};

u8 dnas_file_field_iv[] = {
#include "data_inc/D_L39_0046A268.inc"
};

u8 dnas_file_field_material[] = {
#include "data_inc/D_L39_0046A270.inc"
};

s8 dnas_startup_semaphore_option[] = {
#include "data_inc/D_L39_004749F0.inc"
};

s8 dnas_semaphore_1_option[] = {
#include "data_inc/D_L39_00474A08.inc"
};

s8 dnas_semaphore_2_option[] = {
#include "data_inc/D_L39_00474A20.inc"
};

s8 dnas_status_semaphore_option[] = {
#include "data_inc/D_L39_00474A38.inc"
};

s8 dnas_semaphore_4_option[] = {
#include "data_inc/D_L39_00474A50.inc"
};

s8 dnas_semaphore_5_option[] = {
#include "data_inc/D_L39_00474A68.inc"
};

s8 dnas_semaphore_6_option[] = {
#include "data_inc/D_L39_00474A80.inc"
};

s8 dnas_timeout_semaphore_option[] = {
#include "data_inc/D_L39_00474A98.inc"
};

s8 dnas_timeout_label[] = {
#include "data_inc/D_L39_00474AB0.inc"
};

s8 dnas_worker_label[] = {
#include "data_inc/D_L39_00474AC8.inc"
};

s8 D_L39_00474AF0[] = {
#include "data_inc/D_L39_00474AF0.inc"
};

s8 D_L39_00474B08[] = {
#include "data_inc/D_L39_00474B08.inc"
};

s8 D_L39_00474B20[] = {
#include "data_inc/D_L39_00474B20.inc"
};

s8 D_L39_00474B38[] = {
#include "data_inc/D_L39_00474B38.inc"
};

s8 D_L39_00474B50[] = {
#include "data_inc/D_L39_00474B50.inc"
};

s8 D_L39_00474B68[] = {
#include "data_inc/D_L39_00474B68.inc"
};

s8 D_L39_00474B80[] = {
#include "data_inc/D_L39_00474B80.inc"
};

s8 D_L39_00474B98[] = {
#include "data_inc/D_L39_00474B98.inc"
};

s8 dnas_timeout_thread_name_us[] = {
#include "data_inc/D_L39_00474BB0.inc"
};

s8 dnas_auth_thread_name_us[] = {
#include "data_inc/D_L39_00474BC8.inc"
};

s8 dnas_ssl2_version_label[] = {
#include "data_inc/D_L39_00474D58.inc"
};

s8 dnas_ssl3_version_label[] = {
#include "data_inc/D_L39_00474D60.inc"
};

s8 dnas_tls1_version_label[] = {
#include "data_inc/D_L39_00474D68.inc"
};

s8 dnas_subject_attribute_fallback[] = {
#include "data_inc/D_L39_004750A8.inc"
};

s8 dnas_subject_name_attribute[] = {
#include "data_inc/D_L39_004750B8.inc"
};

s8 D_L39_004751A8[] = {
#include "data_inc/D_L39_004751A8.inc"
};

s8 D_L39_004751B8[] = {
#include "data_inc/D_L39_004751B8.inc"
};

u32 dnas_resource_decode_key[] = {
#include "data_inc/D_L39_00475F50.inc"
};

u32 dnas_encoded_title_path[] = {
#include "data_inc/D_L39_00475F58.inc"
};

u32 dnas_encrypt_operation_label[] = {
#include "data_inc/D_L39_00475F78.inc"
};

u32 dnas_des_encrypt_algorithm[] = {
#include "data_inc/D_L39_00475F80.inc"
};

u8 dnas_des_encrypt_provider[] = {
#include "data_inc/D_L39_00475F90.inc"
};

u8 dnas_des_encrypt_mode[] = {
#include "data_inc/D_L39_00475F98.inc"
};

u32 dnas_des_cbc_encrypt_algorithm[] = {
#include "data_inc/D_L39_00475FA0.inc"
};

u8 dnas_des_cbc_encrypt_provider[] = {
#include "data_inc/D_L39_00475FB0.inc"
};

u8 dnas_des_cbc_encrypt_mode[] = {
#include "data_inc/D_L39_00475FB8.inc"
};

u32 dnas_triple_encrypt_algorithm[] = {
#include "data_inc/D_L39_00475FC0.inc"
};

u8 dnas_triple_encrypt_provider[] = {
#include "data_inc/D_L39_00475FD0.inc"
};

u8 dnas_triple_encrypt_mode[] = {
#include "data_inc/D_L39_00475FD8.inc"
};

u32 dnas_triple_cbc_encrypt_algorithm[] = {
#include "data_inc/D_L39_00475FE0.inc"
};

u8 dnas_triple_cbc_encrypt_provider[] = {
#include "data_inc/D_L39_00475FF0.inc"
};

u8 dnas_triple_cbc_encrypt_mode[] = {
#include "data_inc/D_L39_00475FF8.inc"
};

u32 dnas_decrypt_operation_label[] = {
#include "data_inc/D_L39_00476000.inc"
};

u32 dnas_des_decrypt_algorithm[] = {
#include "data_inc/D_L39_00476008.inc"
};

u32 dnas_des_decrypt_provider[] = {
#include "data_inc/D_L39_00476018.inc"
};

u32 dnas_des_decrypt_mode[] = {
#include "data_inc/D_L39_00476020.inc"
};

u32 dnas_des_cbc_decrypt_algorithm[] = {
#include "data_inc/D_L39_00476028.inc"
};

u32 dnas_des_cbc_decrypt_provider[] = {
#include "data_inc/D_L39_00476038.inc"
};

u32 dnas_des_cbc_decrypt_mode[] = {
#include "data_inc/D_L39_00476040.inc"
};

u32 dnas_triple_decrypt_algorithm[] = {
#include "data_inc/D_L39_00476048.inc"
};

u8 dnas_triple_decrypt_provider[] = {
#include "data_inc/D_L39_00476058.inc"
};

u8 dnas_triple_decrypt_mode[] = {
#include "data_inc/D_L39_00476060.inc"
};

u32 dnas_triple_cbc_decrypt_algorithm[] = {
#include "data_inc/D_L39_00476068.inc"
};

u32 dnas_triple_cbc_decrypt_provider[] = {
#include "data_inc/D_L39_00476078.inc"
};

u32 dnas_triple_cbc_decrypt_mode[] = {
#include "data_inc/D_L39_00476080.inc"
};

s8 dnas_debug_error_suffix_format[] = {
#include "data_inc/D_L39_00476110.inc"
};

s8 dnas_content_length_format[] = {
#include "data_inc/D_L39_00476118.inc"
};

u8 dnas_content_length_chars[] = {
#include "data_inc/D_L39_00476150.inc"
};

s8 dnas_error_number_format_us[] = {
#include "data_inc/D_L39_00476210.inc"
};
