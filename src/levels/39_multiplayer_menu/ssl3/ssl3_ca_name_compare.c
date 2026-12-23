#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004C6BA0.c, which this file was cut from */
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
extern s32 crypto_get_random_method(void);
extern void crypto_random_bytes(s32, u8 *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_do_write(ClientHelloSsl *, s32);
extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void ssl3_send_alert(void *, s32, s32);
extern void *ssl_dispatch_public_key(void *);
extern void dh_free(void *);

/* localdecomp:start func_L39_004C8068 */
extern s32 ssl_dispatch_name_compare(void *, void *);

/* ssl3_ca_name_compare: Return the X.509 ordering of the two CA name pointers for the request
 * list. */
s32 ssl3_ca_name_compare(void **left, void **right) {
    return ssl_dispatch_name_compare(*left, *right);
}
/* localdecomp:end func_L39_004C8068 */

/* localdecomp:start func_L39_004C8088 */
/* ssl3_get_server_done: Read ServerHelloDone on ssl. Report an alert on a nonempty body. Return
 * 1 or the read status. */
s32 ssl3_get_server_done(void *ssl) {
    s32 complete;
    long received;
    received = ssl3_get_message(ssl, 0x1160, 0x1161, 14, 30, &complete);
    if (complete == 0) {
        return received;
    }
    if (received > 0) {
        ssl3_send_alert(ssl, 2, 50);
        ERR_put_error(20, 145, 159, 0, 0);
    }
    return 1;
}
/* localdecomp:end func_L39_004C8088 */

/* localdecomp:start func_L39_004C8110 */
/* OpenSSL ssl3_send_client_key_exchange-like (RSA and DH branches) */
typedef struct { s32 type; u8 pad4[8]; void *rsa; } KeyExchangePublicKey;
typedef struct { u8 pad0[0x20]; void *rsa_export; void *rsa_1024; void *temporary_rsa; void *dh_export; void *temporary_dh; u8 pad34[0xC]; void *key_slots; } KeyExchangeCert;
typedef struct { u8 pad0[0x10]; s32 master_key_length; u8 master_key[0x7C]; KeyExchangeCert *cert; } KeyExchangeSession;
typedef struct { u8 pad0[0xC]; s32 (*generate_master_secret)(void *, u8 *, u8 *, s32); } KeyExchangeEncMethods;
typedef struct { u8 pad0[0x54]; KeyExchangeEncMethods *enc; } KeyExchangeProtocol;
typedef struct { u8 pad0[0x10]; unsigned long algorithms; unsigned long algorithm2; } KeyExchangeCipher;
typedef struct { u8 pad0[0x15C]; KeyExchangeCipher *cipher; } KeyExchangeS3;
typedef struct { s32 length; u8 *data; s32 max; } KeyExchangeBuffer;
typedef struct {
    s32 version;
    u8 pad4[4];
    KeyExchangeProtocol *method;
    u8 pad0C[0x1C];
    s32 new_session;
    u8 pad2C[4];
    s32 state;
    u8 pad34[8];
    KeyExchangeBuffer *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0xC];
    KeyExchangeS3 *s3;
    u8 pad58[0x58];
    KeyExchangeSession *session;
    u8 padB4[0x4C];
    unsigned long options;
    u8 pad108[4];
    s32 client_version;
} KeyExchangeSsl;

extern void ssl3_send_alert(void *, s32, s32);
extern s32 ssl3_do_write(ClientHelloSsl *, s32);
extern void *ssl_dispatch_public_key(void *);
extern s32 crypto_get_random_method(void);
extern void crypto_random_bytes(s32, u8 *, s32);
extern s32 rsa_public_encrypt(s32, u8 *, u8 *, void *, s32);
extern void *dhparams_dup(void *);
extern s32 dh_generate_key(void *);
extern s32 dh_get_param(void *, s32, u8 **, s32 *);
extern s32 dh_compute_key(u8 *, s32 *, s32, u8 *, s32, void *);
extern void dh_free(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void mp_memset(u8 *, s32, s32);
extern void *mp_memcpy(void *, const void *, u32);

/* ssl3_send_client_key_exchange: Construct the client key exchange on ssl for the negotiated key
 * type. Return the write status or -1. */
s32 ssl3_send_client_key_exchange(KeyExchangeSsl *ssl) {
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
    KeyExchangePublicKey *pkey;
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
                pkey = (KeyExchangePublicKey *)ssl_dispatch_public_key(ssl->session->cert->key_slots);
                if (pkey == 0 || pkey->type != 6 || pkey->rsa == 0) {
                    ERR_put_error(0x14, 0x99, 0x9D, 0, 0);
                    goto err;
                }
                rsa = pkey->rsa;
            }
            length_field = cursor;
            tmp_buf[0] = ssl->client_version >> 8;
            tmp_buf[1] = ssl->client_version;
            crypto_random_bytes(crypto_get_random_method(), &tmp_buf[2], 0x2E);
            ssl->session->master_key_length = 0x30;
            if (ssl->version > 0x300) {
                cursor += 2;
            }
            length = rsa_public_encrypt(0x30, tmp_buf, cursor, rsa, 1);
            if (ssl->options & 0x8000000) {
                cursor[1]++;
            }
            if (ssl->options & 0x10000000) {
                tmp_buf[0] = 0x70;
            }
            if (length <= 0) {
                ERR_put_error(0x14, 0x99, 0x77, 0, 0);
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
            mp_memset(tmp_buf, 0, 0x30);
        } else if (algorithms & 0x16) {
            if ((algorithms & 0x100000) && ssl->session->cert->temporary_dh != 0) {
                server_dh = ssl->session->cert->temporary_dh;
            } else if (!(algorithms & 0x100000) && ssl->session->cert->dh_export != 0) {
                server_dh = ssl->session->cert->dh_export;
            } else {
                ssl3_send_alert(ssl, 2, 0x28);
                ERR_put_error(0x14, 0x99, 0xEE, 0, 0);
                goto err;
            }
            client_dh = dhparams_dup(server_dh);
            if (client_dh == 0) {
                ERR_put_error(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            if (dh_generate_key(client_dh) == 0) {
                ERR_put_error(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            dh_get_param(server_dh, 3, &param_data, &param_len);
            if (dh_compute_key(cursor, &length, max - (cursor - header), param_data, param_len, client_dh) <= 0) {
                ERR_put_error(0x14, 0x99, 0x805, 0, 0);
                goto err;
            }
            ssl->session->master_key_length = ssl->method->enc->generate_master_secret(ssl, ssl->session->master_key, cursor, length);
            if (ssl->session->master_key_length == 0) {
                goto err;
            }
            mp_memset(cursor, 0, length);
            dh_get_param(client_dh, 3, &param_data, &length);
            cursor[0] = length >> 8;
            cursor[1] = length;
            mp_memcpy(cursor + 2, param_data, length);
            length += 2;
            dh_free(client_dh);
        } else {
            ssl3_send_alert(ssl, 2, 0x28);
            ERR_put_error(0x14, 0x99, 0x9D, 0, 0);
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
    return ssl3_do_write((ClientHelloSsl *)ssl, 0x16);
err:
    if (client_dh != 0) {
        dh_free(client_dh);
    }
    return -1;
}
/* localdecomp:end func_L39_004C8110 */
