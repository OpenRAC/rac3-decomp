#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004CCE58.c, which this file was cut from */
extern unsigned long dnas_random_state[];

/* localdecomp:start func_L39_004D0C78 */
extern unsigned long func_1306F8(unsigned long, unsigned long);

/* newlib rand() */
/* dnas_random: Advance the library generator and return a nonnegative 31-bit value. */
s32 dnas_random(void) {
    dnas_random_state[0] = func_1306F8(dnas_random_state[0], 0x5851F42D4C957F2DUL) + 1;
    return (dnas_random_state[0] >> 32) & 0x7FFFFFFF;
}
/* localdecomp:end func_L39_004D0C78 */

/* localdecomp:start func_L39_004D0CE0 */
typedef union {
    struct {
        u32 day : 8;
        u32 hour : 8;
        u32 minute : 8;
        u32 second : 8;
    } f;
    u32 w;
} Seed_004D0CE0;

extern s32 dnas_read_clock(u8 *);
extern void dnas_random_seed(u32);

/* dnas_seed_from_clock: Use the day and time fields of the device clock to seed the generator.
 * Return zero. */
s32 dnas_seed_from_clock(void) {
    u8 clock[8];
    Seed_004D0CE0 seed;

    dnas_read_clock(clock);
    seed.f.day = clock[5];
    seed.f.hour = clock[3];
    seed.f.minute = clock[2];
    seed.f.second = clock[1];
    dnas_random_seed(seed.w);
    return 0;
}
/* localdecomp:end func_L39_004D0CE0 */

/* localdecomp:start func_L39_004D0D68 */
/* from rac4-decomp's func_003F6470 */
/* dnas_mix_identifier: Combine the eight-byte identifier with mask in place and return
 * identifier. */
u8 *dnas_mix_identifier(u8 *mask, u8 *identifier) {
    s32 i;

    for (i = 0; i < 8; i++) {
        identifier[i] ^= mask[i];
    }
    return identifier;
}
/* localdecomp:end func_L39_004D0D68 */

/* localdecomp:start func_L39_004D0DA8 */
/* best: 81 diff with this while(...){...; break;} form (if form also far). Retail lays the body (key hash, info struct, 4F4F68, 4F6A80) before the three checks (6ED0, 6FA0, 4E58) and enters with "b" to the checks, i.e. a rotated loop, and hoists only &`dnas_algorithm_mask` into $s6; this loop form also hoists &h, arg6 and `dnas_context_method_getter`. Args: a0->s2, a1->s7, a2..t0->s3..s5, arg5->s1, arg6->fp. */
typedef struct { s32 w[2]; } DnasEncryptLabel;
typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} DnasEncryptContextInfo;
extern DnasEncryptLabel dnas_encrypt_operation_label __attribute__((section(".data")));
extern s32 dnas_algorithm_mask[];
extern s32 dnas_context_method_getter[];
extern s32 crypto_obj_new(s32 *);
extern s32 crypto_obj_apply_getter(s32, void *, s32);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, DnasEncryptContextInfo *);
extern s32 alg_load_encrypt_key_checked(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* dnas_init_encrypt: Set up an encryption context for key_data, key_type and the selected
 * algorithm parameters. Store it in output and return the library status. */
s32 dnas_init_encrypt(s32 key_data, void *algorithm, s32 provider, s32 mode, s32 *params, void *key_type, s32 *output) {
    DnasEncryptLabel label = dnas_encrypt_operation_label;
    DnasEncryptContextInfo info;
    s32 key_handle = 0;
    s32 context = 0;
    s32 ret;

    while ((ret = crypto_obj_new(&key_handle)) == 0 && (ret = crypto_obj_apply_getter(key_handle, key_type, key_data)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = (s32)params;
        info.label = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, (u8 *)&label);
        info.flags = 0;
        ret = crypto_handle_generate_and_set(context, dnas_context_method_getter, &info);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked(context, key_handle, algorithm, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
/* localdecomp:end func_L39_004D0DA8 */

/* localdecomp:start func_L39_004D0EF8 */
typedef struct { void *p; void *q; s32 r; } DnasDesAlgorithm;
extern DnasDesAlgorithm dnas_des_encrypt_algorithm;
extern u8 dnas_des_encrypt_provider[];
extern u8 dnas_des_encrypt_mode[];
extern s32 dnas_algorithm_mask[];
extern s32 dnas_des_key_type_getter[];
extern s32 dnas_init_encrypt(s32, void *, s32, s32, s32 *, void *, s32 *);

/* dnas_init_des_encrypt: Open a single-key encryption context for key in output. Return the
 * setup status. */
s32 dnas_init_des_encrypt(s32 key, s32 *output) {
    DnasDesAlgorithm algorithm;
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_encrypt_algorithm;
    __builtin_memcpy(provider, dnas_des_encrypt_provider, 8);
    __builtin_memcpy(mode, dnas_des_encrypt_mode, 8);
    size = 8;
    provider_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, provider);
    mode_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, mode);
    return dnas_init_encrypt(key, &algorithm, provider_id, mode_id, &size, dnas_des_key_type_getter, output);
}
/* localdecomp:end func_L39_004D0EF8 */

/* localdecomp:start func_L39_004D0FE8 */
typedef struct { void *p; void *q; s32 r; } DnasDesCbcAlgorithm;
typedef struct { s32 iv; s32 length; } DnasDesCbcIvParams;
extern DnasDesCbcAlgorithm dnas_des_cbc_encrypt_algorithm;
extern u8 dnas_des_cbc_encrypt_provider[];
extern u8 dnas_des_cbc_encrypt_mode[];
extern s32 dnas_algorithm_mask[];
extern s32 dnas_des_key_type_getter[];
extern s32 dnas_init_encrypt(s32, void *, s32, s32, s32 *, void *, s32 *);

/* dnas_init_des_cbc_encrypt: Initialize encryption with key and the eight-byte iv. Return the
 * status and store the context in output. */
s32 dnas_init_des_cbc_encrypt(s32 key, s32 iv, s32 *output) {
    DnasDesCbcAlgorithm algorithm;
    DnasDesCbcIvParams params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;

    algorithm = dnas_des_cbc_encrypt_algorithm;
    __builtin_memcpy(provider, dnas_des_cbc_encrypt_provider, 8);
    __builtin_memcpy(mode, dnas_des_cbc_encrypt_mode, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, provider);
    mode_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, mode);
    return dnas_init_encrypt(key, &algorithm, provider_id, mode_id, (s32 *)&params, dnas_des_key_type_getter, output);
}
/* localdecomp:end func_L39_004D0FE8 */

/* localdecomp:start func_L39_004D10D8 */
typedef struct { void *p; void *q; s32 r; } DnasTripleAlgorithm;
extern DnasTripleAlgorithm dnas_triple_encrypt_algorithm;
extern u8 dnas_triple_encrypt_provider[];
extern u8 dnas_triple_encrypt_mode[];
extern s32 dnas_algorithm_mask[];
extern s32 des3_key_info_type_get(void **);
extern s32 dnas_init_encrypt(s32, void *, s32, s32, s32 *, void *, s32 *);

/* copy_004D10D8: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D10D8(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* clear_004D10D8: Clear n bytes of the temporary buffer. */
static __inline__ void clear_004D10D8(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* dnas_init_triple_encrypt: Assemble three key parts and initialize encryption in output. Clear
 * the temporary keys and return the setup status. */
s32 dnas_init_triple_encrypt(u8 *first, u8 *second, u8 *third, s32 *output) {
    DnasTripleAlgorithm algorithm;
    u8 keys[24];
    u8 provider[8];
    u8 mode[8];
    s32 size;
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_triple_encrypt_algorithm;
    __builtin_memcpy(provider, dnas_triple_encrypt_provider, 8);
    __builtin_memcpy(mode, dnas_triple_encrypt_mode, 8);
    copy_004D10D8(keys, first, 8);
    copy_004D10D8(keys + 8, second, 8);
    copy_004D10D8(keys + 16, third, 8);
    size = 8;
    provider_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, provider);
    mode_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, mode);
    ret = dnas_init_encrypt((s32)keys, &algorithm, provider_id, mode_id, &size, des3_key_info_type_get, output);
    clear_004D10D8(keys, 24);
    return ret;
}
/* localdecomp:end func_L39_004D10D8 */

/* localdecomp:start func_L39_004D1268 */
typedef struct { void *p; void *q; s32 r; } DnasTripleCbcAlgorithm;
typedef struct { s32 iv; s32 length; } DnasTripleCbcIvParams;
extern DnasTripleCbcAlgorithm dnas_triple_cbc_encrypt_algorithm;
extern u8 dnas_triple_cbc_encrypt_provider[];
extern u8 dnas_triple_cbc_encrypt_mode[];

/* copy_004D1268: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D1268(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* clear_004D1268: Clear n bytes of the temporary buffer. */
static __inline__ void clear_004D1268(u8 *p, s32 n) {
    u8 *q = p + n - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        *q-- = 0;
    }
}

/* dnas_init_triple_cbc_encrypt: Set up the three-key encryption context with iv in output. Clear
 * the temporary keys and return the status. */
s32 dnas_init_triple_cbc_encrypt(u8 *first, u8 *second, u8 *third, s32 iv, s32 *output) {
    DnasTripleCbcAlgorithm algorithm;
    u8 keys[24];
    DnasTripleCbcIvParams params;
    u8 provider[8];
    u8 mode[8];
    s32 provider_id;
    s32 mode_id;
    s32 ret;

    algorithm = dnas_triple_cbc_encrypt_algorithm;
    __builtin_memcpy(provider, dnas_triple_cbc_encrypt_provider, 8);
    __builtin_memcpy(mode, dnas_triple_cbc_encrypt_mode, 8);
    copy_004D1268(keys, first, 8);
    copy_004D1268(keys + 8, second, 8);
    copy_004D1268(keys + 16, third, 8);
    params.iv = iv;
    params.length = 8;
    provider_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, provider);
    mode_id = (s32)dnas_mix_identifier((u8 *)dnas_algorithm_mask, mode);
    ret = dnas_init_encrypt((s32)keys, &algorithm, provider_id, mode_id, (s32 *)&params, des3_key_info_type_get, output);
    clear_004D1268(keys, 24);
    return ret;
}
/* localdecomp:end func_L39_004D1268 */

/* localdecomp:start func_L39_004D13F8 */
extern s32 alg_encrypt_update_checked(void *, void *, void *, void *, void *, void *, void *, void *);

/* dnas_encrypt_blocks: Encrypt blocks of eight bytes from input to output with context. Return
 * zero or an error on failure or short output. */
s32 dnas_encrypt_blocks(s32 context, s32 input, s32 output, s32 blocks) {
    s32 produced;
    s32 bytes;
    s32 status;

    do {
        bytes = blocks * 8;
        status = alg_encrypt_update_checked((void *)context, (void *)output, &produced, (void *)bytes, (void *)input, (void *)bytes, 0, 0);
        if (status != 0) {
            break;
        }
        if (produced != bytes) {
            status = -2;
        }
    } while (0);
    return status;
}
/* localdecomp:end func_L39_004D13F8 */

LINKER_REMNANT("asm/levels", func_L39_004D1458);

/* localdecomp:start func_L39_004D1460 */
// file: src/levels/39_multiplayer_menu/L39_004D0C78.c
extern s32 dnas_encrypt_blocks(s32, s32, s32, s32);
/* dnas_triple_encrypt_blocks: Pass blocks of input to the encryption context and return the
 * output transfer status. */
s32 dnas_triple_encrypt_blocks(s32 context, s32 input, s32 output, s32 blocks) {
    return dnas_encrypt_blocks(context, input, output, blocks);
}
/* localdecomp:end func_L39_004D1460 */

LINKER_REMNANT("asm/levels", func_L39_004D1478);
