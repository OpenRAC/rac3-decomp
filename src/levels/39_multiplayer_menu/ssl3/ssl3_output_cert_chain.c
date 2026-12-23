#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EB100 */
/* log: v1 ssl3_output_cert_chain shape */
typedef struct {
    s32 num;
    void **data;
} SslStack;

typedef struct {
    s32 length;
    u8 *data;
} BufMem;

typedef struct {
    u8 _p0[0x18];
    void *cert_store;
    u8 _p1C[0x110 - 0x1C];
    SslStack *extra_certs;
} SslCtx;

typedef struct {
    u8 _p0[0x3C];
    BufMem *init_buf;
    u8 _p40[0x88 - 0x40];
    SslStack *chain;
    u8 _p8C[0xDC - 0x8C];
    SslCtx *ctx;
} SslConnection;

typedef struct {
    s32 type;
    void *x509;
} X509Object;

extern s32 buf_mem_grow(void *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *ssl_dispatch_store_ctx_new(void);
extern s32 ssl_dispatch_store_ctx_init(void *, void *, void *, void *);
extern void *ssl_dispatch_issuer(void *);
extern s32 ssl_dispatch_find_subject(void *, s32, void *, X509Object *);
extern void ssl_dispatch_cert_free(void *);
extern s32 ssl_dispatch_cert_encode(void *, u8 **);
extern void *ssl_dispatch_subject(void *);
extern s32 ssl_dispatch_name_compare(void *, void *);
extern void ssl_dispatch_store_ctx_cleanup(void *);
extern void ssl_dispatch_store_ctx_free(void *);

/* ssl3_output_cert_chain: Encode cert, its chain and extra certificates in the handshake buffer
 * of ssl. Return the complete message length or zero on error. */
unsigned long ssl3_output_cert_chain(SslConnection *ssl, void *cert) {
    u8 *cursor;
    s32 encoded_len, i;
    unsigned long length = 7;
    BufMem *buf;
    void *store_ctx = 0;
    X509Object issuer;

    buf = ssl->init_buf;
    if (!buf_mem_grow(buf, 0x800)) {
        ERR_put_error(20, 148, 0x807, 0, 0);
        return 0;
    }
    if (cert != 0) {
        if (ssl->ctx->cert_store != 0) {
            store_ctx = ssl_dispatch_store_ctx_new();
            if (store_ctx == 0) {
                return 0;
            }
            ssl_dispatch_store_ctx_init(store_ctx, ssl->ctx->cert_store, 0, 0);
        }
        for (;;) {
            encoded_len = ssl_dispatch_cert_encode(cert, 0);
            if (!buf_mem_grow(buf, (s32)(encoded_len + length + 3))) {
                ERR_put_error(20, 148, 0x807, 0, 0);
                return 0;
            }
            cursor = &buf->data[length];
            cursor[0] = (u8)((encoded_len >> 16) & 0xff), cursor[1] = (u8)((encoded_len >> 8) & 0xff), cursor[2] = (u8)(encoded_len & 0xff), cursor += 3;
            ssl_dispatch_cert_encode(cert, &cursor);
            length += encoded_len + 3;
            if (ssl_dispatch_name_compare(ssl_dispatch_subject(cert), ssl_dispatch_issuer(cert)) == 0) {
                break;
            }
            if (ssl->ctx->cert_store == 0 || ssl->chain != 0) {
                break;
            }
            i = ssl_dispatch_find_subject(store_ctx, 1, ssl_dispatch_issuer(cert), &issuer);
            if (i <= 0) {
                break;
            }
            cert = issuer.x509;
            ssl_dispatch_cert_free(cert);
        }
        if (ssl->ctx->cert_store != 0) {
            ssl_dispatch_store_ctx_cleanup(store_ctx);
            ssl_dispatch_store_ctx_free(store_ctx);
        }
    }

    if (ssl->chain != 0) {
        for (i = 0; i < ssl->chain->num; i++) {
            cert = ssl->chain->data[i];
            encoded_len = ssl_dispatch_cert_encode(cert, 0);
            if (!buf_mem_grow(buf, (s32)(encoded_len + length + 3))) {
                ERR_put_error(20, 148, 0x807, 0, 0);
                return 0;
            }
            cursor = &buf->data[length];
            cursor[0] = (u8)((encoded_len >> 16) & 0xff), cursor[1] = (u8)((encoded_len >> 8) & 0xff), cursor[2] = (u8)(encoded_len & 0xff), cursor += 3;
            ssl_dispatch_cert_encode(cert, &cursor);
            length += encoded_len + 3;
        }
    }

    if (ssl->ctx->extra_certs != 0) {
        for (i = 0; i < ssl->ctx->extra_certs->num; i++) {
            cert = ssl->ctx->extra_certs->data[i];
            encoded_len = ssl_dispatch_cert_encode(cert, 0);
            if (!buf_mem_grow(buf, (s32)(encoded_len + length + 3))) {
                ERR_put_error(20, 148, 0x807, 0, 0);
                return 0;
            }
            cursor = &buf->data[length];
            cursor[0] = (u8)((encoded_len >> 16) & 0xff), cursor[1] = (u8)((encoded_len >> 8) & 0xff), cursor[2] = (u8)(encoded_len & 0xff), cursor += 3;
            ssl_dispatch_cert_encode(cert, &cursor);
            length += encoded_len + 3;
        }
    }

    /* Backfill the three-byte list length and four-byte handshake header. */
    length -= 7;
    cursor = &buf->data[4];
    cursor[0] = (u8)((length >> 16) & 0xff), cursor[1] = (u8)((length >> 8) & 0xff), cursor[2] = (u8)(length & 0xff), cursor += 3;
    length += 3;
    cursor = &buf->data[0];
    *(cursor++) = 0xB;
    cursor[0] = (u8)((length >> 16) & 0xff), cursor[1] = (u8)((length >> 8) & 0xff), cursor[2] = (u8)(length & 0xff), cursor += 3;
    length += 4;
    return length;
}
/* localdecomp:end func_L39_004EB100 */

/* localdecomp:start func_L39_004EB540 */
typedef struct {
    u8 _p0[0x150];
    unsigned long message_size;
    s32 message_type;
    u8 _p15C[0x168 - 0x15C];
    s32 reuse_message;
} Ssl3State;

typedef struct {
    u8 _p0[0x30];
    s32 state;
    u8 _p34[0x3C - 0x34];
    BufMem *init_buf;
    s32 init_num;
    u8 _p44[0x54 - 0x44];
    Ssl3State *s3;
} SSL_004EB540;

extern s32 ssl3_read_bytes(void *, s32, void *, s32);
extern s32 ssl3_send_alert(void *, s32, s32);
extern s32 ssl3_read_retry(s32 *, s32);

/* ssl3_get_message: Read or reuse a handshake message on ssl. Check expected_type and limit
 * across the header and body states. Set complete and return the size or an I/O or error result. */
long ssl3_get_message(SSL_004EB540 *ssl, s32 header_state, s32 body_state, s32 expected_type, long limit, s32 *complete) {
    u8 *cursor;
    unsigned long length;
    long size, remaining;
    s32 received, alert;

    /* A previous reader may have inspected the message before choosing the next state. */
    if (ssl->s3->reuse_message) {
        ssl->s3->reuse_message = 0;
        if (expected_type >= 0 && ssl->s3->message_type != expected_type) {
            alert = 10;
            ERR_put_error(20, 142, 244, 0, 0);
            goto f_err;
        }
        *complete = 1;
        return ssl->s3->message_size;
    }

    cursor = ssl->init_buf->data;

    if (ssl->state == header_state) {
    again1:
        received = ssl3_read_bytes(ssl, 22, &cursor[ssl->init_num], 4 - ssl->init_num);
        if (received < 4 - ssl->init_num) {
            if (received <= 0) {
                *complete = 0;
                return ssl3_read_retry((s32 *)ssl, received);
            }
            ssl->init_num += received;
            goto again1;
        }

        if (expected_type >= 0 && *cursor != expected_type) {
            alert = 10;
            ERR_put_error(20, 142, 244, 0, 0);
            goto f_err;
        }
        ssl->s3->message_type = *(cursor++);

        length = ((unsigned long)cursor[0] << 16) | ((unsigned long)cursor[1] << 8) | (unsigned long)cursor[2];
        if (length > (unsigned long)limit) {
            alert = 47;
            ERR_put_error(20, 142, 152, 0, 0);
            goto f_err;
        }
        if (length && !buf_mem_grow(ssl->init_buf, (s32)length)) {
            ERR_put_error(20, 142, 0x807, 0, 0);
            goto err;
        }
        ssl->s3->message_size = length;
        ssl->state = body_state;
        ssl->init_num = 0;
    }

    size = ssl->s3->message_size;
    cursor = ssl->init_buf->data;
    remaining = size;
    if (remaining > 0) {
    again2:
        received = ssl3_read_bytes(ssl, 22, &cursor[ssl->init_num], (s32)remaining);
        if (received != (s32)remaining) {
            remaining -= received;
            if (received > 0) {
                ssl->init_num += received;
                goto again2;
            }
            *complete = 0;
            return ssl3_read_retry((s32 *)ssl, received);
        }
    }
    *complete = 1;
    return size;
f_err:
    ssl3_send_alert(ssl, 2, alert);
err:
    *complete = 0;
    return -1;
}
/* localdecomp:end func_L39_004EB540 */
