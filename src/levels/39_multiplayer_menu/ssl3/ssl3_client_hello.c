#include "common.h"

/* localdecomp:start func_L39_004C6BA0 */
/* OpenSSL ssl3_client_hello (s3_clnt.c) */
typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} SESS_004C6BA0;

typedef struct {
    u8 pad0[0x64];
    u8 client_random[0x20];
} S3_004C6BA0;

typedef struct {
    s32 length;
    u8 *data;
} BUF_004C6BA0;

typedef struct {
    s32 version;
    u8 pad4[0x24];
    s32 new_session;
    u8 pad2C[0x4];
    s32 state;
    u8 pad34[0x8];
    BUF_004C6BA0 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    S3_004C6BA0 *s3;
    u8 pad58[0x58];
    SESS_004C6BA0 *session;
    u8 padB4[0x58];
    s32 client_version;
} SSL_004C6BA0;

extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 func_L39_004CB730(SSL_004C6BA0 *, s32);
extern s32 func_L39_004E5108(void);
extern s32 func_L39_004E5260(s32, s32, u8 *, s32);
extern s32 func_L39_004E5090(void);
extern void func_L39_004E4FC8(s32, u8 *, s32);
extern void func_L39_004E5168(s32);
extern void *func_L39_004C4168(SSL_004C6BA0 *);
extern s32 func_L39_004C41D0(SSL_004C6BA0 *, void *, u8 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004CA180(SSL_004C6BA0 *, s32);

/* ssl3_client_hello: Compose the client hello for ssl with its random, session ID and ciphers.
 * Return the handshake write result or -1. */
s32 func_L39_004C6BA0(SSL_004C6BA0 *ssl) {
    u8 *buf;
    u8 *cursor;
    u8 *header;
    s32 i;
    unsigned long length;
    s32 timestamp;
    S3_004C6BA0 *s3;

    buf = ssl->init_buf->data;
    if (ssl->state == 0x1110) {
        if (ssl->session == 0 || ssl->session->ssl_version != ssl->version ||
            ssl->session->not_resumable) {
            if (!func_L39_004CB730(ssl, 0)) {
                goto err;
            }
        }
        header = buf + 4;
        s3 = ssl->s3;
        cursor = s3->client_random;
        timestamp = func_L39_004E5108();
        func_L39_004E5260(timestamp, 3, cursor, 8);
        cursor[0] = cursor[4];
        cursor[1] = cursor[5];
        cursor[2] = cursor[6];
        cursor[3] = cursor[7];
        cursor += 4;
        func_L39_004E4FC8(func_L39_004E5090(), cursor, 0x1C);
        func_L39_004E5168(timestamp);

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
            func_0011D380(cursor, ssl->session->session_id, i);
            cursor += i;
        }

        i = func_L39_004C41D0(ssl, func_L39_004C4168(ssl), &cursor[2]);
        if (i == 0) {
            func_L39_004BC6C8(0x14, 0x83, 0xB5, 0, 0);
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
    return func_L39_004CA180(ssl, 0x16);
err:
    return -1;
}
/* localdecomp:end func_L39_004C6BA0 */

/* localdecomp:start func_L39_004C6E08 */
typedef struct { u8 b[32]; } RandomBytes_004C6E08;
typedef struct {
    char _p0[0x38];
    s32 (*decode_cipher)(void *);
    s32 (*encode_cipher)(void *, void *);
} SslMethod_004C6E08;
typedef struct {
    char _p0[0x44];
    s32 session_id_len;
    u8 session_id[0xAC - 0x48];
    s32 cipher;
} SslSession_004C6E08;
typedef struct {
    char _p0[0x44];
    RandomBytes_004C6E08 server_random;
    char _p64[0x15C - 0x64];
    s32 new_cipher;
} Ssl3State_004C6E08;
typedef struct { s32 length; u8 *data; } HandshakeBuffer_004C6E08;
typedef struct {
    s32 version;
    char _p4[4];
    SslMethod_004C6E08 *method;
    char _pC[0x3C - 0xC];
    HandshakeBuffer_004C6E08 *init_buf;
    char _p40[0x54 - 0x40];
    Ssl3State_004C6E08 *ssl3;
    char _p58[4];
    s32 hit;
    char _p60[0xB0 - 0x60];
    s32 session;
    char _pB4[0x100 - 0xB4];
    s64 options;
} SslConnection_004C6E08;
extern s32 func_L39_004C4198(SslConnection_004C6E08 *);
extern s32 func_L39_004CC2C8(s32, s32);
/* ssl3_get_server_hello: Read the server hello on ssl and check the version, session and cipher.
 * Return 1 on success or the read or alert status. */
s32 func_L39_004C6E08(SslConnection_004C6E08 *ssl) {
    s32 complete;
    long received;
    u8 *cursor;
    u8 *start;
    u32 len;
    u32 cipher;
    u32 alert;

    received = func_L39_004EB540(ssl, 0x1120, 0x1121, 2, 0x400, &complete);
    if (complete == 0) {
        return received;
    }
    cursor = ssl->init_buf->data;
    start = cursor;
    if (cursor[0] != (ssl->version >> 8) || cursor[1] != (ssl->version & 0xFF)) {
        func_L39_004BC6C8(20, 0x92, 0x10A, 0, 0);
        alert = 0x46;
        ssl->version = (ssl->version & 0xFF00) | cursor[1];
        goto fail;
    }
    cursor += 2;
    ssl->ssl3->server_random = *(RandomBytes_004C6E08 *)cursor;
    cursor += 0x20;
    len = *cursor++;
    if (len > 0x20) {
        alert = 0x2F;
        func_L39_004BC6C8(20, 0x92, 0x451, 0, 0);
        goto fail;
    }
    if (len != 0 && len == ((SslSession_004C6E08 *)ssl->session)->session_id_len && func_0011D2EC(cursor, ((SslSession_004C6E08 *)ssl->session)->session_id, len) == 0) {
        ssl->hit = 1;
    } else {
        ssl->hit = 0;
        if (((SslSession_004C6E08 *)ssl->session)->session_id_len != 0) {
            if (func_L39_004CB730((void *)ssl, 0) == 0) {
                alert = 0x50;
                goto fail;
            }
        }
        ((SslSession_004C6E08 *)ssl->session)->session_id_len = len;
        func_0011D380(((SslSession_004C6E08 *)ssl->session)->session_id, cursor, len);
    }
    cursor += len;
    cipher = ssl->method->decode_cipher(cursor);
    if (cipher == 0) {
        alert = 0x2F;
        func_L39_004BC6C8(20, 0x92, 0xF8, 0, 0);
        goto fail;
    }
    cursor += ssl->method->encode_cipher(0, 0);
    if (func_L39_004CC2C8(func_L39_004C4198(ssl), cipher) < 0) {
        alert = 0x2F;
        func_L39_004BC6C8(20, 0x92, 0x105, 0, 0);
        goto fail;
    }
    if (ssl->hit != 0 && ((SslSession_004C6E08 *)ssl->session)->cipher != cipher && (ssl->options & 8) == 0) {
        alert = 0x2F;
        func_L39_004BC6C8(20, 0x92, 0xC5, 0, 0);
        goto fail;
    }
    ssl->ssl3->new_cipher = cipher;
    cipher = *cursor++;
    if (cipher != 0) {
        alert = 0x2F;
        func_L39_004BC6C8(20, 0x92, 0x101, 0, 0);
        goto fail;
    }
    if (cursor != start + (s32)received) {
        func_L39_004BC6C8(20, 0x92, 0x73, 0, 0);
        return -1;
    }
    return 1;
fail:
    func_L39_004C9F50(ssl, 2, alert);
    return -1;
}
/* localdecomp:end func_L39_004C6E08 */

/* localdecomp:start func_L39_004C70F8 */
typedef struct { void *x509; void *key; } CertKeyPair_004C70F8;
typedef struct { s32 length; u8 *data; } HandshakeBuffer_004C70F8;
typedef struct { void *x509; } ChainHead_004C70F8;
typedef struct { char _p0[4]; void *data; } CertStack_004C70F8;
typedef struct {
    s32 cert_type;
    void *active_key;
    char _p8[0x40 - 0x8];
    CertKeyPair_004C70F8 key_slots[1];
} PeerCert_004C70F8;
typedef struct {
    char _p0[0x68];
    void *chain;
} PeerChain_004C70F8;
typedef struct {
    char _p0[0x90];
    void *peer_cert;
    void *peer;
} SslSession_004C70F8;
typedef struct {
    char _p0[0x158];
    s32 message_type;
    char _p15C[0x168 - 0x15C];
    s32 reuse_message;
} Ssl3State_004C70F8;
typedef struct {
    char _p0[0x3C];
    HandshakeBuffer_004C70F8 *init_buf;
    char _p40[0x54 - 0x40];
    Ssl3State_004C70F8 *ssl3;
    char _p58[0xB0 - 0x58];
    void *session;
    s32 verify_mode;
    char _pB8[0xE8 - 0xB8];
    s64 verify_result;
    char _pF0[0x120 - 0xF0];
    s64 cert_limit;
} SslConnection_004C70F8;
extern long func_L39_004EB540(void *, s32, s32, s32, long, s32 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004C9F50(void *, s32, s32);
extern void *func_L39_004CC228(s32);
extern void *func_L39_004BBC78(s32, u8 **, u64);
extern s32 func_L39_004CC3E0(void *, void *);
extern void *func_L39_004C35D8(void *, void *);
extern s32 func_L39_004EB840(s64);
extern void *func_L39_004C3428(void);
extern void func_L39_004C3498(void *);
extern void *func_L39_004BBDE0(void *);
extern s32 func_L39_004CC018(void *);
extern s32 func_L39_004EB798(void *, void *);
extern void func_L39_004BBCC0(void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004CC510(void *, void (*)(void *));
/* ssl3_get_server_certificate: Read and verify the server chain on ssl or defer an unexpected
 * key exchange to the next step. Return 1 or the read or verification status. */
s32 func_L39_004C70F8(SslConnection_004C70F8 *ssl) {
    s32 complete;
    s64 received;
    s32 ret;
    CertStack_004C70F8 *chain;
    void *cert;
    u8 *next;
    u8 *cursor;
    u64 total;
    u64 chunk;
    u64 i;
    s32 alert;
    PeerCert_004C70F8 *peer;
    void *key;
    CertKeyPair_004C70F8 *slot;
    s32 off;
    CertKeyPair_004C70F8 *tab;

    ret = -1;
    cert = 0;
    chain = 0;
    chunk = 0x19000;
    received = func_L39_004EB540(ssl, 0x1130, 0x1131, -1, ssl->cert_limit ? ssl->cert_limit : chunk, &complete);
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
        func_L39_004BC6C8(20, 0x90, 0x72, 0, 0);
        goto fail;
    }
    cursor = ssl->init_buf->data;
    chain = func_L39_004CC228(0);
    if (chain == 0) {
        func_L39_004BC6C8(20, 0x90, 0x21, 0, 0);
        goto cleanup;
    }
    total = ((u64)cursor[0] << 16) | ((u64)cursor[1] << 8) | cursor[2];
    cursor += 3;
    if (total + 3 != received) {
        alert = 0x32;
        func_L39_004BC6C8(20, 0x90, 0x9F, 0, 0);
        goto fail;
    }
    for (i = 0; i < total; i += 3 + chunk) {
        chunk = ((u64)cursor[0] << 16) | ((u64)cursor[1] << 8) | cursor[2];
        cursor += 3;
        if (total < chunk + i + 3) {
            alert = 0x32;
            func_L39_004BC6C8(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        next = cursor;
        cert = func_L39_004BBC78(0, &next, chunk);
        if (cert == 0) {
            alert = 0x2A;
            func_L39_004BC6C8(20, 0x90, 0x80D, 0, 0);
            goto fail;
        }
        if (next != cursor + (s32)chunk) {
            alert = 0x32;
            func_L39_004BC6C8(20, 0x90, 0x87, 0, 0);
            goto fail;
        }
        if (func_L39_004CC3E0(chain, cert) == 0) {
            func_L39_004BC6C8(20, 0x90, 0x21, 0, 0);
            goto cleanup;
        }
        cert = 0;
        cursor = next;
    }
    key = func_L39_004C35D8(ssl, chain);
    if (ssl->verify_mode != 0 && key == 0) {
        alert = func_L39_004EB840(ssl->verify_result);
        func_L39_004BC6C8(20, 0x90, 0x86, 0, 0);
        goto fail;
    }
    peer = func_L39_004C3428();
    if (peer == 0) {
        goto cleanup;
    }
    if (((SslSession_004C70F8 *)ssl->session)->peer_cert != 0) {
        func_L39_004C3498(((SslSession_004C70F8 *)ssl->session)->peer_cert);
    }
    ((SslSession_004C70F8 *)ssl->session)->peer_cert = peer;
    ((PeerChain_004C70F8 *)peer)->chain = chain;
    cert = ((ChainHead_004C70F8 *)chain->data)->x509;
    chain = 0;
    key = func_L39_004BBDE0(cert);
    if (key == 0 || func_L39_004CC018(key) != 0) {
        cert = 0;
        alert = 2;
        func_L39_004BC6C8(20, 0x90, 0xEF, 0, 0);
        goto fail;
    }
    alert = func_L39_004EB798(cert, key);
    if (alert < 0) {
        cert = 0;
        alert = 2;
        func_L39_004BC6C8(20, 0x90, 0xF7, 0, 0);
        goto fail;
    }
    peer->cert_type = alert;
    func_L39_004BBCC0(cert);
    tab = peer->key_slots;
    off = alert * 8;
    slot = (CertKeyPair_004C70F8 *)((char *)tab + off);
    if (slot->x509 != 0) {
        func_L39_004BBBA0(slot->x509);
    }
    slot->x509 = cert;
    peer->active_key = (char *)peer + (off + 0x40);
    if (ssl->session != 0 && ((SslSession_004C70F8 *)ssl->session)->peer != 0) {
        func_L39_004BBBA0(((SslSession_004C70F8 *)ssl->session)->peer);
    }
    func_L39_004BBCC0(cert);
    ret = 1;
    ((SslSession_004C70F8 *)ssl->session)->peer = cert;
    cert = 0;
    goto cleanup;
fail:
    func_L39_004C9F50(ssl, 2, alert);
cleanup:
    if (cert != 0) {
        func_L39_004BBBA0(cert);
    }
    if (chain != 0) {
        func_L39_004CC510(chain, func_L39_004BBBA0);
    }
    return ret;
}
/* localdecomp:end func_L39_004C70F8 */

/* localdecomp:start func_L39_004C74F8 */
typedef struct SC_004C74F8 {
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
} SC_004C74F8;

typedef struct SESS_004C74F8 {
    u8 pad0[0x90];
    SC_004C74F8 *sess_cert;
} SESS_004C74F8;

typedef struct CIPH_004C74F8 {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} CIPH_004C74F8;

typedef struct Ssl3GetKeyExchangeView_004C74F8 {
    u8 pad0[0x44];
    u8 server_random[0x20];
    u8 client_random[0x20];
    u8 pad84[0x158 - 0x84];
    s32 message_type;
    CIPH_004C74F8 *new_cipher;
    u8 pad160[8];
    s32 reuse_message;
} Ssl3GetKeyExchangeView_004C74F8;

typedef struct BUF_004C74F8 {
    s32 length;
    u8 *data;
} BUF_004C74F8;

typedef struct CTX_004C74F8 {
    u8 pad0[0x104];
    void *md5;
    void *sha1;
    void *dss1;
} CTX_004C74F8;

typedef struct SSL_004C74F8 {
    u8 pad0[0x3C];
    BUF_004C74F8 *init_buf;
    u8 pad40[0x54 - 0x40];
    Ssl3GetKeyExchangeView_004C74F8 *s3;
    u8 pad58[0xB0 - 0x58];
    void *session;
    u8 padB4[0xDC - 0xB4];
    CTX_004C74F8 *ctx;
    u8 padE0[0x120 - 0xE0];
    long max_cert_list;
    void *md_ctx;
} SSL_004C74F8;

typedef struct PKEY_004C74F8 {
    s32 type;
    u8 pad4[8];
    void *rsa;
} PKEY_004C74F8;

extern long func_L39_004EB540(void *, s32, s32, s32, long, s32 *);
extern void func_L39_004EA410(void *);
extern void func_L39_004DD250(void *);
extern void *func_L39_004C3428(void);
extern void *func_L39_004EA4A8(void);
extern s32 func_L39_004EA570(void *, s32, void *, s32);
extern void *func_L39_004BBDE0(void *);
extern void *func_L39_004DD210(void);
extern s32 func_L39_004DD340(void *, s32, void *, s32);
extern s32 func_L39_004CBF70(s32 *);
extern s32 func_L39_004DD690(void *, void *);
extern void func_L39_004DD778(void *, void *, s32);
extern void func_L39_004DD7A8(void *, void *, s32 *);
extern s32 func_L39_004EA9D0(s32, u8 *, u8 *, void *, s32);
extern s32 func_0011D2EC(void *, void *, s32);
extern s32 func_L39_004E1478(void *, u8 *, s32, void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004C9F50(void *, s32, s32);

/* ssl3_get_key_exchange: Read the server key exchange for ssl and check the signed parameters
 * when present. Return 1 on success or a handshake status. */
s32 func_L39_004C74F8(SSL_004C74F8 *ssl) {
    u8 md_buf[40];
    u8 *param, *cursor, *end;
    s32 alert, i, j, param_len, ok, num;
    long n, alg, strength;
    PKEY_004C74F8 *pkey = 0;
    void *rsa = 0;
    void *dh = 0;

    n = func_L39_004EB540(ssl, 0x1140, 0x1141, -1, ssl->max_cert_list ? ssl->max_cert_list : 0x19000, &ok);
    if (!ok) {
        return (s32)n;
    }
    if (ssl->s3->message_type != 0xC) {
        ssl->s3->reuse_message = 1;
        return 1;
    }

    param = cursor = ssl->init_buf->data;

    if (((SESS_004C74F8 *)ssl->session)->sess_cert != 0) {
        if (((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_a != 0) {
            func_L39_004EA410(((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_a);
            ((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_a = 0;
        }
        if (((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_b != 0) {
            func_L39_004EA410(((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_b);
            ((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_b = 0;
        }
        if (((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_c != 0) {
            func_L39_004EA410(((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_c);
            ((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_c = 0;
        }
        if (((SESS_004C74F8 *)ssl->session)->sess_cert->dh_a != 0) {
            func_L39_004DD250(((SESS_004C74F8 *)ssl->session)->sess_cert->dh_a);
            ((SESS_004C74F8 *)ssl->session)->sess_cert->dh_a = 0;
        }
        if (((SESS_004C74F8 *)ssl->session)->sess_cert->dh_b != 0) {
            func_L39_004DD250(((SESS_004C74F8 *)ssl->session)->sess_cert->dh_b);
            ((SESS_004C74F8 *)ssl->session)->sess_cert->dh_b = 0;
        }
    } else {
        ((SESS_004C74F8 *)ssl->session)->sess_cert = func_L39_004C3428();
    }

    param_len = 0;
    alg = ssl->s3->new_cipher->algorithms;
    strength = ssl->s3->new_cipher->algo_strength;

    if (alg & 0x1) {
        rsa = func_L39_004EA4A8();
        if (rsa == 0) {
            func_L39_004BC6C8(0x14, 0x8D, 0x21, 0, 0);
            goto err;
        }
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len = i + 2;
        if (param_len > n) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x79, 0, 0);
            goto f_err;
        }
        if (!func_L39_004EA570(rsa, 0x10, cursor, i)) {
            func_L39_004BC6C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > n) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x78, 0, 0);
            goto f_err;
        }
        if (!func_L39_004EA570(rsa, 0x11, cursor, i)) {
            func_L39_004BC6C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        n -= param_len;

        if (alg & 0x20) {
            pkey = func_L39_004BBDE0(((SESS_004C74F8 *)ssl->session)->sess_cert->peer_pkeys[0].x509);
        } else {
            func_L39_004BC6C8(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (alg & 0x100000) {
            if ((s32)(strength & 0xFF00) == 0x400) {
                ((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_c = rsa;
            } else {
                ((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_b = rsa;
            }
        } else {
            ((SESS_004C74F8 *)ssl->session)->sess_cert->rsa_a = rsa;
        }
        rsa = 0;
    } else if (alg & 0x10) {
        dh = func_L39_004DD210();
        if (dh == 0) {
            func_L39_004BC6C8(0x14, 0x8D, 0x805, 0, 0);
            goto err;
        }
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len = i + 2;
        if (param_len > n) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x6E, 0, 0);
            goto f_err;
        }
        if (func_L39_004DD340(dh, 1, cursor, i)) {
            func_L39_004BC6C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > n) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x6C, 0, 0);
            goto f_err;
        }
        if (func_L39_004DD340(dh, 2, cursor, i)) {
            func_L39_004BC6C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        param_len += i + 2;
        if (param_len > n) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x6D, 0, 0);
            goto f_err;
        }
        if (func_L39_004DD340(dh, 3, cursor, i)) {
            func_L39_004BC6C8(0x14, 0x8D, 0x803, 0, 0);
            goto err;
        }
        cursor += i;
        n -= param_len;

        if (alg & 0x20) {
            pkey = func_L39_004BBDE0(((SESS_004C74F8 *)ssl->session)->sess_cert->peer_pkeys[0].x509);
        }
        if (alg & 0x40) {
            pkey = func_L39_004BBDE0(((SESS_004C74F8 *)ssl->session)->sess_cert->peer_pkeys[2].x509);
        }
        if (alg & 0x100000) {
            ((SESS_004C74F8 *)ssl->session)->sess_cert->dh_b = dh;
        } else {
            ((SESS_004C74F8 *)ssl->session)->sess_cert->dh_a = dh;
        }
        dh = 0;
    } else if (alg & 0x6) {
        alert = 0x2F;
        func_L39_004BC6C8(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }
    if (alg & 0x80) {
        alert = 0x28;
        func_L39_004BC6C8(0x14, 0x8D, 0xEB, 0, 0);
        goto f_err;
    }

    if (pkey != 0) {
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        n -= 2;
        j = func_L39_004CBF70((s32 *)pkey);
        if (i != n || n > j || n <= 0) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x108, 0, 0);
            goto f_err;
        }
        if (pkey->type == 6) {
            j = 0;
            end = md_buf;
            for (num = 2; num > 0; num--) {
                if (!func_L39_004DD690(ssl->md_ctx, num == 2 ? ssl->ctx->md5 : ssl->ctx->sha1)) {
                    alert = 0x50;
                    goto f_err;
                }
                func_L39_004DD778(ssl->md_ctx, ssl->s3->client_random, 0x20);
                func_L39_004DD778(ssl->md_ctx, ssl->s3->server_random, 0x20);
                func_L39_004DD778(ssl->md_ctx, param, param_len);
                func_L39_004DD7A8(ssl->md_ctx, end, &i);
                end += i;
                j += i;
            }
            i = func_L39_004EA9D0(n, cursor, cursor, pkey->rsa, 1);
            if (i <= 0) {
                alert = 0x33;
                func_L39_004BC6C8(0x14, 0x8D, 0x76, 0, 0);
                goto f_err;
            }
            if (j != i || func_0011D2EC(cursor, md_buf, i) != 0) {
                alert = 0x33;
                func_L39_004BC6C8(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else if (pkey->type == 0x74) {
            if (!func_L39_004DD690(ssl->md_ctx, ssl->ctx->dss1)) {
                func_L39_004BC6C8(0x14, 0x8D, 0x806, 0, 0);
                alert = 0x50;
                goto f_err;
            }
            func_L39_004DD778(ssl->md_ctx, ssl->s3->client_random, 0x20);
            func_L39_004DD778(ssl->md_ctx, ssl->s3->server_random, 0x20);
            func_L39_004DD778(ssl->md_ctx, param, param_len);
            if (func_L39_004E1478(ssl->md_ctx, cursor, n, pkey) <= 0) {
                alert = 0x33;
                func_L39_004BC6C8(0x14, 0x8D, 0x7B, 0, 0);
                goto f_err;
            }
        } else {
            func_L39_004BC6C8(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
    } else {
        if (!(alg & 0x100)) {
            func_L39_004BC6C8(0x14, 0x8D, 0x9D, 0, 0);
            goto err;
        }
        if (n != 0) {
            alert = 0x32;
            func_L39_004BC6C8(0x14, 0x8D, 0x99, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    func_L39_004C9F50(ssl, 2, alert);
err:
    if (dh != 0) {
        func_L39_004DD250(dh);
    }
    return -1;
}
/* localdecomp:end func_L39_004C74F8 */
