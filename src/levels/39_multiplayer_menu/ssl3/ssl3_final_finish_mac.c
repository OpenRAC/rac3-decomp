#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ssl3/ssl3_final_finish_mac.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* declared by functions of L39_004EB840.c, which this file was cut from */
extern s32 ssl3_handshake_mac(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004EC1B8 */

/*
 * Write the two SSL 3 Finished hashes for sender of sender_len bytes consecutively at out. Return
 * their total length or zero on failure.
 */
s32 ssl3_final_finish_mac(s32 ssl, s32 md5, s32 sha1, s32 sender, s32 sender_len, s32 out) {
    s32 md5_len;
    s32 sha1_len;

    md5_len = ssl3_handshake_mac(ssl, md5, sender, sender_len, out);
    if (md5_len == 0) {
        return 0;
    }
    sha1_len = ssl3_handshake_mac(ssl, sha1, sender, sender_len, out + md5_len);
    if (sha1_len == 0) {
        return 0;
    }
    return md5_len + sha1_len;
}
/* localdecomp:end func_L39_004EC1B8 */

/* localdecomp:start func_L39_004EC250 */
extern s32 EVP_MD_CTX_copy(void *, void *);
extern u32 evp_md_ctx_size(void *);
extern void *evp_get_first_word_a(void *);
extern s32 evp_digest_init(void *, void *);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, void *, u32 *);
extern u8 ssl3_mac_pad_one[];
extern u8 ssl3_mac_pad_two[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 length;
} Ssl3HandshakeMacConnectionUnkB0;


/* OpenSSL's ssl3_handshake_mac */
/*
 * Finish a copy of digest using the optional label of label_len bytes and the session secret of
 * ssl. Return bytes written to out or zero.
 */
s32 ssl3_handshake_mac(s32 ssl, s32 digest, s32 label, s32 label_len, s32 out) {
    struct Ssl3HandshakeMacConnection *connection = ssl;
    u8 *sender = (u8 *)label;
    u8 *cursor = (u8 *)out;
    u8 inner[32];
    u32 inner_len;
    u32 length;
    s32 size, pad_len;

    if (EVP_MD_CTX_copy(connection->ctx, (void *)digest) == 0) {
        return 0;
    }
    size = evp_md_ctx_size(connection->ctx);
    pad_len = (48 / size) * size;
    if (sender != 0) {
        evp_digest_update(connection->ctx, sender, label_len);
    }
    evp_digest_update(connection->ctx, ((u8 *)connection->unk_B0) + 0x14, ((Ssl3HandshakeMacConnectionUnkB0 *)connection->unk_B0)->length);
    evp_digest_update(connection->ctx, ssl3_mac_pad_one, pad_len);
    evp_digest_final(connection->ctx, inner, &inner_len);

    evp_digest_init(connection->ctx, evp_get_first_word_a(connection->ctx));
    evp_digest_update(connection->ctx, ((u8 *)connection->unk_B0) + 0x14, ((Ssl3HandshakeMacConnectionUnkB0 *)connection->unk_B0)->length);
    evp_digest_update(connection->ctx, ssl3_mac_pad_two, pad_len);
    evp_digest_update(connection->ctx, inner, inner_len);
    evp_digest_final(connection->ctx, cursor, &length);
    return length;
}
/* localdecomp:end func_L39_004EC250 */

/* localdecomp:start func_L39_004EC378 */

typedef struct SslRecord {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
    u8 *input;
} SslRecord;

/* OpenSSL's ssl3_mac */
/*
 * Write the SSL 3 MAC of the current record to md and advance its sequence number. Select the
 * write side for send. Return the digest length.
 */
s32 ssl3_mac(struct Ssl3MacSsl *ssl, u8 *md, s32 send) {
    SslRecord *record;
    u8 *secret, *sequence;
    void *ctx;
    u8 *cursor, record_type;
    u32 md_size;
    s32 pad_len, i;

    if (send) {
        record = (ssl->unk_54 + 0xCC);
        secret = ssl->unk_54 + 0x30;
        sequence = ssl->unk_54 + 0x28;
        ctx = ssl->ctx_78;
        md_size = ssl->md_size_74;
    } else {
        record = (ssl->unk_54 + 0xB4);
        secret = ssl->unk_54 + 0x14;
        sequence = ssl->unk_54 + 0xC;
        ctx = ssl->ctx_6C;
        md_size = ssl->md_size_68;
    }

    pad_len = (48 / md_size) * md_size;

    evp_digest_init(ctx, 0);
    evp_digest_update(ctx, secret, md_size);
    evp_digest_update(ctx, ssl3_mac_pad_one, pad_len);
    evp_digest_update(ctx, sequence, 8);
    record_type = record->type;
    evp_digest_update(ctx, &record_type, 1);
    cursor = md;
    *cursor++ = record->length >> 8;
    *cursor++ = record->length;
    evp_digest_update(ctx, md, 2);
    evp_digest_update(ctx, record->input, record->length);
    evp_digest_final(ctx, md, 0);

    evp_digest_init(ctx, 0);
    evp_digest_update(ctx, secret, md_size);
    evp_digest_update(ctx, ssl3_mac_pad_two, pad_len);
    evp_digest_update(ctx, md, md_size);
    evp_digest_final(ctx, md, &md_size);

    /* Increment the big-endian sequence number with carry. */
    for (i = 7; i >= 0; i--) {
        ++sequence[i];
        if (sequence[i] != 0) {
            break;
        }
    }
    return md_size;
}
/* localdecomp:end func_L39_004EC378 */

/* localdecomp:start func_L39_004EC548 */
extern s32 mp_strlen(const char *);
extern char *ssl3_master_secret_prefixes[];

/*
 * Combine len bytes of premaster with the randoms of ssl in three digest rounds. Return bytes
 * written to out or zero on failure.
 */
s32 ssl3_generate_master_secret(struct Ssl3GenerateMasterSecretSsl *ssl, u8 *out, u8 *premaster, s32 len) {
    u8 hash[32];
    u32 length;
    s32 i;
    s32 written;

    written = 0;
    for (i = 0; i < 3; i++) {
        if (evp_digest_init(ssl->ctx, ((struct Ssl3GenerateMasterSecretRecord *)ssl->unk_DC)->unk_108) == 0) {
            return 0;
        }
        evp_digest_update(ssl->ctx, ssl3_master_secret_prefixes[i], mp_strlen(ssl3_master_secret_prefixes[i]));
        evp_digest_update(ssl->ctx, premaster, len);
        evp_digest_update(ssl->ctx, ((u8 *)ssl->unk_54) + 0x64, 0x20);
        evp_digest_update(ssl->ctx, ((u8 *)ssl->unk_54) + 0x44, 0x20);
        evp_digest_final(ssl->ctx, hash, &length);
        if (evp_digest_init(ssl->ctx, ((struct Ssl3GenerateMasterSecretRecord *)ssl->unk_DC)->unk_104) == 0) {
            return 0;
        }
        evp_digest_update(ssl->ctx, premaster, len);
        evp_digest_update(ssl->ctx, hash, length);
        evp_digest_final(ssl->ctx, out, &length);
        out += length;
        written += length;
    }
    return written;
}
/* localdecomp:end func_L39_004EC548 */

/* localdecomp:start func_L39_004EC6A8 */
/* OpenSSL's ssl3_alert_code (s3_lib.c): an SSL_AD_* alert to its SSL3_AD_* code */
/*
 * Return the SSL 3 wire alert corresponding to code, folding newer errors into supported alerts.
 * Return -1 for an unsupported code.
 */
s32 ssl3_alert_code(s32 code) {
    switch (code) {
    case 0: return 0;
    case 10: return 10;
    case 20: return 20;
    case 21: return 20;
    case 22: return 20;
    case 30: return 30;
    case 40: return 40;
    case 41: return 41;
    case 42: return 42;
    case 43: return 43;
    case 44: return 44;
    case 45: return 45;
    case 46: return 46;
    case 47: return 47;
    case 48: return 42;
    case 49: return 40;
    case 50: return 40;
    case 51: return 40;
    case 60: return 40;
    case 70: return 40;
    case 71: return 40;
    case 80: return 40;
    case 90: return 40;
    case 100: return -1;
    default: return -1;
    }
}
/* localdecomp:end func_L39_004EC6A8 */
