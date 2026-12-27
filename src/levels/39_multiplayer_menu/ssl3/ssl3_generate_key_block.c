#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ssl3/ssl3_generate_key_block.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EB8B0 */
/* OpenSSL's ssl3_generate_key_block (s3_enc.c), EVP contexts made with EVP_MD_CTX_create */
typedef struct {
    u8 pad0[0x10];
    s32 master_key_length;
    u8 master_key[0x30];
} SslSession;
typedef struct {
    u8 pad0[0x44];
    u8 server_random[0x20];
    u8 client_random[0x20];
} Ssl3State_004EB8B0;
typedef struct {
    u8 pad0[0x54];
    Ssl3State_004EB8B0 *s3;
    u8 pad58[0xB0 - 0x58];
    SslSession *session;
} SslConnection_004EB8B0;

extern void *evp_md_ctx_new(void);
extern void *evp_md5(void);
extern void *evp_sha1(void);
extern s32 evp_digest_init(void *, void *);
extern s32 evp_md_ctx_size(void *);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, void *, u32 *);
extern void evp_md_ctx_free(void *);
extern void *mp_memcpy(void *, const void *, u32);
extern void *mp_memset(void *, s32, u32);

/*
 * Expand the master secret and server and client randoms of ssl into length bytes at out for both
 * record directions.
 */
void ssl3_generate_key_block(SslConnection_004EB8B0 *ssl, u8 *out, s32 length)
{
    void *md5;
    void *sha1;
    u8 prefix[16];
    u8 hash[32];
    u32 digest_len;
    u8 letter = 'A';
    s32 offset, j, prefix_len;
    s32 md5_size, sha1_size;

    prefix_len = 0;
    md5 = evp_md_ctx_new();
    sha1 = evp_md_ctx_new();
    evp_digest_init(md5, evp_md5());
    evp_digest_init(sha1, evp_sha1());
    md5_size = evp_md_ctx_size(md5);
    sha1_size = evp_md_ctx_size(sha1);
    for (offset = 0; offset < length; offset += md5_size) {
        prefix_len++;
        for (j = 0; j < prefix_len; j++)
            prefix[j] = letter;
        letter++;
        evp_digest_init(sha1, 0);
        evp_digest_update(sha1, prefix, prefix_len);
        evp_digest_update(sha1, ssl->session->master_key, ssl->session->master_key_length);
        evp_digest_update(sha1, ssl->s3->server_random, 32);
        evp_digest_update(sha1, ssl->s3->client_random, 32);
        evp_digest_final(sha1, hash, &digest_len);

        evp_digest_init(md5, 0);
        evp_digest_update(md5, ssl->session->master_key, ssl->session->master_key_length);
        evp_digest_update(md5, hash, sha1_size);
        if (offset + md5_size > length) {
            evp_digest_final(md5, hash, &digest_len);
            mp_memcpy(out, hash, length - offset);
        } else {
            evp_digest_final(md5, out, &digest_len);
        }
        out += md5_size;
    }
    mp_memset(hash, 0, sha1_size);
    evp_md_ctx_free(md5);
    evp_md_ctx_free(sha1);
}
/* localdecomp:end func_L39_004EB8B0 */

/* localdecomp:start func_L39_004EBB10 */
/* OpenSSL 0.9.x tls1_change_cipher_state (t1_enc.c) */
typedef struct SslCipherDirection {
    /* 0x00 */ s32 mac_size;
    /* 0x04 */ void *md_ctx;
    /* 0x08 */ void *cipher_ctx;
} SslCipherDirection;
typedef struct SslCipher { char pad[0x10]; unsigned long algorithms; unsigned long algo_strength; } SslCipher;
typedef struct Ssl3State {
    /* 0x000 */ char pad0[0xC];
    /* 0x00C */ u8 read_sequence[8];
    /* 0x014 */ u8 read_mac_secret[0x14];
    /* 0x028 */ u8 write_sequence[8];
    /* 0x030 */ u8 write_mac_secret[0x14];
    /* 0x044 */ u8 server_random[0x20];
    /* 0x064 */ u8 client_random[0x20];
    /* 0x084 */ char pad1[0x15C - 0x84];
    /* 0x15C */ SslCipher *new_cipher;
    /* 0x160 */ char pad2[0x184 - 0x160];
    /* 0x184 */ s32 key_block_length;
    /* 0x188 */ u8 *key_block;
    /* 0x18C */ void *new_sym_enc;
    /* 0x190 */ void *new_hash;
} Ssl3State;
typedef struct SslSession_004EBB10 {
    /* 0x00 */ s32 version;
    /* 0x04 */ s32 key_arg_length;
} SslSession_004EBB10;
typedef struct SslConnection {
    /* 0x00 */ char pad0[0x54];
    /* 0x54 */ Ssl3State *s3;
    /* 0x58 */ char pad1[0x10];
    /* 0x68 */ SslCipherDirection read;
    /* 0x74 */ SslCipherDirection write;
    /* 0x80 */ void *free_digest;
    /* 0x84 */ char pad3[0x2C];
    /* 0xB0 */ SslSession_004EBB10 *session;
} SslConnection;
extern s32 evp_cipher_ctx_new(void);
extern s32 hash_method_digest_size(void *);
extern s32 evp_cipher_ctx_reset(s32);
extern s32 evp_cipher_key_length(void *);
extern s32 level_widget_get_color(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void EVP_CipherInit(s32 *, s32, s32, s32, s32);

/*
 * Install the SSL 3 keys for the direction selected by which and reset its sequence number. Return
 * 1 on success or zero on error.
 */
s32 ssl3_change_cipher_state(SslConnection *ssl, s32 which) {
    u8 expanded_key[32];
    u8 expanded_iv[32];
    u8 *mac_secret;
    s32 cipher_ctx;
    u8 *block, *mac_key, *key, *iv, *first_random, *second_random;
    void *cipher, *digest, *digest_ctx;
    SslCipherDirection *direction;
    s32 export_cipher, offset, mac_len, key_len, iv_len;

    cipher = ssl->s3->new_sym_enc;
    digest = ssl->s3->new_hash;
    export_cipher = (s32)(ssl->s3->new_cipher->algorithms >> 20) & 1;
    if (which & 1) {
        mp_memset(ssl->s3->read_sequence, 0, 8);
        direction = &ssl->read;
        mac_secret = ssl->s3->read_mac_secret;
    } else {
        mp_memset(ssl->s3->write_sequence, 0, 8);
        direction = &ssl->write;
        mac_secret = ssl->s3->write_mac_secret;
    }
    if (direction->cipher_ctx == 0) {
        if ((direction->cipher_ctx = evp_cipher_ctx_new()) == 0) goto err;
    }
    if (direction->md_ctx == 0) {
        if ((direction->md_ctx = evp_md_ctx_new()) == 0) goto err;
    }
    ssl->free_digest = evp_md_ctx_free;
    if (!evp_digest_init(direction->md_ctx, digest)) goto err;
    direction->mac_size = hash_method_digest_size(digest);
    cipher_ctx = (s32)direction->cipher_ctx;
    if (!evp_cipher_ctx_reset(cipher_ctx)) goto err;

    block = ssl->s3->key_block;
    mac_len = hash_method_digest_size(digest);
    if (export_cipher) {
        key_len = ssl->s3->new_cipher->algo_strength & 0xFF;
    } else {
        key_len = evp_cipher_key_length(cipher);
    }
    iv_len = level_widget_get_color(cipher);
    /* Client write and server read use the first key in each pair. */
    if (which == 0x12 || which == 0x21) {
        mac_key = &block[0]; offset = mac_len + mac_len;
        key = &block[offset]; offset += key_len + key_len;
        iv = &block[offset]; offset += iv_len + iv_len;
        first_random = ssl->s3->client_random;
        second_random = ssl->s3->server_random;
    } else {
        offset = mac_len;
        mac_key = &block[offset]; offset += mac_len + key_len;
        key = &block[offset]; offset += key_len + iv_len;
        iv = &block[offset]; offset += iv_len;
        first_random = ssl->s3->server_random;
        second_random = ssl->s3->client_random;
    }
    if (offset > ssl->s3->key_block_length) {
        ERR_put_error(0x14, 0x81, 0x9D, 0, 0);
        goto err2;
    }
    mp_memcpy(mac_secret, mac_key, mac_len);
    if (export_cipher) {
        digest_ctx = evp_md_ctx_new();
        evp_digest_init(digest_ctx, evp_md5());
        evp_digest_update(digest_ctx, key, key_len);
        evp_digest_update(digest_ctx, first_random, 32);
        evp_digest_update(digest_ctx, second_random, 32);
        evp_digest_final(digest_ctx, expanded_key, 0);
        key = expanded_key;
        if (iv_len > 0) {
            evp_digest_init(digest_ctx, 0);
            evp_digest_update(digest_ctx, first_random, 32);
            evp_digest_update(digest_ctx, second_random, 32);
            evp_digest_final(digest_ctx, expanded_iv, 0);
            iv = expanded_iv;
        }
        evp_md_ctx_free(digest_ctx);
    }
    ssl->session->key_arg_length = 0;
    if (!((s32 (*)(s32 *, s32, s32, s32, s32))EVP_CipherInit)((s32 *)cipher_ctx, (s32)cipher, (s32)key, (s32)iv, which & 2)) goto err2;
    mp_memset(expanded_key, 0, 32);
    mp_memset(expanded_iv, 0, 32);
    return 1;
err:
    ERR_put_error(0x14, 0x81, 0x21, 0, 0);
err2:
    return 0;
}
/* localdecomp:end func_L39_004EBB10 */
