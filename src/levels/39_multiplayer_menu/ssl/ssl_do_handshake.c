#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C4B30 */
typedef struct SslHandshakeConnection SslHandshakeConnection;
typedef struct {
    char _p0[0x2C];
    s32 (*check_renegotiate)(SslHandshakeConnection *);
} SslHandshakeMethod;
struct SslHandshakeConnection {
    char _p0[0x8];
    SslHandshakeMethod *method;
    char _pC[0x20 - 0xC];
    s32 (*handshake)(SslHandshakeConnection *);
};

extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 SSL_state(SslHandshakeConnection *);

/* ssl_do_handshake: Check for renegotiation on ssl and run its handshake if needed. Return 1
 * when ready or the handshake status. */
s32 ssl_do_handshake(SslHandshakeConnection *ssl) {
    s32 ret = 1;

    if (ssl->handshake == 0) {
        ERR_put_error(0x14, 0xB4, 0x90, 0, 0);
        return -1;
    }
    ssl->method->check_renegotiate(ssl);
    if ((SSL_state(ssl) & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        ret = ssl->handshake(ssl);
    }
    return ret;
}
/* localdecomp:end func_L39_004C4B30 */

/* localdecomp:start func_L39_004C4BD0 */
typedef struct SslConnectState {
    char _p0[0x20];
    void (*handshake)(void);
    s32 server;
    s32 _p28;
    s32 shutdown;
    s32 state;
} SslConnectState;

extern void SSL_connect(void);
extern s32 SSL_clear(SslConnectState *, s32);

/* ssl_set_connect_state: Reset ssl for an outgoing client handshake. */
void ssl_set_connect_state(SslConnectState *ssl) {
    ssl->state = 0x5000;
    ssl->handshake = SSL_connect;
    ssl->server = 0;
    ssl->shutdown = 0;
    SSL_clear(ssl, 0);
}
/* localdecomp:end func_L39_004C4BD0 */

/* localdecomp:start func_L39_004C4BF8 */
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_undefined_function: Report an unsupported SSL operation and return zero. */
s32 ssl_undefined_function() {
    ERR_put_error(0x14, 0xC6, 0x22, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C4BF8 */

/* localdecomp:start func_L39_004C4C28 */
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_unimplemented_method: Queue the method error at the second SSL fallback entry and return
 * zero. */
s32 ssl_unimplemented_method(void) {
    ERR_put_error(0x14, 0xA1, 0x22, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C4C28 */

/* localdecomp:start func_L39_004C4C58 */
extern char ssl_tls1_label[];
extern char ssl_ssl3_label[];
extern char ssl_ssl2_label[];
extern char ssl_unknown_version_label[];

/* ssl_version_string: Return the protocol label for ssl or the unknown-version string. */
char *ssl_version_string(s32 *ssl) {
    s32 version = *ssl;

    if (version == 0x301) {
        return ssl_tls1_label;
    }
    if (version == 0x300) {
        return ssl_ssl3_label;
    }
    if (version == 2) {
        return ssl_ssl2_label;
    }
    return ssl_unknown_version_label;
}
/* localdecomp:end func_L39_004C4C58 */

/* localdecomp:start func_L39_004C4CA8 */
typedef struct SslCipherContextSet SslCipherContextSet;
struct SslCipherContextSet {
    SslCipherContextSet *digest_size;
    SslCipherContextSet *digest;
    SslCipherContextSet *cipher;
};
typedef struct {
    char _p0[0x68];
    SslCipherContextSet read;
    SslCipherContextSet write;
    void (*free_digest)(void *);
} SslCipherContexts;

extern void evp_cipher_ctx_free(void *);

/* ssl_clear_cipher_contexts: Release the read and write cipher and digest contexts of ssl. */
void ssl_clear_cipher_contexts(SslCipherContexts *ssl) {
    SslCipherContextSet *directions[2];
    s32 i;

    directions[0] = &ssl->read;
    directions[1] = &ssl->write;
    for (i = 0; i < 2; i++) {
        if (directions[i]->cipher != 0) {
            evp_cipher_ctx_free(directions[i]->cipher);
            directions[i]->cipher = 0;
        }
        if (directions[i]->digest != 0) {
            ssl->free_digest(directions[i]->digest);
            directions[i]->digest = 0;
            directions[i]->digest_size = 0;
        }
    }
}
/* localdecomp:end func_L39_004C4CA8 */

/* localdecomp:start func_L39_004C4D48 */
typedef struct {
    char _p0[0x10];
    void *write_bio;
    void *buffer_bio;
} SslBufferedTransport;

extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *bio_buffer_method(void);
extern void *bio_new(s32);
extern void *bio_pop(void *);
extern void *bio_push(void *, void *);
extern s32 bio_ctrl(void *, s32, s32, s32);
extern s32 bio_int_ctrl(void *, s32, s32, s32);

/* ssl_init_buffering: Prepare the write buffer BIO for ssl and push it when attach is set.
 * Return 1 on success or zero. */
s32 ssl_init_buffering(SslBufferedTransport *ssl, s32 attach) {
    void *buffer;

    if (ssl->buffer_bio == 0) {
        buffer = bio_new((s32)bio_buffer_method());
        if (buffer == 0) {
            return 0;
        }
        ssl->buffer_bio = buffer;
    } else {
        buffer = ssl->buffer_bio;
        if (buffer == ssl->write_bio) {
            ssl->write_bio = bio_pop(buffer);
        }
    }
    bio_ctrl(buffer, 1, 0, 0);
    if (bio_int_ctrl(buffer, 0x75, 0x800, 1) == 0 && bio_int_ctrl(buffer, 0x75, 1, 0) == 0) {
        ERR_put_error(0x14, 0xB8, 0x807, 0, 0);
        return 0;
    }
    if (attach != 0) {
        if (ssl->write_bio != buffer) {
            ssl->write_bio = bio_push(buffer, ssl->write_bio);
        }
    } else if (ssl->write_bio == buffer) {
        ssl->write_bio = bio_pop(buffer);
    }
    return 1;
}
/* localdecomp:end func_L39_004C4D48 */

/* localdecomp:start func_L39_004C4E68 */
typedef struct {
    char _p0[0x10];
    void *write_bio;
    void *buffer_bio;
} SslFreeBufferingView_004C4E68;

extern void *bio_pop(void *);
extern void bio_free(void *);

/* ssl_free_buffering: Detach and free the buffering BIO of connection while retaining its
 * underlying transport. */
void ssl_free_buffering(void *connection) {
    SslFreeBufferingView_004C4E68 *ssl = connection;
    void *buffer;

    if (ssl->buffer_bio != 0) {
        if (ssl->buffer_bio == ssl->write_bio) {
            buffer = bio_pop(ssl->buffer_bio);
            if (buffer != 0) {
                ssl->write_bio = buffer;
            }
        }
        bio_free(ssl->buffer_bio);
        ssl->buffer_bio = 0;
    }
}
/* localdecomp:end func_L39_004C4E68 */
