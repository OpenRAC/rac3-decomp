#include "common.h"

/* Initialised data (tools/data_in_c.py). The values come from your own disc. */

s32 ssl_algorithm_flags[] = {
#include "data_inc/D_L39_00465100.inc"
};

s32 ssl_cipher_methods[] = {
#include "data_inc/D_L39_00465108.inc"
};

s32 ssl_digest_methods[] = {
#include "data_inc/D_L39_00465128.inc"
};

u32 ssl_cipher_aliases[] = {
#include "data_inc/D_L39_00465130.inc"
};

s32 ssl_cipher_methods_pending[] = {
#include "data_inc/D_L39_004656F8.inc"
};

u32 ssl_cipher_description_format[] = {
#include "data_inc/D_L39_004656FC.inc"
};

s32 ssl_session_ex_class[] = {
#include "data_inc/D_L39_00465704.inc"
};

s32 ssl_ex_classes[] = {
#include "data_inc/D_L39_00465708.inc"
};

s32 ssl_method_ranges_pending[] = {
#include "data_inc/D_L39_0046A354.inc"
};

s8 crypto_library_globals[] = {
#include "data_inc/D_L39_0046A3E0.inc"
};

s32 ssl_time_parse_callback[] = {
#include "data_inc/D_L39_0046D350.inc"
};

s32 ssl_time_format_callback[] = {
#include "data_inc/D_L39_0046D354.inc"
};

s32 ssl_store_ctx_index[] = {
#include "data_inc/D_L39_0046D42C.inc"
};

s8 x509_common_name_long_label[] = {
#include "data_inc/D_L39_004751C0.inc"
};

s8 x509_common_name_short_label[] = {
#include "data_inc/D_L39_004751D0.inc"
};

s8 x509_surname_long_label[] = {
#include "data_inc/D_L39_004751D8.inc"
};

s8 x509_surname_short_label[] = {
#include "data_inc/D_L39_004751E0.inc"
};

s8 x509_serial_number_long_label[] = {
#include "data_inc/D_L39_004751E8.inc"
};

s8 x509_serial_number_short_label[] = {
#include "data_inc/D_L39_004751F8.inc"
};

s8 x509_country_long_label[] = {
#include "data_inc/D_L39_00475200.inc"
};

s8 x509_country_short_label[] = {
#include "data_inc/D_L39_00475210.inc"
};

s8 x509_locality_long_label[] = {
#include "data_inc/D_L39_00475218.inc"
};

s8 x509_locality_short_label[] = {
#include "data_inc/D_L39_00475228.inc"
};

s8 x509_state_long_label[] = {
#include "data_inc/D_L39_00475230.inc"
};

s8 x509_state_short_label[] = {
#include "data_inc/D_L39_00475248.inc"
};

s8 x509_organization_long_label[] = {
#include "data_inc/D_L39_00475250.inc"
};

s8 x509_organization_short_label[] = {
#include "data_inc/D_L39_00475268.inc"
};

s8 x509_organizational_unit_long_label[] = {
#include "data_inc/D_L39_00475270.inc"
};

s8 x509_organizational_unit_short_label[] = {
#include "data_inc/D_L39_00475288.inc"
};

s8 x509_title_long_label[] = {
#include "data_inc/D_L39_00475290.inc"
};

s8 x509_title_short_label[] = {
#include "data_inc/D_L39_00475298.inc"
};

s8 x509_description_long_label[] = {
#include "data_inc/D_L39_004752A0.inc"
};

s8 x509_description_short_label[] = {
#include "data_inc/D_L39_004752B0.inc"
};

s8 x509_given_name_long_label[] = {
#include "data_inc/D_L39_004752B8.inc"
};

s8 x509_given_name_short_label[] = {
#include "data_inc/D_L39_004752C8.inc"
};

s8 x509_initials_long_label[] = {
#include "data_inc/D_L39_004752D0.inc"
};

s8 x509_initials_short_label[] = {
#include "data_inc/D_L39_004752E0.inc"
};

s8 x509_unique_identifier_long_label[] = {
#include "data_inc/D_L39_004752E8.inc"
};

s8 x509_unique_identifier_short_label[] = {
#include "data_inc/D_L39_00475300.inc"
};

s8 err_thread_lock_source[] = {
#include "data_inc/D_L39_004753C0.inc"
};

s8 ssl_digest_alias_pair_target[] = {
#include "data_inc/D_L39_00475A00.inc"
};

s8 ssl_digest_alias_pair_first[] = {
#include "data_inc/D_L39_00475A08.inc"
};

s8 ssl_digest_alias_pair_second[] = {
#include "data_inc/D_L39_00475A18.inc"
};

s8 ssl_digest_single_alias_target[] = {
#include "data_inc/D_L39_00475A28.inc"
};

s8 ssl_digest_single_alias[] = {
#include "data_inc/D_L39_00475A30.inc"
};

s8 ssl_cert_free_lock_source[] = {
#include "data_inc/D_L39_00475A40.inc"
};

s8 ssl_new_lock_source[] = {
#include "data_inc/D_L39_00475A58.inc"
};

s8 ssl_free_lock_source[] = {
#include "data_inc/D_L39_00475A70.inc"
};

s8 ssl_default_cipher_rule[] = {
#include "data_inc/D_L39_00475B80.inc"
};

s8 ssl_ctx_cert_digest_name[] = {
#include "data_inc/D_L39_00475BB0.inc"
};

s8 ssl_ctx_md5_name[] = {
#include "data_inc/D_L39_00475BC0.inc"
};

s8 ssl_ctx_sha1_name[] = {
#include "data_inc/D_L39_00475BD0.inc"
};

s8 ssl_ctx_extra_digest_name[] = {
#include "data_inc/D_L39_00475BE0.inc"
};

s8 ssl_ctx_free_lock_source[] = {
#include "data_inc/D_L39_00475BF0.inc"
};

s8 ssl_cache_update_lock_source[] = {
#include "data_inc/D_L39_00475C08.inc"
};

s8 ssl_tls1_label[] = {
#include "data_inc/D_L39_00475C20.inc"
};

s8 ssl_ssl3_label[] = {
#include "data_inc/D_L39_00475C28.inc"
};

s8 ssl_ssl2_label[] = {
#include "data_inc/D_L39_00475C30.inc"
};

s8 ssl_unknown_version_label[] = {
#include "data_inc/D_L39_00475C38.inc"
};

s8 ssl_cipher_ssl3_label[] = {
#include "data_inc/D_L39_00475C90.inc"
};

s8 ssl_cipher_ssl2_label[] = {
#include "data_inc/D_L39_00475C98.inc"
};

s8 ssl_cipher_rsa_label[] = {
#include "data_inc/D_L39_00475CC0.inc"
};

s8 ssl_sha1_method_name[] = {
#include "data_inc/D_L39_00475CD8.inc"
};

s8 ssl_md5_method_name[] = {
#include "data_inc/D_L39_00475CE0.inc"
};

s8 ssl_cipher_idea_label[] = {
#include "data_inc/D_L39_00475CF8.inc"
};

s8 ssl_cipher_rc2_label[] = {
#include "data_inc/D_L39_00475D00.inc"
};

s8 ssl_rc4_method_name[] = {
#include "data_inc/D_L39_00475D08.inc"
};

s8 ssl_cipher_triple_des_label[] = {
#include "data_inc/D_L39_00475D10.inc"
};

s8 ssl_cipher_des_label[] = {
#include "data_inc/D_L39_00475D18.inc"
};

s8 ssl_cipher_dsa_label[] = {
#include "data_inc/D_L39_00475D20.inc"
};

s8 ssl_cipher_dh_label[] = {
#include "data_inc/D_L39_00475D58.inc"
};

s8 ssl_des_method_name[] = {
#include "data_inc/D_L39_00475D90.inc"
};

s8 ssl_triple_des_method_name[] = {
#include "data_inc/D_L39_00475D98.inc"
};

s8 ssl_rc2_method_name[] = {
#include "data_inc/D_L39_00475DA8.inc"
};

s8 ssl_idea_method_name[] = {
#include "data_inc/D_L39_00475DB0.inc"
};

s8 ssl_cipher_rule_prefix[] = {
#include "data_inc/D_L39_00475DC0.inc"
};

s8 ssl_cipher_rule_expansion[] = {
#include "data_inc/D_L39_00475DC8.inc"
};

s8 ssl_cipher_rule_separator[] = {
#include "data_inc/D_L39_00475DF8.inc"
};

s8 ssl_cipher_export_suffix[] = {
#include "data_inc/D_L39_00475E30.inc"
};

s8 ssl_cipher_regular_suffix[] = {
#include "data_inc/D_L39_00475E38.inc"
};

s8 ssl_cipher_unknown_label[] = {
#include "data_inc/D_L39_00475E40.inc"
};

s8 ssl_cipher_export_rsa_format[] = {
#include "data_inc/D_L39_00475E48.inc"
};

s8 ssl_cipher_dh_rsa_label[] = {
#include "data_inc/D_L39_00475E50.inc"
};

s8 ssl_cipher_dh_dss_label[] = {
#include "data_inc/D_L39_00475E58.inc"
};

s8 ssl_cipher_fortezza_label[] = {
#include "data_inc/D_L39_00475E60.inc"
};

s8 ssl_cipher_export_dh_format[] = {
#include "data_inc/D_L39_00475E70.inc"
};

s8 ssl_cipher_none_label[] = {
#include "data_inc/D_L39_00475E78.inc"
};

s8 ssl_cipher_strength_format[] = {
#include "data_inc/D_L39_00475E80.inc"
};

s8 ssl_session_lock_source[] = {
#include "data_inc/D_L39_00475EE8.inc"
};

s32 ssl_session_sweep_time_text[] = {
#include "data_inc/D_L39_00475F00.inc"
};

s8 ssl_method_ranges[] = {
#include "data_inc/D_L39_004761B8.inc"
};

u8 ssl_store_ctx_index_label[] = {
#include "data_inc/D_L39_00477848.inc"
};

s8 ssl_key_ref_source[] = {
#include "data_inc/D_L39_00477860.inc"
};
