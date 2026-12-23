#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004C36A8 */
/* OpenSSL's SSL_clear (ssl/ssl_lib.c), with an extra "keep the method" argument */
typedef struct SslClearMethod {
    s32 version;
    char _p4[0x8 - 0x4];
    void (*ssl_clear)(void *);
} SslClearMethod;
typedef struct SslClearContext {
    SslClearMethod *method;
    char _p4[0xA4 - 0x4];
    s32 read_ahead;
} SslClearContext;
typedef struct SslClearConnection {
    s32 version;
    s32 type;
    SslClearMethod *method;
    char _pC[0x18 - 0xC];
    s32 rwstate;
    char _p1C[0x20 - 0x1C];
    void *handshake_func;
    s32 server;
    char _p28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    char _p34[0x38 - 0x34];
    s32 rstate;
    void *init_buf;
    char _p40[0x58 - 0x40];
    s32 read_ahead;
    s32 hit;
    char _p60[0xB0 - 0x60];
    void *session;
    char _pB4[0xD4 - 0xB4];
    s32 error;
    char _pD8[0xDC - 0xD8];
    SslClearContext *ctx;
    char _pE0[0x108 - 0xE0];
    s32 first_packet;
    s32 client_version;
} SslClearConnection;

struct SslConnection;
struct SslFreeConnection;
struct SslAcceptConnection;
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl_clear_bad_session(struct SslFreeConnection *);
extern void SSL_SESSION_free(void *);
extern void buf_mem_free(void *);
extern void ssl_clear_cipher_contexts(struct SslFreeConnection *);
extern s32 SSL_accept(struct SslAcceptConnection *);
extern s32 ssl_switch_method(void *, SslClearMethod *);

/* SSL_clear: Reset connection for another handshake. A nonzero keep preserves the method. Return
 * 1 on success or zero. */
s32 SSL_clear(struct SslConnection *connection, s32 keep) {
    SslClearConnection *ssl = (SslClearConnection *)connection;

    if (ssl->method == 0) {
        ERR_put_error(0x14, 0xA5, 0xBC, 0, 0);
        return 0;
    }
    if (((s32 (*)(void *))ssl_clear_bad_session)(ssl)) {
        SSL_SESSION_free(ssl->session);
        ssl->session = 0;
    }
    ssl->error = 0;
    ssl->hit = 0;
    ssl->state = ssl->server ? 0x6000 : 0x5000;
    ssl->shutdown = 0;
    ssl->type = 0;
    ssl->version = ssl->method->version;
    ssl->client_version = ssl->version;
    ssl->rwstate = 1;
    ssl->rstate = 0xF0;
    ssl->read_ahead = ssl->ctx->read_ahead;
    if (ssl->init_buf != 0) {
        buf_mem_free(ssl->init_buf);
        ssl->init_buf = 0;
    }
    ssl_clear_cipher_contexts((struct SslFreeConnection *)ssl);
    ssl->first_packet = 0;
    if (!keep && (ssl->session == 0 || ssl->handshake_func == (void *)SSL_accept)) {
        if (!ssl_switch_method(ssl, ssl->ctx->method)) {
            return 0;
        }
    } else {
        ssl->method->ssl_clear(ssl);
    }
    return 1;
}
/* localdecomp:end func_L39_004C36A8 */

/* localdecomp:start func_L39_004C37E0 */
typedef struct {
    u8 b[32];
} SslSessionIdContext;
typedef struct SslConnection SslConnection;
typedef struct {
    char _p0[0x4];
    s32 (*create)(SslConnection *);
} SslMethod;
typedef struct {
    char _p0[0x10];
    void *accept;
} SslContextMethod;
typedef struct {
    SslContextMethod *method;
    char _p4[0x8 - 0x4];
    u64 options;
    char _p10[0x78 - 0x10];
    char references[0xA0 - 0x78];
    char *cert;
    char _pA4[0xA8 - 0xA4];
    s32 verify_depth;
    s32 verify_mode;
    s32 verify_callback;
    s32 session_id_context_len;
    SslSessionIdContext session_id_context;
} SslContext;
typedef struct {
    char _p0[0x114];
    s32 max_write;
    s32 max_read;
} SslContextLimits;
struct SslConnection {
    char _p0[0x8];
    SslMethod *method;
    char _pC[0x24 - 0xC];
    s32 server;
    char _p28[0x84 - 0x28];
    char *cert;
    s32 chain;
    s32 session_id_context_len;
    SslSessionIdContext session_id_context;
    char _pB0[0xB4 - 0xB0];
    s32 verify_mode;
    s32 verify_depth;
    s32 verify_callback;
    char _pC0[0xDC - 0xC0];
    SslContextLimits *ctx;
    char _pE0[0xE8 - 0xE0];
    u64 verify_result;
    char extra_data[0xFC - 0xF0];
    s32 references;
    u64 options;
    char _p108[0x110 - 0x108];
    s32 max_write;
    s32 max_read;
    char _p118[0x128 - 0x118];
    void *digest;
    char _p12C[0x130 - 0x12C];
};

extern char ssl_new_lock_source[];
extern s32 *ssl_global_classes(void);
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern void mp_memset(void *, s32, s32);
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void *evp_md_ctx_new(void);
extern void evp_md_ctx_free(void *);
extern void SSL_CTX_free(SslContext *);
extern s32 ssl_undefined_function();
extern s32 SSL_clear(SslConnection *, s32);
extern void crypto_new_ex_data(s32, SslConnection *, void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_new: Create a connection from context with shared certificates and private method state.
 * Return the connection or null. */
SslConnection *ssl_connection_new(SslContext *context) {
    SslConnection *ssl;
    s32 ex_class;
    SslContextLimits *defaults;
    void *digest;

    ex_class = *ssl_global_classes();
    if (context == 0) {
        ERR_put_error(0x14, 0xBA, 0xC3, 0, 0);
        return 0;
    }
    if (context->method == 0) {
        ERR_put_error(0x14, 0xBA, 0xE4, 0, 0);
        return 0;
    }
    ssl = CRYPTO_malloc(sizeof(SslConnection));
    if (ssl != 0) {
        mp_memset(ssl, 0, sizeof(SslConnection));
        /* The connection shares the context certificate until it installs its own. */
        if (context->cert != 0) {
            crypto_add_lock(context->cert + 0x6C, 1, 0xD, ssl_new_lock_source, 0x121);
            ssl->cert = context->cert;
        } else {
            ssl->cert = 0;
        }
        ssl->session_id_context_len = context->session_id_context_len;
        ssl->session_id_context = context->session_id_context;
        ssl->verify_mode = context->verify_mode;
        ssl->verify_depth = context->verify_depth;
        ssl->verify_callback = context->verify_callback;
        crypto_add_lock(context->references, 1, 0xC, ssl_new_lock_source, 0x12C);
        ssl->ctx = (SslContextLimits *)context;
        ssl->verify_result = 0;
        ssl->method = (SslMethod *)context->method;
        digest = evp_md_ctx_new();
        ssl->digest = digest;
        if (digest == 0 || ssl->method->create(ssl) == 0) {
            if (ssl->digest != 0) {
                evp_md_ctx_free(ssl->digest);
            }
            SSL_CTX_free(context);
            CRYPTO_free(ssl);
            ERR_put_error(0x14, 0xBA, 0x21, 0, 0);
            return 0;
        }
        ssl->references = 1;
        ssl->server = context->method->accept != ssl_undefined_function;
        ssl->options = context->options;
        defaults = ssl->ctx;
        ssl->max_read = defaults->max_read;
        ssl->max_write = defaults->max_write;
        ssl->chain = 0;
        SSL_clear(ssl, 1);
        crypto_new_ex_data(ex_class, ssl, ssl->extra_data);
        return ssl;
    }
    ERR_put_error(0x14, 0xBA, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C37E0 */

/* localdecomp:start func_L39_004C39F8 */
typedef struct SslFreeConnection SslFreeConnection;
typedef struct {
    char _p0[0xC];
    void (*destroy)(SslFreeConnection *);
} SslFreeMethod;
struct SslFreeConnection {
    char _p0[0x8];
    SslFreeMethod *method;
    void *read_bio;
    void *write_bio;
    void *buffer_bio;
    char _p18[0x3C - 0x18];
    void *init_buf;
    char _p40[0x60 - 0x40];
    void *ciphers;
    void *sorted_ciphers;
    char _p68[0x84 - 0x68];
    void *cert;
    void *chain;
    char _p8C[0xB0 - 0x8C];
    void *session;
    char _pB4[0xDC - 0xB4];
    void *ctx;
    char _pE0[0xF0 - 0xE0];
    char extra_data[0xF8 - 0xF0];
    void *ca_names;
    s32 references;
    char _p100[0x128 - 0x100];
    void *digest;
};

extern char ssl_free_lock_source[];
extern void crypto_free_ex_data(s32, void *, void *);
extern void *bio_pop(void *);
extern void bio_free(void *);
extern void bio_free_all(void *);
extern void buf_mem_free(void *);
extern void sk_free(void *);
extern void ssl_clear_bad_session(SslFreeConnection *);
extern void SSL_SESSION_free(void *);
extern void ssl_clear_cipher_contexts(SslFreeConnection *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_name_free(void *);
extern void sk_pop_free(void *, void (*)(void *));
extern void ssl_cert_free(void *);

/* ssl_free: Drop the reference to ssl. Release its BIOs, session, certificates and method state
 * on the last reference. */
void ssl_connection_free(SslFreeConnection *ssl) {
    s32 ex_class;

    ex_class = *ssl_global_classes();
    if (crypto_add_lock(&ssl->references, -1, 0xF, ssl_free_lock_source, 0x160) > 0) {
        return;
    }
    crypto_free_ex_data(ex_class, ssl, ssl->extra_data);
    if (ssl->buffer_bio != 0) {
        if (ssl->buffer_bio == ssl->write_bio) {
            ssl->write_bio = bio_pop(ssl->write_bio);
        }
        bio_free(ssl->buffer_bio);
        ssl->buffer_bio = 0;
    }
    if (ssl->read_bio != 0) {
        bio_free_all(ssl->read_bio);
    }
    if (ssl->write_bio != 0 && ssl->write_bio != ssl->read_bio) {
        bio_free_all(ssl->write_bio);
    }
    if (ssl->init_buf != 0) {
        buf_mem_free(ssl->init_buf);
    }
    if (ssl->ciphers != 0) {
        sk_free(ssl->ciphers);
    }
    if (ssl->sorted_ciphers != 0) {
        sk_free(ssl->sorted_ciphers);
    }
    if (ssl->session != 0) {
        ssl_clear_bad_session(ssl);
        SSL_SESSION_free(ssl->session);
    }
    ssl_clear_cipher_contexts(ssl);
    if (ssl->chain != 0) {
        sk_pop_free(ssl->chain, ssl_dispatch_cert_free);
    }
    if (ssl->cert != 0) {
        ssl_cert_free(ssl->cert);
    }
    if (ssl->digest != 0) {
        evp_md_ctx_free(ssl->digest);
    }
    if (ssl->ctx != 0) {
        SSL_CTX_free(ssl->ctx);
    }
    if (ssl->ca_names != 0) {
        sk_pop_free(ssl->ca_names, ssl_dispatch_name_free);
    }
    if (ssl->method != 0) {
        ssl->method->destroy(ssl);
    }
    CRYPTO_free(ssl);
}
/* localdecomp:end func_L39_004C39F8 */

/* localdecomp:start func_L39_004C3BB8 */
/* OpenSSL's SSL_set_bio (ssl/ssl_lib.c) */
typedef struct SslBioLink {
    char _p0[0x24];
    struct SslBioLink *next_bio;
} SslBioLink;

typedef struct {
    char _p0[0xC];
    SslBioLink *rbio;
    SslBioLink *wbio;
    SslBioLink *bbio;
} SslSetBioConnection;

/* SSL_set_bio: Replace the read and write BIOs of ssl with rbio and wbio. Release displaced BIOs
 * only once. */
void SSL_set_bio(SslSetBioConnection *ssl, SslBioLink *rbio, SslBioLink *wbio) {
    if (ssl->bbio != 0) {
        if (ssl->wbio == ssl->bbio) {
            ssl->wbio = ssl->wbio->next_bio;
            ssl->bbio->next_bio = 0;
        }
    }
    if (ssl->rbio != 0 && ssl->rbio != rbio) {
        bio_free_all(ssl->rbio);
    }
    if (ssl->wbio != 0 && ssl->wbio != wbio && ssl->rbio != ssl->wbio) {
        bio_free_all(ssl->wbio);
    }
    ssl->rbio = rbio;
    ssl->wbio = wbio;
}
/* localdecomp:end func_L39_004C3BB8 */

/* localdecomp:start func_L39_004C3C60 */
/* OpenSSL ssl_lib.c's SSL_accept shape: reset with `SSL_clear`(s, 0) unless a handshake is under way, then call the method's entry */
typedef struct SslAcceptConnection SslAcceptConnection;
typedef struct {
    char _p0[0x10];
    s32 (*ssl_accept)(SslAcceptConnection *);
} SslAcceptMethod;
struct SslAcceptConnection {
    char _p0[0x8];
    SslAcceptMethod *method;
};

extern s32 SSL_state(void *);

/* SSL_accept: Prepare ssl for the server role and return the method's accept result. */
s32 SSL_accept(SslAcceptConnection *ssl) {
    if (!(SSL_state(ssl) & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        SSL_clear((SslConnection *)ssl, 0);
    }
    return ssl->method->ssl_accept(ssl);
}
/* localdecomp:end func_L39_004C3C60 */

/* localdecomp:start func_L39_004C3CC0 */
/* OpenSSL ssl_lib.c's SSL_connect shape: reset with `SSL_clear`(s, 0) unless a handshake is under way, then call the method's entry */
typedef struct SslConnectConnection SslConnectConnection;
typedef struct {
    char _p0[0x14];
    s32 (*ssl_connect)(SslConnectConnection *);
} SslConnectMethod;
struct SslConnectConnection {
    char _p0[0x8];
    SslConnectMethod *method;
};

extern s32 SSL_state(void *);

/* SSL_connect: Prepare ssl for the client role and return the method's connect result. */
s32 SSL_connect(SslConnectConnection *ssl) {
    if (!(SSL_state(ssl) & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        SSL_clear((SslConnection *)ssl, 0);
    }
    return ssl->method->ssl_connect(ssl);
}
/* localdecomp:end func_L39_004C3CC0 */
