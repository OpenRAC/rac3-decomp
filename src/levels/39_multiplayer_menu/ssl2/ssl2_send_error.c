#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ssl2/ssl2_send_error.h"

/* localdecomp:start func_L39_004C6100 */
typedef struct Ssl2SendErrorView_004C6100 {
    u8 pad[0xD4];
    s32 error_pending;
    s32 error_code;
} Ssl2SendErrorView_004C6100;

extern void ssl2_return_error(Ssl2SendErrorView_004C6100 *);

/* ssl2_send_error: Queue a three-byte SSLv2 error for code on ssl if none is pending. */
void ssl2_send_error(Ssl2SendErrorView_004C6100 *ssl, s32 code) {
    if (ssl->error_pending == 0) {
        ssl->error_code = code;
        ssl->error_pending = 3;
        ssl2_return_error(ssl);
    }
}
/* localdecomp:end func_L39_004C6100 */

/* localdecomp:start func_L39_004C6120 */
typedef void (*Cb_004C6120)(void *, s32, s32, s32);
typedef struct Ssl2ReturnErrorView_004C6120 {
    u8 pad0[0x80];
    Cb_004C6120 message_callback;
    s32 message_arg;
} Ssl2ReturnErrorView_004C6120;
typedef struct Ssl2ReturnErrorView2_004C6120 {
    u8 pad0[0x10];
    void *write_bio;
    u8 pad14[0x4];
    s32 rwstate;
    u8 pad1C[0xC4 - 0x1C];
    Cb_004C6120 message_callback;
    s32 message_arg;
    u8 padCC[0xD4 - 0xCC];
    s32 error_pending;
    s32 error_code;
    Ssl2ReturnErrorView_004C6120 *ctx;
    s32 flush;
} Ssl2ReturnErrorView2_004C6120;
extern s32 ssl2_write(void *, u8 *, s32);
extern long bio_ctrl(void *, s32, long, void *);

/* ssl2_return_error: Send the unsent part of the error on connection and notify the message
 * callback. */
void ssl2_return_error(Ssl2SendErrorView_004C6100 *connection) {
    Ssl2ReturnErrorView2_004C6120 *ssl = (Ssl2ReturnErrorView2_004C6120 *)connection;
    u8 buf[3];
    u8 *cursor;
    s32 len;
    s32 written;
    Cb_004C6120 callback = 0;
    s32 callback_arg = 0;

    len = ssl->error_pending;
    ssl->error_pending = 0;
    cursor = buf;
    *cursor++ = 0;
    *cursor++ = ssl->error_code >> 8;
    *cursor++ = ssl->error_code;
    written = ssl2_write(ssl, cursor - len, len);
    if (written < 0) {
        ssl->error_pending = len;
        return;
    }
    if (written == ssl->error_pending) {
        return;
    }
    ssl->error_pending = len - written;
    if (ssl->flush != 0) {
        ssl->rwstate = 2;
        bio_ctrl(ssl->write_bio, 0xB, 0, 0);
        ssl->rwstate = 1;
    }
    if (ssl->message_callback != 0) {
        callback = ssl->message_callback;
        callback_arg = ssl->message_arg;
    } else if (ssl->ctx->message_callback != 0) {
        callback = ssl->ctx->message_callback;
        callback_arg = ssl->ctx->message_arg;
    }
    if (callback != 0) {
        callback(ssl, 0x4008, ssl->error_code, callback_arg);
    }
}
/* localdecomp:end func_L39_004C6120 */

/* localdecomp:start func_L39_004C6220 */
extern void *SSLv3_client_method(void);

/* ssl3_client_method_for_version: Return the SSLv3 client method for version 0x300 or null. */
void *ssl3_client_method_for_version(s32 version) {
    void *method;
    if (version == 0x300) {
        method = SSLv3_client_method();
    } else {
        method = 0;
    }
    return method;
}
/* localdecomp:end func_L39_004C6220 */

/* localdecomp:start func_L39_004C6250 */
/* OpenSSL SSLv3_client_method (s3_clnt.c); same shape as `SSLv23_client_method` */
typedef struct Sslv3ClientMethodView_004C6250 {
    u8 pad0[0x14];
    s32 (*ssl_connect)();
    u8 pad18[0x4C - 0x18];
    void *(*get_ssl_method)();
    u8 pad50[0x5C - 0x50];
} Sslv3ClientMethodView_004C6250;

extern s32 ssl3_client_first_call __attribute__((section(".data")));
extern Sslv3ClientMethodView_004C6250 ssl3_client_methods;
extern void *ssl3_base_method(void);
extern s32 ssl3_connect();
extern void *ssl3_client_method_for_version(s32);

/* SSLv3_client_method: Initialize the shared method with the SSLv3 client handshake once. Return
 * its address. */
void *SSLv3_client_method(void) {
    if (ssl3_client_first_call) {
        ssl3_client_first_call = 0;
        ssl3_client_methods = *(Sslv3ClientMethodView_004C6250 *)ssl3_base_method();
        ssl3_client_methods.ssl_connect = ssl3_connect;
        ssl3_client_methods.get_ssl_method = ssl3_client_method_for_version;
    }
    return &ssl3_client_methods;
}
/* localdecomp:end func_L39_004C6250 */

/* localdecomp:start func_L39_004C63A8 */
/* OpenSSL ssl3_connect (s3_clnt.c), DNAS variant */
typedef void (*Cb_004C63A8)(void *, s32, s32);
typedef struct {
    u8 pad0[0x10];
    s64 algorithms;
} SslCipher;
typedef struct {
    s64 flags;
    s32 delay_buf_pop_ret;
    u8 padC[0x100 - 0xC];
    s32 change_cipher_spec;
    u8 pad104[0x15C - 0x104];
    SslCipher *new_cipher;
    u8 pad160[0x4];
    s32 next_state;
    s32 reuse_message;
    s32 cert_req;
} Ssl3State;
typedef struct {
    u8 pad0[0x8];
    s32 (*setup_key_block)(void *);
    u8 padC[0x4];
    s32 (*change_cipher_state)(void *, s32);
    u8 pad14[0xC];
    char client_finished_label[0x14];
    s32 client_finished_label_len;
} Ssl3EncMethod;
typedef struct {
    u8 pad0[0x54];
    Ssl3EncMethod *ssl3_enc;
} SslMethod;
typedef struct {
    u8 pad0[0xAC];
    SslCipher *cipher;
} SslSession;
typedef struct {
    u8 pad0[0x4C];
    s32 sess_connect;
    s32 sess_connect_renegotiate;
    s32 sess_connect_good;
    u8 pad58[0x70 - 0x58];
    s32 sess_hit;
    u8 pad74[0x7C - 0x74];
    Cb_004C63A8 info_callback;
} SslCtx;
typedef struct {
    s32 version;
    s32 type;
    SslMethod *method;
    void *rbio;
    void *wbio;
    void *bbio;
    s32 rwstate;
    s32 in_handshake;
    void *handshake_func;
    s32 server;
    s32 new_session;
    s32 shutdown;
    s32 state;
    s32 prev_state;
    u8 pad38[0x4];
    void *init_buf;
    s32 init_num;
    u8 pad44[0x10];
    Ssl3State *s3;
    u8 pad58[0x4];
    s32 hit;
    u8 pad60[0xB0 - 0x60];
    SslSession *session;
    u8 padB4[0xC];
    Cb_004C63A8 info_callback;
    u8 padC4[0xDC - 0xC4];
    SslCtx *ctx;
    s32 nbio;
    u8 padE4[0x100 - 0xE4];
    s64 options;
} SslConnection;

extern s32 crypto_get_random_method(void);
extern void crypto_random_reseed(s32, s32);
extern void err_clear_error(void);
extern s32 *libc_context_slot(void);
extern s32 ssl3_client_hello(SslConnection *);
extern void *bio_push(void *, void *);
extern s32 ssl3_get_server_certificate(SslConnection *);
extern s32 ssl3_get_certificate_request(SslConnection *);
extern s32 ssl3_send_client_certificate(SslConnection *);
extern s32 ssl3_send_cert_verify(SslConnection *);
extern s32 ssl3_send_finished(SslConnection *, s32, s32, char *, s32);
extern void *buf_mem_new(void);
extern s32 buf_mem_grow(void *, s32);
extern s32 ssl3_setup_buffers(SslConnection *);
extern s32 ssl_init_buffering(SslConnection *, s32);
extern s32 ssl3_init_finished_hashes(SslConnection *);
extern s32 ssl3_get_server_hello(SslConnection *);
extern s32 ssl3_get_key_exchange(SslConnection *);
extern s32 ssl3_check_cert_and_algorithm(SslConnection *);
extern s32 ssl3_get_server_done(SslConnection *);
extern s32 ssl3_send_client_key_exchange(SslConnection *);
extern s32 ssl3_send_change_cipher_spec(SslConnection *, s32, s32);
extern s32 ssl3_get_finished(SslConnection *, s32, s32);
extern long bio_ctrl(void *, s32, long, void *);
extern void ssl3_cleanup_key_block(SslConnection *);
extern void buf_mem_free(void *);
extern void ssl_free_buffering(SslConnection *);
extern void ssl_update_cache(SslConnection *, s32);
extern s32 SSL_connect();
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 bio_write_flag(void *);

/* ssl3_connect: Drive ssl through the SSLv3 or TLS client handshake and resumption paths. Return
 * 1 when complete or the pending step's I/O status. */
s32 ssl3_connect(SslConnection *ssl) {
    void *buf;
    long num1;
    Cb_004C63A8 cb;
    s32 ret = -1;
    s32 new_state, state, skip = 0;

    crypto_random_reseed(crypto_get_random_method(), 2);
    err_clear_error();
    *libc_context_slot() = 0;

    if (ssl->info_callback != 0) {
        cb = ssl->info_callback;
    } else {
        cb = ssl->ctx->info_callback;
    }

    ssl->in_handshake++;

    for (;;) {
        state = ssl->state;

        switch (ssl->state) {
        case 0x3004:
            ssl->new_session = 1;
            ssl->state = 0x1000;
            ssl->ctx->sess_connect_renegotiate++;
        case 0x4000:
        case 0x1000:
        case 0x5000:
        case 0x1003:
            ssl->server = 0;
            if (cb != 0) {
                cb(ssl, 0x10, 1);
            }
            ssl->type = 0x1000;
            if (ssl->init_buf == 0) {
                if ((buf = buf_mem_new()) == 0) {
                    ret = -1;
                    goto end;
                }
                if (!buf_mem_grow(buf, 0x800)) {
                    ret = -1;
                    goto end;
                }
                ssl->init_buf = buf;
            }
            if (!ssl3_setup_buffers(ssl)) {
                ret = -1;
                goto end;
            }
            if (!ssl_init_buffering(ssl, 0)) {
                ret = -1;
                goto end;
            }
            if (!ssl3_init_finished_hashes(ssl)) {
                ret = -1;
                goto end;
            }
            ssl->state = 0x1110;
            ssl->ctx->sess_connect++;
            ssl->init_num = 0;
            break;

        /* Each pair of states starts a message and resumes it after partial I/O. */
        case 0x1110:
        case 0x1111:
            ssl->shutdown = 0;
            ret = ssl3_client_hello(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1120;
            ssl->init_num = 0;
            if (ssl->bbio != ssl->wbio) {
                ssl->wbio = bio_push(ssl->bbio, ssl->wbio);
            }
            break;

        case 0x1120:
        case 0x1121:
            ret = ssl3_get_server_hello(ssl);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->hit) {
                ssl->state = 0x11D0;
            } else {
                ssl->state = 0x1130;
            }
            ssl->init_num = 0;
            break;

        case 0x1130:
        case 0x1131:
            if (!(ssl->s3->new_cipher->algorithms & 0x100)) {
                ret = ssl3_get_server_certificate(ssl);
                if (ret <= 0) {
                    goto end;
                }
            } else {
                skip = 1;
            }
            ssl->state = 0x1140;
            ssl->init_num = 0;
            break;

        case 0x1140:
        case 0x1141:
            ret = ssl3_get_key_exchange(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1150;
            ssl->init_num = 0;
            if (!ssl3_check_cert_and_algorithm(ssl)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x1150:
        case 0x1151:
            ret = ssl3_get_certificate_request(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1160;
            ssl->init_num = 0;
            break;

        case 0x1160:
        case 0x1161:
            ret = ssl3_get_server_done(ssl);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->s3->cert_req) {
                ssl->state = 0x1170;
            } else {
                ssl->state = 0x1180;
            }
            ssl->init_num = 0;
            break;

        /* The server requested a client certificate. */
        case 0x1170:
        case 0x1171:
        case 0x1172:
            ret = ssl3_send_client_certificate(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1180;
            ssl->init_num = 0;
            break;

        case 0x1180:
        case 0x1181:
            ret = ssl3_send_client_key_exchange(ssl);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->s3->cert_req == 1) {
                ssl->state = 0x1190;
            } else {
                ssl->state = 0x11A0;
                ssl->s3->change_cipher_spec = 0;
            }
            ssl->init_num = 0;
            break;

        case 0x1190:
        case 0x1191:
            ret = ssl3_send_cert_verify(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x11A0;
            ssl->init_num = 0;
            ssl->s3->change_cipher_spec = 0;
            break;

        case 0x11A0:
        case 0x11A1:
            ret = ssl3_send_change_cipher_spec(ssl, 0x11A0, 0x11A1);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x11B0;
            ssl->init_num = 0;
            ssl->session->cipher = ssl->s3->new_cipher;
            if (!ssl->method->ssl3_enc->setup_key_block(ssl)) {
                ret = -1;
                goto end;
            }
            if (!ssl->method->ssl3_enc->change_cipher_state(ssl, 0x12)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x11B0:
        case 0x11B1:
            ret = ssl3_send_finished(ssl, 0x11B0, 0x11B1,
                                    ssl->method->ssl3_enc->client_finished_label,
                                    ssl->method->ssl3_enc->client_finished_label_len);
            if (ret <= 0) {
                goto end;
            }
            if (!ssl->nbio) {
                ssl->state = 0x1100;
            }
            ssl->s3->flags &= ~4;
            if (ssl->hit) {
                if (!ssl->nbio) {
                    ssl->s3->next_state = 3;
                } else {
                    ssl->state = 3;
                }
                if (ssl->options & 0x400000) {
                    ssl->state = 3;
                    ssl->s3->flags |= 4;
                    ssl->s3->delay_buf_pop_ret = 0;
                }
            } else {
                if (!ssl->nbio) {
                    ssl->s3->next_state = 0x11D0;
                } else {
                    ssl->state = 0x11D0;
                }
                if (ssl->options & 0x800000) {
                    ssl->state = 3;
                    ssl->s3->flags |= 0x14;
                    ssl->s3->delay_buf_pop_ret = 0;
                }
            }
            ssl->init_num = 0;
            break;

        case 0x11D0:
        case 0x11D1:
            ret = ssl3_get_finished(ssl, 0x11D0, 0x11D1);
            if (ret <= 0) {
                goto end;
            }
            if (ssl->hit) {
                ssl->state = 0x11A0;
            } else {
                ssl->state = 3;
            }
            ssl->init_num = 0;
            break;

        case 0x1100:
            num1 = bio_ctrl(ssl->wbio, 3, 0, 0);
            if (num1 > 0) {
                ssl->rwstate = 2;
                num1 = (s32)bio_ctrl(ssl->wbio, 0xB, 0, 0);
                if (num1 <= 0) {
                    ret = -1;
                    goto end;
                }
                ssl->rwstate = 1;
            }
            if (ssl->nbio) {
                state = ssl->prev_state;
            }
            ssl->state = ssl->s3->next_state;
            break;

        case 3:
            if (!(ssl->s3->flags & 0x10)) {
                ssl3_cleanup_key_block(ssl);
                if (ssl->init_buf != 0) {
                    buf_mem_free(ssl->init_buf);
                    ssl->init_buf = 0;
                }
                if (!(ssl->s3->flags & 4)) {
                    ssl_free_buffering(ssl);
                }
                ssl->init_num = 0;
                ssl->new_session = 0;
                ssl_update_cache(ssl, 1);
                if (ssl->hit) {
                    ssl->ctx->sess_hit++;
                }
                ssl->ctx->sess_connect_good++;
            }
            ret = 1;
            ssl->handshake_func = SSL_connect;
            if (cb != 0) {
                cb(ssl, 0x20, 1);
            }
            goto end;

        default:
            ERR_put_error(0x14, 0x84, 0xFF, 0, 0);
            ret = -1;
            goto end;
        }

        if (!ssl->s3->reuse_message && !skip) {
            if (ssl->nbio) {
                ssl->rwstate = 2;
                ret = (s32)bio_ctrl(ssl->wbio, 0xB, 0, 0);
                if (ret <= 0) {
                    if (bio_write_flag(ssl->wbio)) {
                        ssl->s3->next_state = ssl->state;
                        ssl->prev_state = state;
                        ssl->state = 0x1100;
                    }
                    goto end;
                }
                ssl->rwstate = 1;
            }
            if (cb != 0 && ssl->state != state) {
                new_state = ssl->state;
                ssl->state = state;
                cb(ssl, 0x1001, 1);
                ssl->state = new_state;
            }
        }
        skip = 0;
    }
end:
    if (cb != 0) {
        cb(ssl, 0x1002, ret);
    }
    ssl->in_handshake--;
    return ret;
}
/* localdecomp:end func_L39_004C63A8 */
