#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004BB898 */
extern s32 ssl_certificate_methods[];
extern s32 ssl_cert_option_one[];
__asm__(".extern D_L39_004433B8, 8");
__asm__(".extern D_L39_004433BC, 8");

/* ssl_set_cert_option: Set certificate dispatch option zero or one to value. Return zero for an
 * unsupported index or 1 otherwise. */
s32 ssl_set_cert_option(s32 index, s32 value) {
    s32 ret = 1;

    switch (index) {
    case 0:
        ssl_certificate_methods[0] = value;
        break;
    case 1:
        ssl_cert_option_one[0] = value;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004BB898 */

/* localdecomp:start func_L39_004BB8C8 */
extern s32 ssl_cert_new_hook[];
extern s32 ssl_cert_free_hook[];
extern s32 (*ssl_cert_verify_hook[])(void);
extern s32 ssl_cert_digest_hook[];
extern s32 (*ssl_cert_encode_hook[])(void);
extern s32 (*ssl_cert_decode_hook[])(void);
extern s32 ssl_cert_retain_hook[];
extern s32 (*ssl_signature_type_hook[])(void);
extern s32 ssl_subject_compare_hook[];
extern s32 (*ssl_issuer_hook[])(void);
extern s32 (*ssl_subject_hook[])(void);
extern s32 (*ssl_public_key_hook[])(void);
extern s32 ssl_serial_number_hook[];
extern s32 ssl_not_after_hook[];
extern s32 ssl_not_before_hook[];
extern s32 ssl_name_new_hook[];
extern s32 ssl_name_free_hook[];
extern s32 ssl_name_dup_hook[];
extern s32 ssl_name_hash_hook[];
extern s32 (*ssl_name_compare_hook[])(void);
extern s32 ssl_name_decode_hook[];
extern s32 ssl_name_encode_hook[];
extern s32 ssl_name_bytes_hook[];
extern s32 (*ssl_name_count_hook[])(void);
extern s32 (*ssl_name_entry_hook[])(void);
extern s32 ssl_name_entry_parts_hook[];
extern s32 (*ssl_store_new_hook[])(void);
extern s32 ssl_store_free_hook[];
extern s32 ssl_store_load_locations_hook[];
extern s32 ssl_store_default_paths_hook[];
extern s32 ssl_store_verify_hook[];
extern s32 (*ssl_find_subject_hook[])(void);
extern s32 (*ssl_store_ctx_new_hook[])(void);
extern s32 ssl_store_ctx_init_hook[];
extern s32 ssl_store_ctx_free_hook[];
extern s32 ssl_store_ctx_cleanup_hook[];
extern s32 (*ssl_store_ex_index_hook[])(void);
extern s32 (*ssl_store_ex_cleanup_hook[])(void);
extern s32 ssl_store_set_ex_data_hook[];
extern s32 ssl_store_get_ex_data_hook[];
extern s32 ssl_store_get_error_hook[];
extern s32 ssl_store_set_error_hook[];
extern s32 ssl_store_get_error_depth_hook[];
extern s32 ssl_cert_method_slot_59[];
extern s32 ssl_cert_method_slot_28[];
extern s32 ssl_pem_read_x509_hook[];
extern s32 (*ssl_key_check_hook[])(void);
extern s32 ssl_der_read_x509_hook[];
extern s32 (*ssl_custom_verify_hook[])(void);
extern s32 (*ssl_chain_verify_hook[])(void);
extern s32 ssl_key_new_hook[];
extern s32 ssl_key_free_hook[];
extern s32 ssl_private_key_decode_hook[];
extern s32 (*ssl_key_decode_hook[])(void);
extern s32 ssl_key_retain_hook[];
__asm__(".extern D_L39_004433C0, 8");
__asm__(".extern D_L39_004433C4, 8");
__asm__(".extern D_L39_004433C8, 16");
__asm__(".extern D_L39_004433CC, 8");
__asm__(".extern D_L39_004433D0, 16");
__asm__(".extern D_L39_004433D4, 16");
__asm__(".extern D_L39_004433D8, 8");
__asm__(".extern D_L39_004433DC, 16");
__asm__(".extern D_L39_004433E0, 8");
__asm__(".extern D_L39_004433E4, 16");
__asm__(".extern D_L39_004433E8, 16");
__asm__(".extern D_L39_004433EC, 16");
__asm__(".extern D_L39_004433F0, 8");
__asm__(".extern D_L39_004433F4, 8");
__asm__(".extern D_L39_004433F8, 8");
__asm__(".extern D_L39_004433FC, 8");
__asm__(".extern D_L39_00443400, 8");
__asm__(".extern D_L39_00443404, 8");
__asm__(".extern D_L39_00443408, 8");
__asm__(".extern D_L39_0044340C, 16");
__asm__(".extern D_L39_00443410, 8");
__asm__(".extern D_L39_00443414, 8");
__asm__(".extern D_L39_00443418, 8");
__asm__(".extern D_L39_0044341C, 16");
__asm__(".extern D_L39_00443420, 16");
__asm__(".extern D_L39_00443424, 8");
__asm__(".extern D_L39_0044342C, 16");
__asm__(".extern D_L39_00443430, 8");
__asm__(".extern D_L39_00443434, 8");
__asm__(".extern D_L39_00443438, 8");
__asm__(".extern D_L39_0044343C, 8");
__asm__(".extern D_L39_00443428, 16");
__asm__(".extern D_L39_00443440, 16");
__asm__(".extern D_L39_00443444, 8");
__asm__(".extern D_L39_00443448, 8");
__asm__(".extern D_L39_0044344C, 8");
__asm__(".extern D_L39_00443450, 16");
__asm__(".extern D_L39_00443454, 16");
__asm__(".extern D_L39_00443458, 8");
__asm__(".extern D_L39_0044345C, 8");
__asm__(".extern D_L39_00443460, 8");
__asm__(".extern D_L39_00443464, 8");
__asm__(".extern D_L39_00443468, 8");
__asm__(".extern D_L39_0044346C, 8");
__asm__(".extern D_L39_00443470, 8");
__asm__(".extern D_L39_00443480, 8");
__asm__(".extern D_L39_0044347C, 16");
__asm__(".extern D_L39_00443484, 8");
__asm__(".extern D_L39_00443474, 16");
__asm__(".extern D_L39_00443478, 16");
__asm__(".extern D_L39_00443488, 8");
__asm__(".extern D_L39_0044348C, 8");
__asm__(".extern D_L39_00443490, 8");
__asm__(".extern D_L39_00443494, 16");
__asm__(".extern D_L39_00443498, 8");

/* ssl_set_cert_method: Install method in the certificate dispatch slot selected by index. Return
 * 1 for a known slot or zero. */
s32 ssl_set_cert_method(s32 index, s32 method) {
    s32 ret = 1;

    switch (index) {
    case 1:
        ssl_cert_new_hook[0] = method;
        break;
    case 2:
        ssl_cert_free_hook[0] = method;
        break;
    case 3:
        ssl_cert_verify_hook[0] = (s32 (*)(void))method;
        break;
    case 4:
        ssl_cert_digest_hook[0] = method;
        break;
    case 5:
        ssl_cert_encode_hook[0] = (s32 (*)(void))method;
        break;
    case 6:
        ssl_cert_decode_hook[0] = (s32 (*)(void))method;
        break;
    case 7:
        ssl_cert_retain_hook[0] = method;
        break;
    case 8:
        ssl_signature_type_hook[0] = (s32 (*)(void))method;
        break;
    case 9:
        ssl_subject_compare_hook[0] = method;
        break;
    case 10:
        ssl_issuer_hook[0] = (s32 (*)(void))method;
        break;
    case 11:
        ssl_subject_hook[0] = (s32 (*)(void))method;
        break;
    case 12:
        ssl_public_key_hook[0] = (s32 (*)(void))method;
        break;
    case 13:
        ssl_serial_number_hook[0] = method;
        break;
    case 14:
        ssl_not_after_hook[0] = method;
        break;
    case 15:
        ssl_not_before_hook[0] = method;
        break;
    case 16:
        ssl_name_new_hook[0] = method;
        break;
    case 17:
        ssl_name_free_hook[0] = method;
        break;
    case 18:
        ssl_name_dup_hook[0] = method;
        break;
    case 19:
        ssl_name_hash_hook[0] = method;
        break;
    case 21:
        ssl_name_compare_hook[0] = (s32 (*)(void))method;
        break;
    case 22:
        ssl_name_decode_hook[0] = method;
        break;
    case 31:
        ssl_name_encode_hook[0] = method;
        break;
    case 23:
        ssl_name_bytes_hook[0] = method;
        break;
    case 24:
        ssl_name_count_hook[0] = (s32 (*)(void))method;
        break;
    case 25:
        ssl_name_entry_hook[0] = (s32 (*)(void))method;
        break;
    case 26:
        ssl_name_entry_parts_hook[0] = method;
        break;
    case 35:
        ssl_store_new_hook[0] = (s32 (*)(void))method;
        break;
    case 36:
        ssl_store_free_hook[0] = method;
        break;
    case 37:
        ssl_store_load_locations_hook[0] = method;
        break;
    case 38:
        ssl_store_default_paths_hook[0] = method;
        break;
    case 39:
        ssl_store_verify_hook[0] = method;
        break;
    case 27:
        ssl_find_subject_hook[0] = (s32 (*)(void))method;
        break;
    case 40:
        ssl_store_ctx_new_hook[0] = (s32 (*)(void))method;
        break;
    case 41:
        ssl_store_ctx_init_hook[0] = method;
        break;
    case 42:
        ssl_store_ctx_free_hook[0] = method;
        break;
    case 43:
        ssl_store_ctx_cleanup_hook[0] = method;
        break;
    case 44:
        ssl_store_ex_index_hook[0] = (s32 (*)(void))method;
        break;
    case 45:
        ssl_store_ex_cleanup_hook[0] = (s32 (*)(void))method;
        break;
    case 46:
        ssl_store_set_ex_data_hook[0] = method;
        break;
    case 47:
        ssl_store_get_ex_data_hook[0] = method;
        break;
    case 48:
        ssl_store_get_error_hook[0] = method;
        break;
    case 49:
        ssl_store_set_error_hook[0] = method;
        break;
    case 50:
        ssl_store_get_error_depth_hook[0] = method;
        break;
    case 59:
        ssl_cert_method_slot_59[0] = method;
        break;
    case 28:
        ssl_cert_method_slot_28[0] = method;
        break;
    case 33:
        ssl_pem_read_x509_hook[0] = method;
        break;
    case 32:
        ssl_key_check_hook[0] = (s32 (*)(void))method;
        break;
    case 34:
        ssl_der_read_x509_hook[0] = method;
        break;
    case 29:
        ssl_custom_verify_hook[0] = (s32 (*)(void))method;
        break;
    case 30:
        ssl_chain_verify_hook[0] = (s32 (*)(void))method;
        break;
    case 52:
        ssl_key_new_hook[0] = method;
        break;
    case 53:
        ssl_key_free_hook[0] = method;
        break;
    case 51:
        ssl_private_key_decode_hook[0] = method;
        break;
    case 54:
        ssl_key_decode_hook[0] = (s32 (*)(void))method;
        break;
    case 55:
        ssl_key_retain_hook[0] = method;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004BB8C8 */
