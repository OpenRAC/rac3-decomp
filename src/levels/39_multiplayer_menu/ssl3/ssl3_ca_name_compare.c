#include "common.h"

/* declared by functions of L39_004C6BA0.c, which this file was cut from */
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
extern s32 func_L39_004E5090(void);
extern void func_L39_004E4FC8(s32, u8 *, s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004CA180(SSL_004C6BA0 *, s32);
extern long func_L39_004EB540(void *, s32, s32, s32, long, s32 *);
extern void func_L39_004C9F50(void *, s32, s32);
extern void *func_L39_004BBDE0(void *);
extern void func_L39_004DD250(void *);

/* localdecomp:start func_L39_004C8068 */
extern s32 func_L39_004BBE70(void *, void *);

/* ssl3_ca_name_compare: Return the X.509 ordering of the two CA name pointers for the request
 * list. */
s32 func_L39_004C8068(void **left, void **right) {
    return func_L39_004BBE70(*left, *right);
}
/* localdecomp:end func_L39_004C8068 */

/* localdecomp:start func_L39_004C8088 */
/* ssl3_get_server_done: Read ServerHelloDone on ssl. Report an alert on a nonempty body. Return
 * 1 or the read status. */
s32 func_L39_004C8088(void *ssl) {
    s32 complete;
    long received;
    received = func_L39_004EB540(ssl, 0x1160, 0x1161, 14, 30, &complete);
    if (complete == 0) {
        return received;
    }
    if (received > 0) {
        func_L39_004C9F50(ssl, 2, 50);
        func_L39_004BC6C8(20, 145, 159, 0, 0);
    }
    return 1;
}
/* localdecomp:end func_L39_004C8088 */

/* localdecomp:start func_L39_004C8110 */
/* OpenSSL ssl3_send_client_key_exchange-like (RSA and DH branches) */
typedef struct { s32 type; u8 pad4[8]; void *rsa; } PKEY_004C8110;
typedef struct { u8 pad0[0x20]; void *rsa_export; void *rsa_1024; void *temporary_rsa; void *dh_export; void *temporary_dh; u8 pad34[0xC]; void *key_slots; } CERT_004C8110;
typedef struct { u8 pad0[0x10]; s32 master_key_length; u8 master_key[0x7C]; CERT_004C8110 *cert; } SESS_004C8110;
typedef struct { u8 pad0[0xC]; s32 (*generate_master_secret)(void *, u8 *, u8 *, s32); } ENC_004C8110;
typedef struct { u8 pad0[0x54]; ENC_004C8110 *enc; } METHOD_004C8110;
typedef struct { u8 pad0[0x10]; unsigned long algorithms; unsigned long algorithm2; } CIPHER_004C8110;
typedef struct { u8 pad0[0x15C]; CIPHER_004C8110 *cipher; } Ssl3SendClientKeyExchangeView_004C8110;
typedef struct { s32 length; u8 *data; s32 max; } BUF_004C8110;
typedef struct {
    s32 version;
    u8 pad4[4];
    METHOD_004C8110 *method;
    u8 pad0C[0x1C];
    s32 new_session;
    u8 pad2C[4];
    s32 state;
    u8 pad34[8];
    BUF_004C8110 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    Ssl3SendClientKeyExchangeView_004C8110 *s3;
    u8 pad58[0x58];
    SESS_004C8110 *session;
    u8 padB4[0x4C];
    unsigned long options;
    u8 pad108[4];
    s32 client_version;
} SSL_004C8110;

extern void func_L39_004C9F50(void *, s32, s32);
extern s32 func_L39_004CA180(SSL_004C6BA0 *, s32);
extern void *func_L39_004BBDE0(void *);
extern s32 func_L39_004E5090(void);
extern void func_L39_004E4FC8(s32, u8 *, s32);
extern s32 func_L39_004EA8A0(s32, u8 *, u8 *, void *, s32);
extern void *func_L39_004DD5E0(void *);
extern s32 func_L39_004DD4C0(void *);
extern s32 func_L39_004DD378(void *, s32, u8 **, s32 *);
extern s32 func_L39_004DD520(u8 *, s32 *, s32, u8 *, s32, void *);
extern void func_L39_004DD250(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_0011D534(u8 *, s32, s32);
extern void *func_0011D380(void *, const void *, u32);

/* ssl3_send_client_key_exchange: Construct the client key exchange on ssl for the negotiated key
 * type. Return the write status or -1. */
s32 func_L39_004C8110(SSL_004C8110 *ssl) {
    u8 *cursor;
    u8 *header;
    u8 *length_field;
    u8 *param_data;
    s32 param_len;
    s32 length;
    unsigned long algorithms;
    s32 max;
    unsigned long strength;
    void *server_dh;
    void *client_dh = 0;
    void *rsa;
    PKEY_004C8110 *pkey;
    u8 tmp_buf[0x30];

    if (ssl->state == 0x1180) {
        algorithms = ssl->s3->cipher->algorithms;
        strength = ssl->s3->cipher->algorithm2;
        header = ssl->init_buf->data;
        max = ssl->init_buf->max;
        cursor = header + 4;
        if (algorithms & 1) {
            if ((algorithms & 0x100000) && (s32)(strength & 0xFF00) == 0x400 && ssl->session->cert->temporary_rsa != 0) {
                rsa = ssl->session->cert->temporary_rsa;
            } else if ((algorithms & 0x100000) && ssl->session->cert->rsa_1024 != 0) {
                rsa = ssl->session->cert->rsa_1024;
            } else if (!(algorithms & 0x100000) && ssl->session->cert->rsa_export != 0) {
                rsa = ssl->session->cert->rsa_export;
            } else {
                pkey = (PKEY_004C8110 *)func_L39_004BBDE0(ssl->session->cert->key_slots);
                if (pkey == 0 || pkey->type != 6 || pkey->rsa == 0) {
                    func_L39_004BC6C8(0x14, 0x99, 0x9D, 0, 0);
                    goto err;
                }
                rsa = pkey->rsa;
            }
            length_field = cursor;
            tmp_buf[0] = ssl->client_version >> 8;
            tmp_buf[1] = ssl->client_version;
            func_L39_004E4FC8(func_L39_004E5090(), &tmp_buf[2], 0x2E);
            ssl->session->master_key_length = 0x30;
            if (ssl->version > 0x300) {
                cursor += 2;
            }
            length = func_L39_004EA8A0(0x30, tmp_buf, cursor, rsa, 1);
            if (ssl->options & 0x8000000) {
                cursor[1]++;
            }
            if (ssl->options & 0x10000000) {
                tmp_buf[0] = 0x70;
            }
            if (length <= 0) {
                func_L39_004BC6C8(0x14, 0x99, 0x77, 0, 0);
                goto err;
            }
            if (ssl->version > 0x300) {
                length_field[0] = length >> 8;
                length_field[1] = length;
                length += 2;
            }
            ssl->session->master_key_length = ssl->method->enc->generate_master_secret(ssl, ssl->session->master_key, tmp_buf, sizeof(tmp_buf));
            if (ssl->session->master_key_length == 0) {
                goto err;
            }
            func_0011D534(tmp_buf, 0, 0x30);
        } else if (algorithms & 0x16) {
            if ((algorithms & 0x100000) && ssl->session->cert->temporary_dh != 0) {
                server_dh = ssl->session->cert->temporary_dh;
            } else if (!(algorithms & 0x100000) && ssl->session->cert->dh_export != 0) {
                server_dh = ssl->session->cert->dh_export;
            } else {
                func_L39_004C9F50(ssl, 2, 0x28);
                func_L39_004BC6C8(0x14, 0x99, 0xEE, 0, 0);
                goto err;
            }
            client_dh = func_L39_004DD5E0(server_dh);
            if (client_dh == 0) {
                func_L39_004BC6C8(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            if (func_L39_004DD4C0(client_dh) == 0) {
                func_L39_004BC6C8(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            func_L39_004DD378(server_dh, 3, &param_data, &param_len);
            if (func_L39_004DD520(cursor, &length, max - (cursor - header), param_data, param_len, client_dh) <= 0) {
                func_L39_004BC6C8(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            ssl->session->master_key_length = ssl->method->enc->generate_master_secret(ssl, ssl->session->master_key, cursor, length);
            if (ssl->session->master_key_length == 0) {
                goto err;
            }
            func_0011D534(cursor, 0, length);
            func_L39_004DD378(client_dh, 3, &param_data, &length);
            cursor[0] = length >> 8;
            cursor[1] = length;
            func_0011D380(cursor + 2, param_data, length);
            length += 2;
            func_L39_004DD250(client_dh);
        } else {
            func_L39_004C9F50(ssl, 2, 0x28);
            func_L39_004BC6C8(0x14, 0x99, 0x9D, 0, 0);
            goto err;
        }
        *(header++) = 0x10;
        header[0] = length >> 16;
        header[1] = length >> 8;
        header[2] = length;
        ssl->state = 0x1181;
        ssl->init_off = 0;
        ssl->init_num = length + 4;
    }
    return func_L39_004CA180((SSL_004C6BA0 *)ssl, 0x16);
err:
    if (client_dh != 0) {
        func_L39_004DD250(client_dh);
    }
    return -1;
}
/* localdecomp:end func_L39_004C8110 */
