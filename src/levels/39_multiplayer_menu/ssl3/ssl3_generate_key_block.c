#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EB8B0 */
/* OpenSSL's ssl3_generate_key_block (s3_enc.c), EVP contexts made with EVP_MD_CTX_create */
typedef struct {
    u8 pad0[0x10];
    s32 master_key_length;
    u8 master_key[0x30];
} SslSession_004EB8B0;
typedef struct {
    u8 pad0[0x44];
    u8 server_random[0x20];
    u8 client_random[0x20];
} Ssl3State_004EB8B0;
typedef struct {
    u8 pad0[0x54];
    Ssl3State_004EB8B0 *s3;
    u8 pad58[0xB0 - 0x58];
    SslSession_004EB8B0 *session;
} SslConnection_004EB8B0;

extern void *func_L39_004DE940(void);
extern void *func_L39_004DF698(void);
extern void *func_L39_004DF6A8(void);
extern s32 func_L39_004DD690(void *, void *);
extern s32 func_L39_004DE8E8(void *);
extern void func_L39_004DD778(void *, void *, s32);
extern void func_L39_004DD7A8(void *, void *, u32 *);
extern void func_L39_004DE9B8(void *);
extern void *func_11D380(void *, const void *, u32);
extern void *func_11D534(void *, s32, u32);

/* ssl3_generate_key_block: Expand the master secret and server and client randoms of ssl into
 * length bytes at out for both record directions. */
void func_L39_004EB8B0(SslConnection_004EB8B0 *ssl, u8 *out, s32 length)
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
    md5 = func_L39_004DE940();
    sha1 = func_L39_004DE940();
    func_L39_004DD690(md5, func_L39_004DF698());
    func_L39_004DD690(sha1, func_L39_004DF6A8());
    md5_size = func_L39_004DE8E8(md5);
    sha1_size = func_L39_004DE8E8(sha1);
    for (offset = 0; offset < length; offset += md5_size) {
        prefix_len++;
        for (j = 0; j < prefix_len; j++)
            prefix[j] = letter;
        letter++;
        func_L39_004DD690(sha1, 0);
        func_L39_004DD778(sha1, prefix, prefix_len);
        func_L39_004DD778(sha1, ssl->session->master_key, ssl->session->master_key_length);
        func_L39_004DD778(sha1, ssl->s3->server_random, 32);
        func_L39_004DD778(sha1, ssl->s3->client_random, 32);
        func_L39_004DD7A8(sha1, hash, &digest_len);

        func_L39_004DD690(md5, 0);
        func_L39_004DD778(md5, ssl->session->master_key, ssl->session->master_key_length);
        func_L39_004DD778(md5, hash, sha1_size);
        if (offset + md5_size > length) {
            func_L39_004DD7A8(md5, hash, &digest_len);
            func_11D380(out, hash, length - offset);
        } else {
            func_L39_004DD7A8(md5, out, &digest_len);
        }
        out += md5_size;
    }
    func_11D534(hash, 0, sha1_size);
    func_L39_004DE9B8(md5);
    func_L39_004DE9B8(sha1);
}
/* localdecomp:end func_L39_004EB8B0 */

/* localdecomp:start func_L39_004EBB10 */
/* OpenSSL 0.9.x tls1_change_cipher_state (t1_enc.c) */
typedef struct CipherDirection_004EBB10 { s32 mac_size; void *md_ctx; void *cipher_ctx; } CipherDirection_004EBB10;
typedef struct Cipher_004EBB10 { char pad[0x10]; unsigned long algorithms; unsigned long algo_strength; } Cipher_004EBB10;
typedef struct Ssl3State_004EBB10 {
    char pad0[0xC]; u8 read_sequence[8];
    u8 read_mac_secret[0x14];
    u8 write_sequence[8];
    u8 write_mac_secret[0x14];
    u8 server_random[0x20];
    u8 client_random[0x20];
    char pad1[0x15C - 0x84]; Cipher_004EBB10 *new_cipher;
    char pad2[0x184 - 0x160]; s32 key_block_length;
    u8 *key_block;
    void *new_sym_enc;
    void *new_hash;
} Ssl3State_004EBB10;
typedef struct SslSession_004EBB10 { s32 version; s32 key_arg_length; } SslSession_004EBB10;
typedef struct SslConnection_004EBB10 {
    char pad0[0x54]; Ssl3State_004EBB10 *s3;
    char pad1[0x10]; CipherDirection_004EBB10 read; CipherDirection_004EBB10 write;
    void *free_digest;
    char pad3[0x2C]; SslSession_004EBB10 *session;
} SslConnection_004EBB10;
extern s32 func_L39_004DE550(void);
extern s32 func_L01_00494120(void *);
extern s32 func_L39_004DE458(s32);
extern s32 func_L39_004DE8F8(void *);
extern s32 func_L01_004CC758(void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_00504B50(s32 *, s32, s32, s32, s32);

/* ssl3_change_cipher_state: Install the SSL 3 keys for the direction selected by which and reset
 * its sequence number. Return 1 on success or zero on error. */
s32 func_L39_004EBB10(SslConnection_004EBB10 *ssl, s32 which) {
    u8 expanded_key[32];
    u8 expanded_iv[32];
    u8 *mac_secret;
    s32 cipher_ctx;
    u8 *block, *mac_key, *key, *iv, *first_random, *second_random;
    void *cipher, *digest, *digest_ctx;
    CipherDirection_004EBB10 *direction;
    s32 export_cipher, offset, mac_len, key_len, iv_len;

    cipher = ssl->s3->new_sym_enc;
    digest = ssl->s3->new_hash;
    export_cipher = (s32)(ssl->s3->new_cipher->algorithms >> 20) & 1;
    if (which & 1) {
        func_11D534(ssl->s3->read_sequence, 0, 8);
        direction = &ssl->read;
        mac_secret = ssl->s3->read_mac_secret;
    } else {
        func_11D534(ssl->s3->write_sequence, 0, 8);
        direction = &ssl->write;
        mac_secret = ssl->s3->write_mac_secret;
    }
    if (direction->cipher_ctx == 0) {
        if ((direction->cipher_ctx = func_L39_004DE550()) == 0) goto err;
    }
    if (direction->md_ctx == 0) {
        if ((direction->md_ctx = func_L39_004DE940()) == 0) goto err;
    }
    ssl->free_digest = func_L39_004DE9B8;
    if (!func_L39_004DD690(direction->md_ctx, digest)) goto err;
    direction->mac_size = func_L01_00494120(digest);
    cipher_ctx = (s32)direction->cipher_ctx;
    if (!func_L39_004DE458(cipher_ctx)) goto err;

    block = ssl->s3->key_block;
    mac_len = func_L01_00494120(digest);
    if (export_cipher) {
        key_len = ssl->s3->new_cipher->algo_strength & 0xFF;
    } else {
        key_len = func_L39_004DE8F8(cipher);
    }
    iv_len = func_L01_004CC758(cipher);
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
        func_L39_004BC6C8(0x14, 0x81, 0x9D, 0, 0);
        goto err2;
    }
    func_11D380(mac_secret, mac_key, mac_len);
    if (export_cipher) {
        digest_ctx = func_L39_004DE940();
        func_L39_004DD690(digest_ctx, func_L39_004DF698());
        func_L39_004DD778(digest_ctx, key, key_len);
        func_L39_004DD778(digest_ctx, first_random, 32);
        func_L39_004DD778(digest_ctx, second_random, 32);
        func_L39_004DD7A8(digest_ctx, expanded_key, 0);
        key = expanded_key;
        if (iv_len > 0) {
            func_L39_004DD690(digest_ctx, 0);
            func_L39_004DD778(digest_ctx, first_random, 32);
            func_L39_004DD778(digest_ctx, second_random, 32);
            func_L39_004DD7A8(digest_ctx, expanded_iv, 0);
            iv = expanded_iv;
        }
        func_L39_004DE9B8(digest_ctx);
    }
    ssl->session->key_arg_length = 0;
    if (!((s32 (*)(s32 *, s32, s32, s32, s32))func_L39_00504B50)((s32 *)cipher_ctx, (s32)cipher, (s32)key, (s32)iv, which & 2)) goto err2;
    func_11D534(expanded_key, 0, 32);
    func_11D534(expanded_iv, 0, 32);
    return 1;
err:
    func_L39_004BC6C8(0x14, 0x81, 0x21, 0, 0);
err2:
    return 0;
}
/* localdecomp:end func_L39_004EBB10 */
