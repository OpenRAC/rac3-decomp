#include "common.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004C0E50 */
typedef struct Ssl2ClientFinishedView_004C0E50 {
    s32 length;
    u8 *data;
} Ssl2ClientFinishedView_004C0E50;
typedef struct Ssl2ClientFinishedView2_004C0E50 {
    u8 _00[0x90];
    s32 conn_id_length;
    u8 conn_id[16];
} Ssl2ClientFinishedView2_004C0E50;
typedef struct Ssl2ClientFinishedView3_004C0E50 {
    u8 _00[0x30];
    s32 state;
    u8 _34[0x3C - 0x34];
    Ssl2ClientFinishedView_004C0E50 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _48[0x50 - 0x48];
    Ssl2ClientFinishedView2_004C0E50 *s2;
} Ssl2ClientFinishedView3_004C0E50;
extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 func_L39_004C6020(Ssl2ClientFinishedView3_004C0E50 *);

/* ssl2_client_finished: Send the SSLv2 connection ID in the finished message for ssl and return
 * the write status. */
s32 func_L39_004C0E50(Ssl2ClientFinishedView3_004C0E50 *ssl) {
    u8 *cursor;

    if (ssl->state == 0x1040) {
        cursor = ssl->init_buf->data;
        *(cursor++) = 3;
        func_0011D380(cursor, ssl->s2->conn_id, (unsigned int)ssl->s2->conn_id_length);

        ssl->state = 0x1041;
        ssl->init_num = ssl->s2->conn_id_length + 1;
        ssl->init_off = 0;
    }
    return func_L39_004C6020(ssl);
}
/* localdecomp:end func_L39_004C0E50 */

/* localdecomp:start func_L39_004C0EC8 */
typedef struct PK_004C0EC8 {
    void *x509;
    void *pkey;
} PK_004C0EC8;
typedef struct CR_004C0EC8 {
    s32 pad0;
    u8 *key;
} CR_004C0EC8;
typedef struct SS_004C0EC8 {
    u8 pad0[0x90];
    CR_004C0EC8 *sess_cert;
} SS_004C0EC8;
typedef struct Ssl2SendClientCertificateView_004C0EC8 {
    u8 pad0[0xA4];
    s32 key_len;
    u8 key[1];
} Ssl2SendClientCertificateView_004C0EC8;
typedef struct XC_004C0EC8 {
    u8 pad0[0x80];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
    u8 pad88[0xDC - 0x88];
    s32 (*client_cert_cb)(void *, void **, void **);
    u8 pade0[0x100 - 0xE0];
    void *md;
} XC_004C0EC8;
typedef struct Ssl2SendClientCertificateView2_004C0EC8 {
    s32 pad0;
    u8 *data;
} Ssl2SendClientCertificateView2_004C0EC8;
typedef struct Ssl2SendClientCertificateView3_004C0EC8 {
    u8 pad0[0x18];
    s32 rwstate;
    u8 pad1C[0x30 - 0x1C];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Ssl2SendClientCertificateView2_004C0EC8 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Ssl2SendClientCertificateView_004C0EC8 *s2;
    u8 pad54[0x84 - 0x54];
    CR_004C0EC8 *cert;
    u8 pad88[0xB0 - 0x88];
    SS_004C0EC8 *session;
    u8 padB4[0xC4 - 0xB4];
    void (*msg_cb)(void *, s32, s32, void *);
    void *msg_arg;
    u8 padCC[0xDC - 0xCC];
    XC_004C0EC8 *ctx;
    u8 padE0[0x128 - 0xE0];
    void *sign_ctx;
} Ssl2SendClientCertificateView3_004C0EC8;

struct Ssl2GetServerVerifyView3_004C1318;
extern s32 func_L39_004C52B0(struct Ssl2GetServerVerifyView3_004C1318 *, u8 *, s32);
extern s32 func_L39_004C5F70(struct Ssl2GetServerVerifyView3_004C1318 *, s32, s32);
extern void func_L39_004C6100(struct Ssl2GetServerVerifyView3_004C1318 *, s32);
extern s32 func_L39_004C4F48(Ssl2SendClientCertificateView3_004C0EC8 *, void *);
extern s32 func_L39_004C5000(Ssl2SendClientCertificateView3_004C0EC8 *, void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BC420(void *);
extern s32 func_L39_004DD690(void *, void *);
extern void func_L39_004DD778(void *, void *, s32);
extern s32 func_L39_004BBC30(void *, u8 **);
extern s32 func_L39_004E1320(void *, u8 *, u32 *, void *);

/* ssl2_send_client_certificate: Handle the certificate challenge on ssl. Send the client
 * credentials or a no-certificate response and return the I/O status. */
s32 func_L39_004C0EC8(Ssl2SendClientCertificateView3_004C0EC8 *ssl) {
    u8 *buf = ssl->init_buf->data;
    u8 *cert_ch = buf + 2;
    s32 cert_ch_len = 0;
    s32 result;
    s32 no_cert = 0;
    void (*cb)(void *, s32, s32, void *) = 0;
    void *cb_arg = 0;
    u8 *cursor;
    u8 *cert_cursor;
    u32 length;
    void *x509;
    void *pkey;

    if (ssl->state == 0x1050) {
        result = func_L39_004C52B0((struct Ssl2GetServerVerifyView3_004C1318 *)ssl, buf + ssl->init_num, 0x21 - ssl->init_num);
        if (result < 0x11 - ssl->init_num) {
            return func_L39_004C5F70((struct Ssl2GetServerVerifyView3_004C1318 *)ssl, 0x64, result);
        }
        if (buf[1] != 1) {
            func_L39_004C6100((struct Ssl2GetServerVerifyView3_004C1318 *)ssl, 6);
            func_L39_004BC6C8(0x14, 0x64, 0x66, 0, 0);
            return -1;
        }
        cert_ch_len = result - 1;
        if (ssl->cert == 0 || ((PK_004C0EC8 *)ssl->cert->key)->x509 == 0 || ((PK_004C0EC8 *)ssl->cert->key)->pkey == 0) {
            ssl->state = 0x1090;
        } else {
            ssl->state = 0x1052;
        }
    }

    if (ssl->state == 0x1090) {
        result = 0;
        x509 = 0;
        pkey = 0;
        if (ssl->ctx->client_cert_cb != 0) {
            result = ssl->ctx->client_cert_cb(ssl, &x509, &pkey);
        }
        if (result < 0) {
            ssl->rwstate = 4;
            return -1;
        }
        ssl->rwstate = 1;
        if (result == 1 && pkey != 0 && x509 != 0) {
            ssl->state = 0x1052;
            if (!func_L39_004C4F48(ssl, x509) || !func_L39_004C5000(ssl, pkey)) {
                result = 0;
            }
            func_L39_004BBBA0(x509);
            func_L39_004BC420(pkey);
        } else if (result == 1) {
            if (x509 != 0) {
                func_L39_004BBBA0(x509);
            }
            if (pkey != 0) {
                func_L39_004BC420(pkey);
            }
            func_L39_004BC6C8(0x14, 0x64, 0x6A, 0, 0);
            result = 0;
        }
        if (result == 0) {
            cursor = buf;
            ssl->state = 0x1051;
            *(cursor++) = 0;
            cursor[0] = 0;
            cursor[1] = 2;
            cursor += 2;
            ssl->init_num = 3;
            ssl->init_off = 0;
            no_cert = 1;
        }
    }

    if (ssl->state == 0x1051) {
        result = func_L39_004C6020((Ssl2ClientFinishedView3_004C0E50 *)ssl);
        if (no_cert == 1) {
            if (ssl->msg_cb != 0) {
                cb = ssl->msg_cb;
                cb_arg = ssl->msg_arg;
            } else if (ssl->ctx->cb != 0) {
                cb = ssl->ctx->cb;
                cb_arg = ssl->ctx->arg;
            }
            if (cb != 0) {
                cb(ssl, 0x4008, 2, cb_arg);
            }
        }
        return result;
    }

    if (ssl->state == 0x1052) {
        if (func_L39_004DD690(ssl->sign_ctx, ssl->ctx->md) == 0) {
            return -1;
        }
        func_L39_004DD778(ssl->sign_ctx, ssl->s2->key, ssl->s2->key_len);
        func_L39_004DD778(ssl->sign_ctx, cert_ch, cert_ch_len);
        cursor = buf;
        length = func_L39_004BBC30(((PK_004C0EC8 *)ssl->session->sess_cert->key)->x509, &cursor);
        func_L39_004DD778(ssl->sign_ctx, buf, length);
        cursor = buf;
        cert_cursor = cursor + 6;
        *(cursor++) = 8;
        *(cursor++) = 1;
        length = func_L39_004BBC30(((PK_004C0EC8 *)ssl->cert->key)->x509, &cert_cursor);
        cursor[0] = (length >> 8) & 0xff;
        cursor[1] = length & 0xff;
        cursor += 2;
        if (func_L39_004E1320(ssl->sign_ctx, cert_cursor, &length, ((PK_004C0EC8 *)ssl->cert->key)->pkey) <= 0) {
            goto fail;
        }
        cursor[0] = (length >> 8) & 0xff;
        cursor[1] = length & 0xff;
        cursor += 2;
        cert_cursor += length;
        ssl->init_num = cert_cursor - buf;
        ssl->init_off = 0;
        ssl->state = 0x1053;
    }
    return func_L39_004C6020((Ssl2ClientFinishedView3_004C0E50 *)ssl);
fail:
    return -1;
}
/* localdecomp:end func_L39_004C0EC8 */

/* localdecomp:start func_L39_004C1318 */
typedef struct Ssl2GetServerVerifyView_004C1318 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} Ssl2GetServerVerifyView_004C1318;

typedef struct Ssl2GetServerVerifyView2_004C1318 {
    s32 pad0;
    u8 *buf;
} Ssl2GetServerVerifyView2_004C1318;

typedef struct Ssl2GetServerVerifyView3_004C1318 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Ssl2GetServerVerifyView2_004C1318 *init_buf;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    Ssl2GetServerVerifyView_004C1318 *challenge;
} Ssl2GetServerVerifyView3_004C1318;

extern s32 func_L39_004C52B0(Ssl2GetServerVerifyView3_004C1318 *, u8 *, s32);
extern s32 func_L39_004C5F70(Ssl2GetServerVerifyView3_004C1318 *, s32, s32);
extern void func_L39_004C6100(Ssl2GetServerVerifyView3_004C1318 *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_11D2EC(void *, void *, s32);

/* ssl2_get_server_verify: Compare the server response on ssl with the original challenge. Return
 * 1 on success or the read or verification error. */
s32 func_L39_004C1318(Ssl2GetServerVerifyView3_004C1318 *ssl) {
    u8 *buf = ssl->init_buf->buf;
    s32 n;

    if (ssl->state == 0x1060) {
        n = func_L39_004C52B0(ssl, buf + ssl->pos, 1 - ssl->pos);
        if (n < 1 - ssl->pos) {
            return func_L39_004C5F70(ssl, 0x6E, n);
        }
        ssl->pos = 0;
        ssl->state = 0x1061;
        if (buf[0] != 5) {
            if (buf[0] != 0) {
                func_L39_004C6100(ssl, 0);
                func_L39_004BC6C8(0x14, 0x6E, 0xD4, 0, 0);
            } else {
                func_L39_004BC6C8(0x14, 0x6E, 0xC8, 0, 0);
            }
            return -1;
        }
    }
    n = func_L39_004C52B0(ssl, buf + ssl->pos, ssl->challenge->len - ssl->pos);
    if (n < ssl->challenge->len - ssl->pos) {
        return func_L39_004C5F70(ssl, 0x6E, n);
    }
    if (func_11D2EC(buf, ssl->challenge->data, ssl->challenge->len)) {
        func_L39_004C6100(ssl, 0);
        func_L39_004BC6C8(0x14, 0x6E, 0x88, 0, 0);
        return -1;
    }
    return 1;
}
/* localdecomp:end func_L39_004C1318 */

/* localdecomp:start func_L39_004C1478 */
typedef struct SessionId_004C1478 {
    u8 bytes[16];
} SessionId_004C1478;

typedef struct SslSession_004C1478 {
    u8 pad0[0x44];
    s32 len;
    SessionId_004C1478 data;
} SslSession_004C1478;

typedef struct HandshakeBuffer_004C1478 {
    s32 pad0;
    u8 *buf;
} HandshakeBuffer_004C1478;

struct SslConnection_004C1478;
typedef void (*CB_004C1478)(struct SslConnection_004C1478 *, s32, s32);

typedef struct SslContext_004C1478 {
    u8 pad0[0x7C];
    CB_004C1478 cb;
} SslContext_004C1478;

typedef struct SslConnection_004C1478 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    HandshakeBuffer_004C1478 *init_buf;
    s32 pos;
    u8 pad44[0x5C - 0x44];
    s32 resumed;
    u8 pad60[0xB0 - 0x60];
    s32 session;
    u8 padB4[0xC0 - 0xB4];
    CB_004C1478 cb;
    u8 padC4[0xDC - 0xC4];
    SslContext_004C1478 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} SslConnection_004C1478;

/* ssl2_get_server_finished: Accept a certificate request or check the finished session ID for
 * ssl. Return 1 on success or a read or handshake error. */
s32 func_L39_004C1478(SslConnection_004C1478 *ssl) {
    u8 *buf = ssl->init_buf->buf;
    s32 received;
    CB_004C1478 callback;

    if (ssl->state == 0x1070) {
        received = func_L39_004C52B0((Ssl2GetServerVerifyView3_004C1318 *)ssl, buf + ssl->pos, 1 - ssl->pos);
        if (received < 1 - ssl->pos) {
            return func_L39_004C5F70((Ssl2GetServerVerifyView3_004C1318 *)ssl, 0x6C, received);
        }
        ssl->pos = received;
        if (buf[0] == 7) {
            ssl->state = 0x1091;
            if (ssl->cb != 0) {
                callback = ssl->cb;
            } else {
                callback = ssl->ctx->cb;
            }
            if (callback) {
                callback(ssl, 0x1001, 1);
            }
            ssl->state = 0x1050;
            return 1;
        }
        if (buf[0] != 6) {
            if (buf[0] != 0) {
                func_L39_004C6100((Ssl2GetServerVerifyView3_004C1318 *)ssl, 0);
                func_L39_004BC6C8(0x14, 0x6C, 0xD4, 0, 0);
            } else {
                func_L39_004BC6C8(0x14, 0x6C, 0xC8, 0, 0);
            }
            return -1;
        }
        ssl->pos = 0;
        ssl->state = 3;
    }
    received = func_L39_004C52B0((Ssl2GetServerVerifyView3_004C1318 *)ssl, buf + ssl->pos, 16 - ssl->pos);
    if (received < 16 - ssl->pos) {
        return func_L39_004C5F70((Ssl2GetServerVerifyView3_004C1318 *)ssl, 0x6C, received);
    }
    if (ssl->resumed != 0) {
        if (!(ssl->flags & 1)) {
            if (func_11D2EC(buf, &((SslSession_004C1478 *)ssl->session)->data, ((SslSession_004C1478 *)ssl->session)->len)) {
                func_L39_004C6100((Ssl2GetServerVerifyView3_004C1318 *)ssl, 0);
                func_L39_004BC6C8(0x14, 0x6C, 0xE7, 0, 0);
                return -1;
            }
        }
    } else {
        ((SslSession_004C1478 *)ssl->session)->len = 16;
        ((SslSession_004C1478 *)ssl->session)->data = *(SessionId_004C1478 *)buf;
    }
    return 1;
}
/* localdecomp:end func_L39_004C1478 */

/* localdecomp:start func_L39_004C1660 */
typedef struct PK_004C1660 {
    void *x509;
    void *pkey;
} PK_004C1660;
typedef struct SC_004C1660 {
    u8 pad0[4];
    PK_004C1660 *peer_key;
    u8 pad8[0x40 - 0x8];
    PK_004C1660 peer_pkeys[1];
} SC_004C1660;
typedef struct SESS_004C1660 {
    u8 pad0[0x90];
    void *sess_cert;
} SESS_004C1660;
typedef struct CTX_004C1660 {
    u8 pad0[0x80];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
} CTX_004C1660;
typedef struct PKEY_004C1660 {
    s32 type;
} PKEY_004C1660;
typedef struct Ssl2VerifyServerCertificateView_004C1660 {
    u8 pad0[0xB0];
    SESS_004C1660 *session;
    s32 verify_mode;
    u8 padB8[0xC4 - 0xB8];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
    u8 padCC[0xDC - 0xCC];
    CTX_004C1660 *ctx;
} Ssl2VerifyServerCertificateView_004C1660;

extern void *func_L39_004BBC78(void *, u8 **, long);
extern void *func_L39_004CC228(void *);
extern s32 func_L39_004CC3E0(void *, void *);
extern s32 func_L39_004C35D8(Ssl2VerifyServerCertificateView_004C1660 *, void *);
extern SC_004C1660 *func_L39_004C3428(void);
extern void func_L39_004C3498(void *);
extern PKEY_004C1660 *func_L39_004BBDE0(void *);
extern s32 func_L39_004C35C8(SC_004C1660 *, s32);
extern void func_L39_004CC538(void *);
extern void func_L39_004BBBA0(void *);

/* ssl2_verify_server_certificate: Decode len bytes at data and check the peer certificate for
 * ssl. Return positive on success or a failure status. */
s32 func_L39_004C1660(Ssl2VerifyServerCertificateView_004C1660 *ssl, s32 cert_type, s32 len, u8 *data) {
    void (*cb)(void *, s32, s32, void *) = 0;
    void *cb_arg = 0;
    void *chain = 0;
    void *x509 = 0;
    PKEY_004C1660 *pkey;
    SC_004C1660 *sc;
    s32 ret = 0;
    s32 i;

    if (ssl->cb != 0) {
        cb = ssl->cb;
        cb_arg = ssl->arg;
    } else if (ssl->ctx->cb != 0) {
        cb = ssl->ctx->cb;
        cb_arg = ssl->ctx->arg;
    }

    x509 = func_L39_004BBC78(0, &data, len);
    if (x509 == 0) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        func_L39_004BC6C8(0x14, 0x7E, 0x80B, 0, 0);
        goto err;
    }

    chain = func_L39_004CC228(0);
    if (chain == 0 || !func_L39_004CC3E0(chain, x509)) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        func_L39_004BC6C8(0x14, 0x7E, 0x21, 0, 0);
        goto err;
    }

    i = func_L39_004C35D8(ssl, chain);
    if (ssl->verify_mode != 0 && i == 0) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        func_L39_004BC6C8(0x14, 0x7E, 0x86, 0, 0);
        goto err;
    }

    sc = func_L39_004C3428();
    if (sc == 0) {
        ret = -1;
        goto err;
    }
    if (ssl->session->sess_cert != 0) {
        func_L39_004C3498(ssl->session->sess_cert);
    }
    ssl->session->sess_cert = sc;

    sc->peer_pkeys[0].x509 = x509;
    sc->peer_key = &sc->peer_pkeys[0];

    pkey = func_L39_004BBDE0(x509);
    x509 = 0;
    if (pkey == 0) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        func_L39_004BC6C8(0x14, 0x7E, 0xED, 0, 0);
        goto err;
    }
    if (pkey->type != 6) {
        if (cb != 0) {
            cb(ssl, 0x4004, 0, cb_arg);
        }
        func_L39_004BC6C8(0x14, 0x7E, 0xD2, 0, 0);
        goto err;
    }
    ret = func_L39_004C35C8(sc, 1) != 0;

err:
    if (chain != 0) {
        func_L39_004CC538(chain);
    }
    if (x509 != 0) {
        func_L39_004BBBA0(x509);
    }
    return ret;
}
/* localdecomp:end func_L39_004C1660 */

/* localdecomp:start func_L39_004C18B8 */
typedef struct Ssl2EncryptKeyView_004C18B8 {
    s32 type;
    char _p4[0x8];
    s32 rsa;
} Ssl2EncryptKeyView_004C18B8;
typedef struct Ssl2EncryptKeyView2_004C18B8 {
    char _p0[4];
    void **peer_key;
} Ssl2EncryptKeyView2_004C18B8;

extern s32 func_L39_004EA8A0(s32, s32, s32, s32, s32);

/* ssl2_encrypt_key: Encrypt length bytes from input into output with the certificate RSA key and
 * padding. Return the output size or -1. */
s32 func_L39_004C18B8(Ssl2EncryptKeyView2_004C18B8 *cert, s32 length, s32 input, s32 output, s32 padding) {
    s32 ret;
    Ssl2EncryptKeyView_004C18B8 *key;

    ret = -1;
    if (cert == 0 || *cert->peer_key == 0 || (key = (Ssl2EncryptKeyView_004C18B8 *)((void *(*)(void *))func_L39_004BBDE0)(*cert->peer_key)) == 0) {
        func_L39_004BC6C8(20, 188, 192, 0, 0);
        return -1;
    }
    if (key->type != 6) {
        func_L39_004BC6C8(20, 188, 209, 0, 0);
    } else {
        ret = func_L39_004EA8A0(length, input, output, key->rsa, padding);
        if (ret < 0) {
            func_L39_004BC6C8(20, 188, 2052, 0, 0);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004C18B8 */

/* localdecomp:start func_L39_004C19B8 */
typedef struct CipherDirection_004C19B8 { s32 digest_size; s32 digest_ctx; s32 cipher_ctx; } CipherDirection_004C19B8;
typedef struct Ssl2KeyData_004C19B8 { char pad[0x64]; u8 *read_key; u8 *write_key; char pad2[0x38]; s32 key_len; u8 key[1]; } Ssl2KeyData_004C19B8;
typedef struct Session_004C19B8 { char pad[8]; u8 master[0xA4]; s32 cipher; } Session_004C19B8;
typedef struct SslConnection_004C19B8 {
    char pad0[0x50]; u8 *s2;
    char pad1[0x14]; CipherDirection_004C19B8 read; CipherDirection_004C19B8 write;
    void *free_digest;
    char pad3[0x2C]; Session_004C19B8 *session;
} SslConnection_004C19B8;
extern s32 func_L39_004CA3D0(s32, void **, void **);
extern s32 func_L39_004DE940(void);
extern s32 func_L01_00494120(void *p);
extern s32 func_L39_004DE550(void);
extern s32 func_L39_004DE458(s32);
extern void func_L39_004DE9B8(void);
extern s32 func_L39_004DE8F8(void *);
extern void func_L39_004C1F40(SslConnection_004C19B8 *);
extern s32 func_L39_004DE5D0(void *, void *, u8 *, u8 *);
extern s32 func_L39_004DE650(void *, void *, u8 *, u8 *);
/* ssl2_init_cipher_state: Prepare the read and write cipher contexts of ssl for the selected
 * client or server role. Return 1 on success or zero. */
s32 func_L39_004C19B8(SslConnection_004C19B8 *ssl, s32 client) {
    s32 contexts[2];
    void *cipher;
    void *digest;
    s32 i;
    s32 key_length;
    s32 write_ctx;
    s32 read_ctx;

    if (!func_L39_004CA3D0(ssl->session->cipher, &cipher, &digest)) {
        func_L39_004C6100((Ssl2GetServerVerifyView3_004C1318 *)ssl, 1);
        func_L39_004BC6C8(0x14, 0x7C, 0xCE, 0, 0);
        return 0;
    }
    contexts[0] = (s32)&ssl->read;
    contexts[1] = (s32)&ssl->write;
    for (i = 0; i < 2; i++) {
        if (((CipherDirection_004C19B8 *)contexts[i])->digest_ctx == 0) {
            if ((((CipherDirection_004C19B8 *)contexts[i])->digest_ctx = func_L39_004DE940()) == 0) goto err;
        }
        if (!((s32 (*)(s32, void *))func_L39_004DD690)(((CipherDirection_004C19B8 *)contexts[i])->digest_ctx, digest)) goto err;
        ((CipherDirection_004C19B8 *)contexts[i])->digest_size = func_L01_00494120(digest);
        if (((CipherDirection_004C19B8 *)contexts[i])->cipher_ctx == 0) {
            if ((((CipherDirection_004C19B8 *)contexts[i])->cipher_ctx = func_L39_004DE550()) == 0) goto err;
        }
        if (!func_L39_004DE458(((CipherDirection_004C19B8 *)contexts[i])->cipher_ctx)) goto err;
    }
    write_ctx = ssl->write.cipher_ctx;
    read_ctx = ssl->read.cipher_ctx;
    ssl->free_digest = func_L39_004DE9B8;
    key_length = func_L39_004DE8F8(cipher);
    ((Ssl2KeyData_004C19B8 *)ssl->s2)->key_len = key_length * 2;
    func_L39_004C1F40(ssl);
    {
        u8 *key_block = ((Ssl2KeyData_004C19B8 *)ssl->s2)->key;
        if (!func_L39_004DE5D0((void *)write_ctx, cipher, client ? key_block + key_length : key_block, ssl->session->master)) goto err;
    }
    {
        u8 *key_block = ((Ssl2KeyData_004C19B8 *)ssl->s2)->key;
        if (!func_L39_004DE650((void *)read_ctx, cipher, client ? key_block : key_block + key_length, ssl->session->master)) goto err;
    }
    {
        u8 *key_block = ((Ssl2KeyData_004C19B8 *)ssl->s2)->key;
        ((Ssl2KeyData_004C19B8 *)ssl->s2)->read_key = client ? key_block : key_block + key_length;
    }
    {
        u8 *key_block = ((Ssl2KeyData_004C19B8 *)ssl->s2)->key;
        ((Ssl2KeyData_004C19B8 *)ssl->s2)->write_key = client ? key_block + key_length : key_block;
    }
    return 1;
err:
    func_L39_004BC6C8(0x14, 0x7C, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C19B8 */

/* localdecomp:start func_L39_004C1BA8 */
typedef struct Ssl2InitMethodView_004C1BA8 {
    u8 _00[0x54];
    s32 *extensions;
} Ssl2InitMethodView_004C1BA8;
extern s32 *func_L39_004CBF60(void);
extern Ssl2InitMethodView_004C1BA8 D_L39_00464A68;

/* ssl2_init_method: Attach the shared extension data to the SSLv2 method once. */
void func_L39_004C1BA8(void) {
    s32 *methods = func_L39_004CBF60();
    Ssl2InitMethodView_004C1BA8 *method = &D_L39_00464A68;

    if (method->extensions == 0) {
        method->extensions = methods + 4;
    }
}
/* localdecomp:end func_L39_004C1BA8 */

/* localdecomp:start func_L39_004C1BE0 */
/* ssl2_default_timeout: Return the SSLv2 session timeout of 300 seconds. */
s32 func_L39_004C1BE0(void) {
    return 300;
}
/* localdecomp:end func_L39_004C1BE0 */
