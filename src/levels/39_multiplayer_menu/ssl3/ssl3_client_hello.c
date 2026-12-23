#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004C6BA0 */
/* OpenSSL ssl3_client_hello (s3_clnt.c) */
typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} ClientHelloSession;

typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} ClientHelloS3;

typedef struct {
    s32 length;
    u8 *data;
} ClientHelloBuffer;

typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    ClientHelloBuffer *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    ClientHelloS3 *s3;
    u8 pad58[0x58];
    ClientHelloSession *session;
    u8 padB4[0x58];
    s32 client_version;
} ClientHelloSsl;

extern void *mp_memcpy(void *, const void *, unsigned int);
extern s32 ssl_get_new_session(ClientHelloSsl *, s32);
extern s32 ssl_time_new(void);
extern s32 ssl_time_format(s32, s32, u8 *, s32);
extern s32 crypto_get_random_method(void);
extern void crypto_random_bytes(s32, u8 *, s32);
extern void ssl_time_free(s32);
extern void *ssl_get_ciphers(ClientHelloSsl *);
extern s32 ssl_encode_cipher_list(ClientHelloSsl *, void *, u8 *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_do_write(ClientHelloSsl *, s32);

/* ssl3_client_hello: Compose the client hello for ssl with its random, session ID and ciphers.
 * Return the handshake write result or -1. */
s32 ssl3_client_hello(ClientHelloSsl *ssl) {
    u8 *buf;
    u8 *cursor;
    u8 *header;
    s32 i;
    unsigned long length;
    s32 timestamp;
    ClientHelloS3 *s3;

    buf = ssl->init_buf->data;
    if (ssl->state == 0x1110) {
        if (ssl->session == 0 || ssl->session->ssl_version != ssl->version ||
            ssl->session->not_resumable) {
            if (!ssl_get_new_session(ssl, 0)) {
                goto err;
            }
        }
        header = buf + 4;
        s3 = ssl->s3;
        cursor = s3->client_random;
        timestamp = ssl_time_new();
        ssl_time_format(timestamp, 3, cursor, 8);
        cursor[0] = cursor[4];
        cursor[1] = cursor[5];
        cursor[2] = cursor[6];
        cursor[3] = cursor[7];
        cursor += 4;
        crypto_random_bytes(crypto_get_random_method(), cursor, 0x1C);
        ssl_time_free(timestamp);

        cursor = header;
        *(cursor++) = ssl->version >> 8;
        *(cursor++) = ssl->version;
        ssl->client_version = ssl->version;

        memcpy(cursor, ssl->s3->client_random, 0x20);
        cursor += 0x20;

        if (ssl->new_session) {
            i = 0;
        } else {
            i = ssl->session->session_id_length;
        }
        *(cursor++) = i;
        if (i != 0) {
            mp_memcpy(cursor, ssl->session->session_id, i);
            cursor += i;
        }

        i = ssl_encode_cipher_list(ssl, ssl_get_ciphers(ssl), &cursor[2]);
        if (i == 0) {
            ERR_put_error(0x14, 0x83, 0xB5, 0, 0);
            goto err;
        }
        cursor[0] = i >> 8;
        cursor[1] = i;
        cursor += 2;
        cursor += i;

        *(cursor++) = 1;
        *(cursor++) = 0;

        length = cursor - header;
        header = buf;
        *(header++) = 1;
        (header[0] = (u8)((length >> 16) & 0xff), header[1] = (u8)((length >> 8) & 0xff),
         header[2] = (u8)(length & 0xff)), header += 3;

        ssl->state = 0x1111;
        ssl->init_num = cursor - buf;
        ssl->init_off = 0;
    }
    return ssl3_do_write(ssl, 0x16);
err:
    return -1;
}
/* localdecomp:end func_L39_004C6BA0 */

/* localdecomp:start func_L39_004C6E08 */
typedef struct { u8 b[32]; } ServerRandomBytes;
typedef struct {
    char _p0[0x38];
    s32 (*decode_cipher)(void *);
    s32 (*encode_cipher)(void *, void *);
} ServerHelloMethod;
typedef struct {
    char _p0[0x44];
    s32 session_id_len;
    u8 session_id[0xAC - 0x48];
    s32 cipher;
} ServerHelloSession;
typedef struct {
    char _p0[0x44];
    ServerRandomBytes server_random;
    char _p64[0x15C - 0x64];
    s32 new_cipher;
} ServerHelloState;
typedef struct { s32 length; u8 *data; } ServerHelloBuffer;
typedef struct {
    s32 version;
    char _p4[4];
    ServerHelloMethod *method;
    char _pC[0x3C - 0xC];
    ServerHelloBuffer *init_buf;
    char _p40[0x54 - 0x40];
    ServerHelloState *ssl3;
    char _p58[4];
    s32 hit;
    char _p60[0xB0 - 0x60];
    s32 session;
    char _pB4[0x100 - 0xB4];
    s64 options;
} ServerHelloSsl;
extern s32 ssl_get_sorted_ciphers(ServerHelloSsl *);
extern s32 sk_find(s32, s32);
/* ssl3_get_server_hello: Read the server hello on ssl and check the version, session and cipher.
 * Return 1 on success or the read or alert status. */
s32 ssl3_get_server_hello(ServerHelloSsl *ssl) {
    s32 complete;
    long received;
    u8 *cursor;
    u8 *start;
    u32 len;
    u32 cipher;
    u32 alert;

    received = ssl3_get_message(ssl, 0x1120, 0x1121, 2, 0x400, &complete);
    if (complete == 0) {
        return received;
    }
    cursor = ssl->init_buf->data;
    start = cursor;
    if (cursor[0] != (ssl->version >> 8) || cursor[1] != (ssl->version & 0xFF)) {
        ERR_put_error(20, 0x92, 0x10A, 0, 0);
        alert = 0x46;
        ssl->version = (ssl->version & 0xFF00) | cursor[1];
        goto fail;
    }
    cursor += 2;
    ssl->ssl3->server_random = *(ServerRandomBytes *)cursor;
    cursor += 0x20;
    len = *cursor++;
    if (len > 0x20) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0x451, 0, 0);
        goto fail;
    }
    if (len != 0 && len == ((ServerHelloSession *)ssl->session)->session_id_len && mp_memcmp(cursor, ((ServerHelloSession *)ssl->session)->session_id, len) == 0) {
        ssl->hit = 1;
    } else {
        ssl->hit = 0;
        if (((ServerHelloSession *)ssl->session)->session_id_len != 0) {
            if (ssl_get_new_session((void *)ssl, 0) == 0) {
                alert = 0x50;
                goto fail;
            }
        }
        ((ServerHelloSession *)ssl->session)->session_id_len = len;
        mp_memcpy(((ServerHelloSession *)ssl->session)->session_id, cursor, len);
    }
    cursor += len;
    cipher = ssl->method->decode_cipher(cursor);
    if (cipher == 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0xF8, 0, 0);
        goto fail;
    }
    cursor += ssl->method->encode_cipher(0, 0);
    if (sk_find(ssl_get_sorted_ciphers(ssl), cipher) < 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0x105, 0, 0);
        goto fail;
    }
    if (ssl->hit != 0 && ((ServerHelloSession *)ssl->session)->cipher != cipher && (ssl->options & 8) == 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0xC5, 0, 0);
        goto fail;
    }
    ssl->ssl3->new_cipher = cipher;
    cipher = *cursor++;
    if (cipher != 0) {
        alert = 0x2F;
        ERR_put_error(20, 0x92, 0x101, 0, 0);
        goto fail;
    }
    if (cursor != start + (s32)received) {
        ERR_put_error(20, 0x92, 0x73, 0, 0);
        return -1;
    }
    return 1;
fail:
    ssl3_send_alert(ssl, 2, alert);
    return -1;
}
/* localdecomp:end func_L39_004C6E08 */

/* localdecomp:start func_L39_004C70F8 */
typedef struct { void *x509; void *key; } ServerCertKeySlot;
typedef struct { s32 length; u8 *data; } ServerCertBuffer;
typedef struct { void *x509; } ServerCertChainHead;
typedef struct { char _p0[4]; void *data; } ServerCertStack;
typedef struct {
    s32 cert_type;
    void *active_key;
    char _p8[0x40 - 0x8];
    ServerCertKeySlot key_slots[1];
} ServerCertRecord;
typedef struct {
    char _p0[0x68];
    void *chain;
} ServerCertPeer;
typedef struct {
    char _p0[0x90];
    void *peer_cert;
    void *peer;
} ServerCertSession;
typedef struct {
    char _p0[0x158];
    s32 message_type;
    char _p15C[0x168 - 0x15C];
    s32 reuse_message;
} ServerCertState;
typedef struct {
    char _p0[0x3C];
    ServerCertBuffer *init_buf;
    char _p40[0x54 - 0x40];
    ServerCertState *ssl3;
    char _p58[0xB0 - 0x58];
    void *session;
    s32 verify_mode;
    char _pB8[0xE8 - 0xB8];
    s64 verify_result;
    char _pF0[0x120 - 0xF0];
    s64 cert_limit;
} ServerCertSsl;
extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_send_alert(void *, s32, s32);
extern void *sk_new(s32);
extern void *ssl_dispatch_cert_decode(s32, u8 **, u64);
extern s32 sk_push(void *, void *);
extern void *ssl_verify_peer_chain(void *, void *);
extern s32 ssl_verify_error_to_alert(s64);
extern void *ssl_cert_new(void);
extern void ssl_cert_free(void *);
extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_missing_key_parameters(void *);
extern s32 ssl_cert_type(void *, void *);
extern void ssl_dispatch_cert_retain(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_pop_free(void *, void (*)(void *));
/* ssl3_get_server_certificate: Read and verify the server chain on ssl or defer an unexpected
 * key exchange to the next step. Return 1 or the read or verification status. */
s32 ssl3_get_server_certificate(ServerCertSsl *ssl) {
    s32 complete;
    s64 received;
    s32 ret;
    ServerCertStack *chain;
    void *cert;
    u8 *next;
    u8 *cursor;
    u64 total;
    u64 chunk;
    u64 i;
    s32 alert;
    ServerCertRecord *peer;
    void *key;
    ServerCertKeySlot *slot;
    s32 off;
    ServerCertKeySlot *tab;

    ret = -1;
    cert = 0;
    chain = 0;
    chunk = 0x19000;
    received = ssl3_get_message(ssl, 0x1130, 0x1131, -1, ssl->cert_limit ? ssl->cert_limit : chunk, &complete);
    if (complete == 0) {
        return received;
    }
    /* ServerKeyExchange arrived without a certificate. Keep it for the next state. */
    if (ssl->ssl3->message_type == 0xC) {
        ssl->ssl3->reuse_message = 1;
        return 1;
    }
    if (ssl->ssl3->message_type != 0xB) {
        alert = 0xA;
        ERR_put_error(20, 0x90, 0x72, 0, 0);
        goto fail;
    }
    cursor = ssl->init_buf->data;
    chain = sk_new(0);
    if (chain == 0) {
        ERR_put_error(20, 0x90, 0x21, 0, 0);
        goto cleanup;
    }
    total = ((u64)cursor[0] << 16) | ((u64)cursor[1] << 8) | cursor[2];
    cursor += 3;
    if (total + 3 != received) {
        alert = 0x32;
        ERR_put_error(20, 0x90, 0x9F, 0, 0);
        goto fail;
    }
    for (i = 0; i < total; i += 3 + chunk) {
        chunk = ((u64)cursor[0] << 16) | ((u64)cursor[1] << 8) | cursor[2];
        cursor += 3;
        if (total < chunk + i + 3) {
            alert = 0x32;
            ERR_put_error(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        next = cursor;
        cert = ssl_dispatch_cert_decode(0, &next, chunk);
        if (cert == 0) {
            alert = 0x2A;
            ERR_put_error(20, 0x90, 0x80D, 0, 0);
            goto fail;
        }
        if (next != cursor + (s32)chunk) {
            alert = 0x32;
            ERR_put_error(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        if (sk_push(chain, cert) == 0) {
            ERR_put_error(20, 0x90, 0x21, 0, 0);
            goto cleanup;
        }
        cert = 0;
        cursor = next;
    }
    key = ssl_verify_peer_chain(ssl, chain);
    if (ssl->verify_mode != 0 && key == 0) {
        alert = ssl_verify_error_to_alert(ssl->verify_result);
        ERR_put_error(20, 0x90, 0x86, 0, 0);
        goto fail;
    }
    peer = ssl_cert_new();
    if (peer == 0) {
        goto cleanup;
    }
    if (((ServerCertSession *)ssl->session)->peer_cert != 0) {
        ssl_cert_free(((ServerCertSession *)ssl->session)->peer_cert);
    }
    ((ServerCertSession *)ssl->session)->peer_cert = peer;
    ((ServerCertPeer *)peer)->chain = chain;
    cert = ((ServerCertChainHead *)chain->data)->x509;
    chain = 0;
    key = ssl_dispatch_public_key(cert);
    if (key == 0 || ssl_missing_key_parameters(key) != 0) {
        cert = 0;
        alert = 2;
        ERR_put_error(20, 0x90, 0xEF, 0, 0);
        goto fail;
    }
    alert = ssl_cert_type(cert, key);
    if (alert < 0) {
        cert = 0;
        alert = 2;
        ERR_put_error(20, 0x90, 0xF7, 0, 0);
        goto fail;
    }
    peer->cert_type = alert;
    ssl_dispatch_cert_retain(cert);
    tab = peer->key_slots;
    off = alert * 8;
    slot = (ServerCertKeySlot *)((char *)tab + off);
    if (slot->x509 != 0) {
        ssl_dispatch_cert_free(slot->x509);
    }
    slot->x509 = cert;
    peer->active_key = (char *)peer + (off + 0x40);
    if (ssl->session != 0 && ((ServerCertSession *)ssl->session)->peer != 0) {
        ssl_dispatch_cert_free(((ServerCertSession *)ssl->session)->peer);
    }
    ssl_dispatch_cert_retain(cert);
    ret = 1;
    ((ServerCertSession *)ssl->session)->peer = cert;
    cert = 0;
    goto cleanup;
fail:
    ssl3_send_alert(ssl, 2, alert);
cleanup:
    if (cert != 0) {
        ssl_dispatch_cert_free(cert);
    }
    if (chain != 0) {
        sk_pop_free(chain, ssl_dispatch_cert_free);
    }
    return ret;
}
/* localdecomp:end func_L39_004C70F8 */

/* localdecomp:start func_L39_004C74F8 */
typedef struct KeyExchangeSessCert {
    u8 pad0[0x20];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    struct {
        void *x509;
        void *privatekey;
    } peer_pkeys[3];
} KeyExchangeSessCert;

typedef struct KeyExchangeSession {
    u8 pad0[0x90];
    KeyExchangeSessCert *sess_cert;
} KeyExchangeSession;

typedef struct KeyExchangeCipher {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} KeyExchangeCipher;

typedef struct KeyExchangeState {
    u8 pad0[0x44];
    u8 server_random[0x20];
    u8 client_random[0x20];
    u8 pad84[0x158 - 0x84];
    s32 message_type;
    KeyExchangeCipher *new_cipher;
    u8 pad160[8];
    s32 reuse_message;
} KeyExchangeState;

typedef struct KeyExchangeBuffer {
    s32 length;
    u8 *data;
} KeyExchangeBuffer;

typedef struct KeyExchangeCtx {
    u8 pad0[0x104];
    void *md5;
    void *sha1;
    void *dss1;
} KeyExchangeCtx;

typedef struct KeyExchangeSsl {
    u8 pad0[0x3C];
    KeyExchangeBuffer *init_buf;
    u8 pad40[0x54 - 0x40];
    KeyExchangeState *s3;
    u8 pad58[0xB0 - 0x58];
    void *session;
    u8 padB4[0xDC - 0xB4];
    KeyExchangeCtx *ctx;
    u8 padE0[0x120 - 0xE0];
    long max_cert_list;
    void *md_ctx;
} KeyExchangeSsl;

typedef struct KeyExchangePkey {
    s32 type;
    u8 pad4[8];
    void *rsa;
} KeyExchangePkey;

extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void rsa_free(void *);
extern void dh_free(void *);
extern void *ssl_cert_new(void);
extern void *rsa_new(void);
extern s32 rsa_set_param(void *, s32, void *, s32);
extern void *ssl_dispatch_public_key(void *);
extern void *dh_new(void);
extern s32 dh_set_param(void *, s32, void *, s32);
extern s32 ssl_key_size(s32 *);
extern s32 evp_digest_init(void *, void *);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, void *, s32 *);
extern s32 rsa_public_decrypt(s32, u8 *, u8 *, void *, s32);
extern s32 mp_memcmp(void *, void *, s32);
extern s32 EVP_VerifyFinal(void *, u8 *, s32, void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_send_alert(void *, s32, s32);

/* ssl3_get_key_exchange: Read the server key exchange for ssl and check the signed parameters
 * when present. Return 1 on success or a handshake status. */
s32 ssl3_get_key_exchange(KeyExchangeSsl *ssl) {
    u8 md_buf[40];
    u8 *param, *cursor, *end;
    s32 alert, i, j, param_len, ok, num;
    long n, alg, strength;
    KeyExchangePkey *pkey = 0;
    void *rsa = 0;
    void *dh = 0;

    n = ssl3_get_message(ssl, 0x1140, 0x1141, -1, ssl->max_cert_list ? ssl->max_cert_list : 0x19000, &ok);
    if (!ok) {
        return (s32)n;
    }
    if (ssl->s3->message_type != 0xC) {
        ssl->s3->reuse_message = 1;
        return 1;
    }

    param = cursor = ssl->init_buf->data;

    if (((KeyExchangeSession *)ssl->session)->sess_cert != 0) {
        if (((KeyExchangeSession *)ssl->session)->sess_cert->rsa_a != 0) {
            rsa_free(((KeyExchangeSession *)ssl->session)->sess_cert->rsa_a);
            ((KeyExchangeSession *)ssl->session)->sess_cert->rsa_a = 0;
        }
        if (((KeyExchangeSession *)ssl->session)->sess_cert->rsa_b != 0) {
            rsa_free(((KeyExchangeSession *)ssl->session)->sess_cert->rsa_b);
            ((KeyExchangeSession *)ssl->session)->sess_cert->rsa_b = 0;
        }
        if (((KeyExchangeSession *)ssl->session)->sess_cert->rsa_c != 0) {
            rsa_free(((KeyExchangeSession *)ssl->session)->sess_cert->rsa_c);
            ((KeyExchangeSession *)ssl->session)->sess_cert->rsa_c = 0;
        }
        if (((KeyExchangeSession *)ssl->session)->sess_cert->dh_a != 0) {
            dh_free(((KeyExchangeSession *)ssl->session)->sess_cert->dh_a);
            ((KeyExchangeSession *)ssl->session)->sess_cert->dh_a = 0;
        }
        if (((KeyExchangeSession *)ssl->session)->sess_cert->dh_b != 0) {
            dh_free(((KeyExchangeSession *)ssl->session)->sess_cert->dh_b);
            ((KeyExchangeSession *)ssl->session)->sess_cert->dh_b = 0;
        }
    } else {
        ((KeyExchangeSession *)ssl->session)->sess_cert = ssl_cert_new();
    }

    param_len = 0;
    alg = ssl->s3->new_cipher->algorithms;
    strength = ssl->s3->new_cipher->algo_strength;

    if (alg & 0x1) {
        rsa = rsa_new();
        if (rsa == 0) {
            ERR_put_error(0x14, 0x8D, 0x21, 0, 0);
            goto err;
        }
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len = i + 2;
        if (param_len > n) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x79, 0, 0);
            goto f_err;
        }
        if (!rsa_set_param(rsa, 0x10, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > n) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x78, 0, 0);
            goto f_err;
        }
        if (!rsa_set_param(rsa, 0x11, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        n -= param_len;

        if (alg & 0x20) {
            pkey = ssl_dispatch_public_key(((KeyExchangeSession *)ssl->session)->sess_cert->peer_pkeys[0].x509);
        } else {
            ERR_put_error(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (alg & 0x100000) {
            if ((s32)(strength & 0xFF00) == 0x400) {
                ((KeyExchangeSession *)ssl->session)->sess_cert->rsa_c = rsa;
            } else {
                ((KeyExchangeSession *)ssl->session)->sess_cert->rsa_b = rsa;
            }
        } else {
            ((KeyExchangeSession *)ssl->session)->sess_cert->rsa_a = rsa;
        }
        rsa = 0;
    } else if (alg & 0x10) {
        dh = dh_new();
        if (dh == 0) {
            ERR_put_error(0x14, 0x8D, 0x805, 0, 0);
            goto err;
        }
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len = i + 2;
        if (param_len > n) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x6E, 0, 0);
            goto f_err;
        }
        if (dh_set_param(dh, 1, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > n) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x6C, 0, 0);
            goto f_err;
        }
        if (dh_set_param(dh, 2, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > n) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x6D, 0, 0);
            goto f_err;
        }
        if (dh_set_param(dh, 3, cursor, i)) {
            ERR_put_error(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        n -= param_len;

        if (alg & 0x20) {
            pkey = ssl_dispatch_public_key(((KeyExchangeSession *)ssl->session)->sess_cert->peer_pkeys[0].x509);
        }
        if (alg & 0x40) {
            pkey = ssl_dispatch_public_key(((KeyExchangeSession *)ssl->session)->sess_cert->peer_pkeys[2].x509);
        }
        if (alg & 0x100000) {
            ((KeyExchangeSession *)ssl->session)->sess_cert->dh_b = dh;
        } else {
            ((KeyExchangeSession *)ssl->session)->sess_cert->dh_a = dh;
        }
        dh = 0;
    } else if (alg & 0x6) {
        alert = 0x2F;
        ERR_put_error(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }
    if (alg & 0x80) {
        alert = 0x28;
        ERR_put_error(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }

    if (pkey != 0) {
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        n -= 2;
        j = ssl_key_size((s32 *)pkey);
        if (i != n || n > j || n <= 0) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x108, 0, 0);
            goto f_err;
        }
        if (pkey->type == 6) {
            j = 0;
            end = md_buf;
            for (num = 2; num > 0; num--) {
                if (!evp_digest_init(ssl->md_ctx, num == 2 ? ssl->ctx->md5 : ssl->ctx->sha1)) {
                    alert = 0x50;
                    goto f_err;
                }
                evp_digest_update(ssl->md_ctx, ssl->s3->client_random, 0x20);
                evp_digest_update(ssl->md_ctx, ssl->s3->server_random, 0x20);
                evp_digest_update(ssl->md_ctx, param, param_len);
                evp_digest_final(ssl->md_ctx, end, &i);
                end += i;
                j += i;
            }
            i = rsa_public_decrypt(n, cursor, cursor, pkey->rsa, 1);
            if (i <= 0) {
                alert = 0x33;
                ERR_put_error(0x14, 0x8D, 0x76, 0, 0);
                goto f_err;
            }
            if (j != i || mp_memcmp(cursor, md_buf, i) != 0) {
                alert = 0x33;
                ERR_put_error(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else if (pkey->type == 0x74) {
            if (!evp_digest_init(ssl->md_ctx, ssl->ctx->dss1)) {
                ERR_put_error(0x14, 0x8D, 0x806, 0, 0);
                alert = 0x50;
                goto f_err;
            }
            evp_digest_update(ssl->md_ctx, ssl->s3->client_random, 0x20);
            evp_digest_update(ssl->md_ctx, ssl->s3->server_random, 0x20);
            evp_digest_update(ssl->md_ctx, param, param_len);
            if (EVP_VerifyFinal(ssl->md_ctx, cursor, n, pkey) <= 0) {
                alert = 0x33;
                ERR_put_error(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else {
            ERR_put_error(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
    } else {
        if (!(alg & 0x100)) {
            ERR_put_error(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (n != 0) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8D, 0x99, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    ssl3_send_alert(ssl, 2, alert);
err:
    if (dh != 0) {
        dh_free(dh);
    }
    return -1;
}
/* localdecomp:end func_L39_004C74F8 */
