#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D14C8 */
/* dnas_finish_triple_encrypt: Finish the three-key encryption context and return its status. */
s32 dnas_finish_triple_encrypt(s32 context) {
    return dnas_finish_encrypt(context);
}
/* localdecomp:end func_L39_004D14C8 */

/* localdecomp:start func_L39_004D14E0 */
/* best: 81 diff (file flags). Retail layout = while-loop (body first, cond chain at bottom, body ends in break).
 * Differs: loop.c hoists &h0 (spilled to 0x3c), a6 spilled to 0x38, `dnas_context_method_getter` lui hoisted into $fp;
 * retail only hoists `dnas_algorithm_mask` into $s6. Plain nested-if version gives wrong block order. */
typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} DnasCipherParams;

typedef struct {
    u8 bytes[8];
} DnasDecryptLabel;

extern DnasDecryptLabel dnas_decrypt_operation_label __attribute__((section(".data")));
extern u8 dnas_algorithm_mask[];
extern u8 dnas_context_method_getter[];
extern s32 dnas_mix_identifier(void *, void *);
extern s32 crypto_handle_generate_and_set(s32, void *, void *);
extern s32 alg_load_decrypt_key_checked(s32, s32, s32, s32);
extern s32 crypto_obj_new(s32 *);
extern s32 crypto_obj_apply_getter(s32, s32, s32);
extern s32 crypto_handle_new(s32 *);
extern void crypto_obj_free(s32 *);

/* dnas_init_decrypt: Initialize decryption with key_data and key_type under the selected
 * algorithm parameters. Store the context in output and return the status. */
s32 dnas_init_decrypt(s32 key_data, s32 algorithm, s32 provider, s32 mode, s32 params, s32 key_type, s32 *output) {
    DnasDecryptLabel label;
    DnasCipherParams info;
    s32 key_handle;
    s32 context;
    s32 ret;

    label = dnas_decrypt_operation_label;
    key_handle = 0;
    context = 0;
    while ((ret = crypto_obj_new(&key_handle)) == 0
           && (ret = crypto_obj_apply_getter(key_handle, key_type, key_data)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = params;
        info.label = dnas_mix_identifier(dnas_algorithm_mask, &label);
        info.flags = 0;
        ret = crypto_handle_generate_and_set(context, dnas_context_method_getter, &info);
        if (ret == 0) {
            ret = alg_load_decrypt_key_checked(context, key_handle, algorithm, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
/* localdecomp:end func_L39_004D14E0 */

/* localdecomp:start func_L39_004D1630 */
typedef struct { s32 w[3]; } DnasDesAlgorithmId;
typedef struct { s32 w[2]; } DnasDesNameBlock;
extern DnasDesAlgorithmId dnas_des_decrypt_algorithm;
extern DnasDesNameBlock dnas_des_decrypt_provider __attribute__((section(".data")));
extern DnasDesNameBlock dnas_des_decrypt_mode __attribute__((section(".data")));
extern s32 dnas_des_key_type_getter[];
extern s32 dnas_mix_identifier(void *, void *);

/* dnas_init_des_decrypt: Create the single-key decryption context for key in output. Return the
 * setup status. */
s32 dnas_init_des_decrypt(s32 key, s32 *output) {
    DnasDesAlgorithmId algorithm;
    DnasDesNameBlock provider;
    DnasDesNameBlock mode;
    s32 size;
    DnasDesNameBlock *provider_ptr = &provider;
    DnasDesNameBlock *mode_ptr = &mode;
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_decrypt_algorithm;
    *provider_ptr = dnas_des_decrypt_provider;
    *mode_ptr = dnas_des_decrypt_mode;
    size = 8;
    provider_id = dnas_mix_identifier(dnas_algorithm_mask, provider_ptr);
    mode_id = dnas_mix_identifier(dnas_algorithm_mask, mode_ptr);
    return dnas_init_decrypt(key, (s32)&algorithm, provider_id, mode_id, (s32)&size, (s32)dnas_des_key_type_getter, output);
}
/* localdecomp:end func_L39_004D1630 */

/* localdecomp:start func_L39_004D1720 */
/* the same shape as `dnas_init_des_decrypt` above it, with a value and a length passed on the stack */
typedef struct { s32 w[3]; } DnasDesCbcAlgorithmId;
typedef struct { s32 w[2]; } DnasDesCbcNameBlock;
extern DnasDesCbcAlgorithmId dnas_des_cbc_decrypt_algorithm;
extern DnasDesCbcNameBlock dnas_des_cbc_decrypt_provider __attribute__((section(".data")));
extern DnasDesCbcNameBlock dnas_des_cbc_decrypt_mode __attribute__((section(".data")));

/* dnas_init_des_cbc_decrypt: Set up decryption with key and iv. Store the context in output and
 * return the status. */
s32 dnas_init_des_cbc_decrypt(void *key, void *iv, s32 *output) {
    DnasDesCbcAlgorithmId algorithm;
    s32 params[2];
    DnasDesCbcNameBlock provider;
    DnasDesCbcNameBlock mode;
    DnasDesCbcNameBlock *provider_ptr = &provider;
    DnasDesCbcNameBlock *mode_ptr = &mode;
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_cbc_decrypt_algorithm;
    *provider_ptr = dnas_des_cbc_decrypt_provider;
    *mode_ptr = dnas_des_cbc_decrypt_mode;
    params[0] = (s32)iv;
    params[1] = 8;
    provider_id = dnas_mix_identifier(dnas_algorithm_mask, provider_ptr);
    mode_id = dnas_mix_identifier(dnas_algorithm_mask, mode_ptr);
    return dnas_init_decrypt((s32)key, (s32)&algorithm, provider_id, mode_id, (s32)params, (s32)dnas_des_key_type_getter, output);
}
/* localdecomp:end func_L39_004D1720 */

/* localdecomp:start func_L39_004D1810 */
typedef struct { s32 w[3]; } DnasTripleAlgorithmId;
extern DnasTripleAlgorithmId dnas_triple_decrypt_algorithm;
extern u8 dnas_triple_decrypt_provider[];
extern u8 dnas_triple_decrypt_mode[];
extern s32 des3_key_info_type_get(void **);

/* copy_004D1810: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D1810(u8 *dst, u8 *src, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* clear_004D1810: Clear n bytes of the temporary buffer. */
static __inline__ void clear_004D1810(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* dnas_init_triple_decrypt: Combine the three key parts for decryption and store the context in
 * output. Return the setup status. */
s32 dnas_init_triple_decrypt(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasTripleAlgorithmId algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_triple_decrypt_algorithm;
    __builtin_memcpy(provider, dnas_triple_decrypt_provider, 8);
    __builtin_memcpy(mode, dnas_triple_decrypt_mode, 8);
    copy_004D1810(keys, first, 8);
    copy_004D1810(keys + 8, second, 8);
    copy_004D1810(keys + 16, third, 8);
    size = 8;
    provider_id = dnas_mix_identifier(dnas_algorithm_mask, provider);
    mode_id = dnas_mix_identifier(dnas_algorithm_mask, mode);
    ret = dnas_init_decrypt((s32)keys, (s32)&algorithm, provider_id, mode_id, (s32)&size, (s32)des3_key_info_type_get, output);
    clear_004D1810(keys, 24);
    return ret;
}
/* localdecomp:end func_L39_004D1810 */
