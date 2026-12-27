#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ssl3/ssl3_setup_key_block.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EBE78 */
extern s32 ssl_cipher_get_evp(void *, void **, void **);
extern s32 evp_cipher_key_length(void *);
extern s32 hash_method_digest_size(void *);
extern s32 level_widget_get_color(void *);
extern void ssl3_cleanup_key_block(void *);
extern void *CRYPTO_malloc(s32);
extern void ssl3_generate_key_block(void *, void *, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xAC];
    /* 0xAC */ void *suite;
} Ssl3CleanupKeyBlockSslUnkB0;


/*
 * Resolve the session cipher and allocate key material for both directions of ssl if absent.
 * Return 1 on success or zero on failure.
 */
s32 ssl3_setup_key_block(struct Ssl3CleanupKeyBlockSsl *ssl) {
    void *methods[2];
    s32 length;
    void *block;

    if (((struct Ssl3SetupKeyBlockRecord *)ssl->unk_54)->length != 0) {
        return 1;
    }
    if (ssl_cipher_get_evp(((Ssl3CleanupKeyBlockSslUnkB0 *)ssl->unk_B0)->suite, &methods[0], &methods[1]) == 0) {
        ERR_put_error(0x14, 0x9E, 0x8A, 0, 0);
        return 0;
    }
    ((struct Ssl3SetupKeyBlockRecord *)ssl->unk_54)->unk_18C = methods[0];
    ((struct Ssl3SetupKeyBlockRecord *)ssl->unk_54)->unk_190 = methods[1];
    length = evp_cipher_key_length(methods[0]) + hash_method_digest_size(methods[1]) + level_widget_get_color(methods[0]);
    length = length * 2 + 1;
    ssl3_cleanup_key_block(ssl);
    block = CRYPTO_malloc(length);
    if (block != 0) {
        ((struct Ssl3SetupKeyBlockRecord *)ssl->unk_54)->length = length;
        ((struct Ssl3SetupKeyBlockRecord *)ssl->unk_54)->unk_188 = block;
        ssl3_generate_key_block(ssl, block, length);
        return 1;
    }
    ERR_put_error(0x14, 0x9E, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004EBE78 */

/* localdecomp:start func_L39_004EBF88 */
extern void *mp_memset(void *, s32, u32);
extern void CRYPTO_free(void *);

/* Wipe and free the temporary key block of connection and reset its length. */
void ssl3_cleanup_key_block(void *connection) {
    struct Ssl3CleanupKeyBlockSsl *ssl = connection;

    if (((struct Ssl3CleanupKeyBlockRecord *)ssl->unk_54)->unk_188 != 0) {
        mp_memset(((struct Ssl3CleanupKeyBlockRecord *)ssl->unk_54)->unk_188, 0, ((struct Ssl3CleanupKeyBlockRecord *)ssl->unk_54)->unk_184);
        CRYPTO_free(((struct Ssl3CleanupKeyBlockRecord *)ssl->unk_54)->unk_188);
        ((struct Ssl3CleanupKeyBlockRecord *)ssl->unk_54)->unk_188 = 0;
    }
    ((struct Ssl3CleanupKeyBlockRecord *)ssl->unk_54)->unk_184 = 0;
}
/* localdecomp:end func_L39_004EBF88 */

/* localdecomp:start func_L39_004EBFE0 */
extern void *evp_cipher_ctx_cipher(void *);
extern u32 evp_cipher_ctx_block_size(void *);
extern void *mp_memcpy(void *, const void *, u32);
extern void method_call_finish_b(void *, u8 *, u8 *, u32);
extern void ssl3_send_alert(void *, s32, s32);

typedef struct Ssl3Record {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
    u8 *input;
} Ssl3Record;

/* OpenSSL's ssl3_enc */
/* ssl3_enc: Encrypt for send or decrypt the incoming record on ssl. Copy directly before cipher
 * activation. Return 1 on success or zero for an invalid padding length. */
s32 ssl3_enc_mp(struct Ssl3CleanupKeyBlockSsl *ssl, s32 send) {
    Ssl3Record *record;
    void *ctx;
    u64 length;
    s32 block_size, padding;
    void *cipher;

    if (send) {
        ctx = ssl->ctx2;
        record = (ssl->unk_54 + 0xCC);
    } else {
        ctx = ssl->ctx;
        record = (ssl->unk_54 + 0xB4);
    }
    if (ctx == 0) {
        cipher = 0;
    } else {
        cipher = evp_cipher_ctx_cipher(ctx);
    }

    if (ssl->unk_B0 == 0 || ctx == 0 || cipher == 0) {
        mp_memcpy(record->data, record->input, record->length);
        record->input = record->data;
    } else {
        length = record->length;
        block_size = evp_cipher_ctx_block_size(ctx);
        if (block_size != 1 && send) {
            padding = block_size - ((s32)length % block_size);
            length += padding;
            record->length += padding;
            record->input[length - 1] = padding - 1;
        }
        method_call_finish_b(ctx, record->data, record->input, length);
        if (block_size != 1 && !send) {
            padding = record->data[length - 1] + 1;
            if (padding > block_size) {
                ERR_put_error(0x14, 0x86, 0x81, 0, 0);
                ssl3_send_alert(ssl, 2, 0x33);
                return 0;
            }
            record->length -= padding;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004EBFE0 */
