#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004C6BA0.c, which this file was cut from */
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern long ssl3_get_message(void *, s32, s32, s32, long, s32 *);
extern void ssl3_send_alert(void *, s32, s32);
extern void *sk_new(s32);
extern s32 sk_push(void *, void *);
extern void sk_pop_free(void *, void (*)(void *));

/* localdecomp:start func_L39_004C7CD0 */
/* OpenSSL ssl3_get_certificate_request (s3_clnt.c) */
typedef struct {
    u8 pad0[0x10];
    unsigned long algorithms;
} SslCertRequestCipher;

typedef struct {
    u8 pad0[0x158];
    s32 message_type;
    SslCertRequestCipher *new_cipher;
    u8 pad160[8];
    s32 reuse_message;
    s32 cert_req;
    s32 ctype_num;
    u8 ctype[8];
    void *ca_names;
} Ssl3CertRequestState;

typedef struct {
    s32 length;
    u8 *data;
} SslInitBuffer;

typedef struct {
    s32 version;
    u8 pad4[0x38];
    SslInitBuffer *init_buf;
    u8 pad40[0x14];
    Ssl3CertRequestState *s3;
    u8 pad58[0x100 - 0x58];
    unsigned long options;
    u8 pad108[0x120 - 0x108];
    long max_cert_list;
} SslCertRequestSsl;

extern s32 ssl3_ca_name_compare(void **, void **);
extern void *ssl_dispatch_name_decode(void *, u8 **, long);
extern void ssl_dispatch_name_free(void *);
extern void err_clear_error(void);

/* ssl3_get_certificate_request: Read the optional certificate request on ssl and build its list
 * of CA names. Return 1 on success or a handshake status. */
s32 ssl3_get_certificate_request(SslCertRequestSsl *ssl) {
    s32 ok;
    s32 ret;
    unsigned long message_length, names_read, length;
    u32 list_length, ctype_num, i;
    void *ca_name;
    u8 *cursor, *body, *name_cursor;
    void *ca_stack;

    ret = 0;
    ca_stack = 0;
    length = 0x19000;
    if (ssl->max_cert_list) {
        length = ssl->max_cert_list;
    }
    message_length = ssl3_get_message(ssl, 0x1150, 0x1151, -1, length, &ok);
    if (!ok) {
        return (s32)message_length;
    }

    ssl->s3->cert_req = 0;

    if (ssl->s3->message_type == 0xE) {
        ssl->s3->reuse_message = 1;
        return 1;
    }

    if (ssl->s3->message_type != 0xD) {
        ssl3_send_alert(ssl, 2, 10);
        ERR_put_error(20, 135, 262, 0, 0);
        goto err;
    }

    if (ssl->version > 0x300) {
        length = ssl->s3->new_cipher->algorithms;
        if (length & 0x100) {
            ssl3_send_alert(ssl, 2, 10);
            ERR_put_error(20, 135, 232, 0, 0);
            goto err;
        }
    }

    body = cursor = ssl->init_buf->data;

    if ((ca_stack = sk_new((s32)ssl3_ca_name_compare)) == 0) {
        ERR_put_error(20, 135, 33, 0, 0);
        goto err;
    }

    ctype_num = *(cursor++);
    if (ctype_num > 7) {
        ctype_num = 7;
    }
    for (i = 0; i < ctype_num; i++) {
        ssl->s3->ctype[i] = cursor[i];
    }
    cursor += ctype_num;

    list_length = (cursor[0] << 8) | cursor[1];
    cursor += 2;

    if ((list_length + ctype_num + 2 + 1) != message_length) {
        ssl3_send_alert(ssl, 2, 50);
        ERR_put_error(20, 135, 159, 0, 0);
        goto err;
    }

    for (names_read = 0; names_read < list_length;) {
        length = (((u32)cursor[0]) << 8) | ((u32)cursor[1]);
        cursor += 2;
        if ((length + names_read + 2) > list_length) {
            if (ssl->options & 0x20000000) {
                goto cont;
            }
            ssl3_send_alert(ssl, 2, 50);
            ERR_put_error(20, 135, 132, 0, 0);
            goto err;
        }

        name_cursor = cursor;

        if ((ca_name = ssl_dispatch_name_decode(0, &name_cursor, length)) == 0) {
            if (ssl->options & 0x20000000) {
                goto cont;
            } else {
                ssl3_send_alert(ssl, 2, 50);
                ERR_put_error(20, 135, 0x80D, 0, 0);
                goto err;
            }
        }

        if (name_cursor != (cursor + length)) {
            ssl3_send_alert(ssl, 2, 50);
            ERR_put_error(20, 135, 131, 0, 0);
            goto err;
        }
        if (!sk_push(ca_stack, ca_name)) {
            ERR_put_error(20, 135, 33, 0, 0);
            goto err;
        }

        cursor += length;
        names_read += length + 2;
    }

    if (0) {
cont:
        err_clear_error();
    }

    ssl->s3->cert_req = 1;
    ssl->s3->ctype_num = ctype_num;
    if (ssl->s3->ca_names != 0) {
        sk_pop_free(ssl->s3->ca_names, ssl_dispatch_name_free);
    }
    ssl->s3->ca_names = ca_stack;
    ca_stack = 0;

    ret = 1;
err:
    if (ca_stack != 0) {
        sk_pop_free(ca_stack, ssl_dispatch_name_free);
    }
    return ret;
}
/* localdecomp:end func_L39_004C7CD0 */
