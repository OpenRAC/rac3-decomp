#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004C4270 */
typedef struct {
    char _p0[0x38];
    void *(*decode)(u8 *);
    s32 (*encode)(void *, void *);
} SslCipherCodec;
typedef struct {
    char _p0[8];
    SslCipherCodec *method;
} SslCipherCodecSsl;
extern void ERR_put_error(s32, s32, s32, void *, s32);
extern void *sk_new(void *);
extern void sk_zero(void *);
extern s32 sk_push(void *, void *);
extern void sk_free(void *);

/* ssl_decode_cipher_list: Decode len bytes at cursor using the ssl method. Reuse the output list
 * if supplied. Return the list or null. */
void *ssl_decode_cipher_list(SslCipherCodecSsl *ssl, u8 *cursor, s32 len, void **output) {
    s32 width, offset;
    void *list;
    void *cipher;

    width = ssl->method->encode(0, 0);
    if (len % width != 0) {
        ERR_put_error(0x14, 0xA2, 0x97, 0, 0);
        return 0;
    }
    if (output == 0 || *output == 0) {
        list = sk_new(0);
    } else {
        list = *output;
        sk_zero(list);
    }
    for (offset = 0; offset < len; offset += width) {
        cipher = ssl->method->decode(cursor);
        cursor += width;
        if (cipher != 0 && sk_push(list, cipher) == 0) {
            ERR_put_error(0x14, 0xA2, 0x21, 0, 0);
            if (output != 0 && *output != 0) {
                goto fail;
            }
            goto err;
        }
    }
    if (output != 0) {
        *output = list;
    }
    return list;
err:
    sk_free(list);
fail:
    return 0;
}
/* localdecomp:end func_L39_004C4270 */

/* localdecomp:start func_L39_004C43D8 */
/* Best: ee29check.sh 155 diff, but all of it is one shifted instruction: retail loads arg0->f50
 * (lw $v0,0x50($s1)) after the first stores to p and leaves jalr with a nop delay slot; ours hoists
 * the load above the stores into the jalr delay. Everything else lines up (gotos fail/cleanup
 * are the original error-macro shape). Tried p->f0->f50, an s32 field with a cast (worse). */
typedef struct {
    char _p0[0x50];
    u64 (*default_timeout)(void);
} SslContextMethod;
typedef struct {
    SslContextMethod *method;
    char _p4[0x10 - 0x4];
    s32 *ciphers;
    s32 sorted_ciphers;
    s32 cert_store;
    s32 sessions;
    u64 cache_size;
    s32 cache_head;
    s32 cache_tail;
    s32 cache_mode;
    char _p34[0x38 - 0x34];
    u64 timeout;
    s32 new_session;
    s32 remove_session;
    s32 get_session;
    char stats[0x78 - 0x4C];
    s32 references;
    s32 info_callback;
    s32 message_callback;
    s32 message_arg;
    s32 io_callback;
    s32 io_arg;
    s32 verify_cb;
    s32 verify_arg;
    s32 app_verify;
    s32 app_arg;
    s32 cert;
    s32 read_ahead;
    s32 verify_depth;
    s32 verify_mode;
    s32 verify_callback;
    char _pB4[0xD8 - 0xB4];
    s32 password_callback;
    s32 password_arg;
    void *ca_names;
    char _pE4[0xF8 - 0xE4];
    char extra_data[0x100 - 0xF8];
    s32 cert_digest;
    s32 md5;
    s32 sha1;
    s32 extra_digest;
    s32 extra_certs;
    s32 max_write;
    s32 max_read;
    char _p11C[0x120 - 0x11C];
} SslContextRecord;
typedef struct {
    char _p0[0x8];
    s32 ctx_class;
} SslCryptoGlobals;

extern char D_L39_004EC800[];
extern char D_L39_004EC830[];
extern char ssl_default_cipher_rule[];
extern char ssl_ctx_cert_digest_name[];
extern char ssl_ctx_md5_name[];
extern char ssl_ctx_sha1_name[];
extern char ssl_ctx_extra_digest_name[];
extern SslCryptoGlobals *ssl_global_classes(void);
extern void ERR_put_error(s32, s32, s32, void *, s32);
extern void *sk_new(void *);
extern void *CRYPTO_malloc(s32);
extern void * mp_memset(void *, s32, s32);
extern s32 ssl_cert_new(void);
extern s32 lh_new(void *, void *);
extern s32 ssl_dispatch_store_new(void);
extern s32 ssl_get_ex_data_x509_store_ctx_idx(void);
extern void ssl_create_cipher_list(SslContextMethod *, s32 **, s32 *, char *);
extern s32 tyhrranoid_one_eyed_death_callback(char *);
extern s32 ssl_test_algorithms(s32);
extern void crypto_new_ex_data(s32, SslContextRecord *, void *);
extern void SSL_CTX_free(SslContextRecord *);

/* ssl_ctx_new: Create an SSL context for method with a session cache, verification store and
 * default ciphers. Return null on failure. */
SslContextRecord *ssl_ctx_new(SslContextMethod *method) {
    SslContextRecord *ctx;
    s32 ex_class;

    ex_class = ssl_global_classes()->ctx_class;
    if (method == 0) {
        ERR_put_error(0x14, 0xA8, 0xC4, 0, 0);
        return 0;
    }
    ctx = CRYPTO_malloc(sizeof(SslContextRecord));
    if (ctx == 0) {
        goto fail;
    }
    mp_memset(ctx, 0, sizeof(SslContextRecord));
    ctx->cache_mode = 2;
    ctx->cache_size = 0x5000;
    ctx->method = method;
    ctx->cert_store = 0;
    ctx->cache_head = 0;
    ctx->cache_tail = 0;
    ctx->timeout = ctx->method->default_timeout();
    ctx->new_session = 0;
    ctx->remove_session = 0;
    ctx->get_session = 0;
    mp_memset(ctx->stats, 0, sizeof(ctx->stats));
    ctx->info_callback = 0;
    ctx->message_callback = 0;
    ctx->message_arg = 0;
    ctx->io_callback = 0;
    ctx->io_arg = 0;
    ctx->verify_cb = 0;
    ctx->verify_arg = 0;
    ctx->app_verify = 0;
    ctx->app_arg = 0;
    ctx->read_ahead = 0;
    ctx->verify_mode = 0;
    ctx->verify_callback = 0;
    ctx->references = 1;
    ctx->verify_depth = -1;
    if ((ctx->cert = ssl_cert_new()) == 0) {
        goto fail;
    }
    ctx->password_callback = 0;
    ctx->password_arg = 0;
    if ((ctx->sessions = lh_new(D_L39_004EC800, D_L39_004EC830)) == 0) {
        goto fail;
    }
    if ((ctx->cert_store = ssl_dispatch_store_new()) != 0) {
        if (ssl_get_ex_data_x509_store_ctx_idx() < 0) {
            ERR_put_error(0x14, 0xA8, 0x10D, 0, 0);
            goto fail;
        }
    }
    ssl_create_cipher_list(ctx->method, &ctx->ciphers, &ctx->sorted_ciphers, ssl_default_cipher_rule);
    if (ctx->ciphers == 0 || *ctx->ciphers <= 0) {
        ERR_put_error(0x14, 0xA8, 0xA1, 0, 0);
        goto cleanup;
    }
    if ((ctx->cert_digest = tyhrranoid_one_eyed_death_callback(ssl_ctx_cert_digest_name)) == 0) {
        ERR_put_error(0x14, 0xA8, 0xF1, 0, 0);
        goto cleanup;
    }
    if ((ctx->md5 = tyhrranoid_one_eyed_death_callback(ssl_ctx_md5_name)) == 0) {
        ERR_put_error(0x14, 0xA8, 0xF2, 0, 0);
        goto cleanup;
    }
    if ((ctx->sha1 = tyhrranoid_one_eyed_death_callback(ssl_ctx_sha1_name)) == 0) {
        ERR_put_error(0x14, 0xA8, 0xF3, 0, 0);
        goto cleanup;
    }
    if (ssl_test_algorithms(2)) {
        if ((ctx->extra_digest = tyhrranoid_one_eyed_death_callback(ssl_ctx_extra_digest_name)) == 0) {
            ERR_put_error(0x14, 0xA8, 0x44E, 0, 0);
            goto cleanup;
        }
    } else {
        ctx->extra_digest = 0;
    }
    if ((ctx->ca_names = sk_new(0)) == 0) {
        goto fail;
    }
    crypto_new_ex_data(ex_class, ctx, ctx->extra_data);
    ctx->max_read = 0x1000;
    ctx->max_write = 0x4000;
    ctx->extra_certs = 0;
    return ctx;
fail:
    ERR_put_error(0x14, 0xA8, 0x21, 0, 0);
cleanup:
    if (ctx != 0) {
        SSL_CTX_free(ctx);
    }
    return 0;
}
/* localdecomp:end func_L39_004C43D8 */

/* localdecomp:start func_L39_004C46A8 */
/* OpenSSL SSL_CTX_free (ssl_lib.c); the ex_data method comes from SSL-C's global context */
extern char ssl_ctx_free_lock_source[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void crypto_free_ex_data(s32, void *, void *);
extern void ssl_ctx_flush_sessions();
extern void lh_free(void *);
extern void ssl_dispatch_store_free(void *);
extern void sk_free(void *);
extern void ssl_cert_free(void *);
extern void sk_pop_free(void *, void *);
extern void ssl_dispatch_name_free();
extern void ssl_dispatch_cert_free();
extern void CRYPTO_free(void *);

/* SSL_CTX_free: Release ctx and free its cache, certificates and auxiliary lists when the
 * reference count reaches zero. */
void SSL_CTX_free(SslContextRecord *ctx) {
    s32 references;
    s32 ex_class;

    ex_class = ssl_global_classes()->ctx_class;
    if (ctx == 0) {
        return;
    }
    references = crypto_add_lock(&ctx->references, -1, 0xC, ssl_ctx_free_lock_source, 0x5D5);
    if (references > 0) {
        return;
    }
    crypto_free_ex_data(ex_class, ctx, ctx->extra_data);
    if (ctx->sessions != 0) {
        ssl_ctx_flush_sessions(ctx, 0);
        lh_free((void *)ctx->sessions);
    }
    if (ctx->cert_store != 0) {
        ssl_dispatch_store_free((void *)ctx->cert_store);
    }
    if (ctx->ciphers != 0) {
        sk_free(ctx->ciphers);
    }
    if (ctx->sorted_ciphers != 0) {
        sk_free((void *)ctx->sorted_ciphers);
    }
    if (ctx->cert != 0) {
        ssl_cert_free((void *)ctx->cert);
    }
    if (ctx->ca_names != 0) {
        sk_pop_free(ctx->ca_names, ssl_dispatch_name_free);
    }
    if (ctx->extra_certs != 0) {
        sk_pop_free((void *)ctx->extra_certs, ssl_dispatch_cert_free);
    }
    CRYPTO_free(ctx);
}
/* localdecomp:end func_L39_004C46A8 */

/* localdecomp:start func_L39_004C47C0 */
typedef struct SslCtxCertVerifierFields {
    char _p0[0x98];
    s32 app_verify;
    s32 app_arg;
} SslCtxCertVerifierFields;

/* ssl_ctx_set_cert_verifier: Install the application chain verification callback and argument on
 * ctx. */
void ssl_ctx_set_cert_verifier(SslCtxCertVerifierFields *ctx, s32 callback, s32 argument) {
    ctx->app_verify = callback;
    ctx->app_arg = argument;
}
/* localdecomp:end func_L39_004C47C0 */

/* localdecomp:start func_L39_004C47D0 */
typedef struct {
    u8 _p0[0x18];
    void *cert_store;
    u8 _p1c[0xAC - 0x1C];
    s32 verify_mode;
    s32 verify_callback;
} SslCtxVerifyFields;

extern void ssl_dispatch_store_verify(void *, s32);

/* ssl_ctx_set_verify: Set verification mode and callback on ctx and forward the callback to its
 * certificate store. */
void ssl_ctx_set_verify(SslCtxVerifyFields *ctx, s32 mode, s32 callback) {
    ctx->verify_mode = mode;
    ctx->verify_callback = callback;
    if (ctx->cert_store != 0) {
        ssl_dispatch_store_verify(ctx->cert_store, callback);
    }
}
/* localdecomp:end func_L39_004C47D0 */

/* localdecomp:start func_L39_004C47F8 */
/* OpenSSL ssl_update_cache (ssl_lib.c) */
typedef struct {
    char _p0[0x30];
    s32 cache_mode;
    char _p34[0x40 - 0x34];
    s32 (*new_session)(void *, void *);
    char _p44[0x54 - 0x44];
    s32 connect_good;
    char _p58[0x60 - 0x58];
    s32 accept_good;
} SslCacheContext;
typedef struct {
    char _p0[0x44];
    s32 id_length;
    char _p48[0x98 - 0x48];
    s32 references;
} CachedSslSession;
typedef struct {
    char _p0[0x5C];
    s32 hit;
    char _p60[0xB0 - 0x60];
    CachedSslSession *session;
    char _pB4[0xDC - 0xB4];
    SslCacheContext *ctx;
} SslCacheSsl;

extern char ssl_cache_update_lock_source[];
extern s32 SSL_CTX_add_session(SslCacheContext *, CachedSslSession *);
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void SSL_SESSION_free();
extern void ssl_ctx_flush_sessions(SslCacheContext *, s32);

/* ssl_update_cache: Cache a newly negotiated session for mode, notify its owner and periodically
 * flush the cache of ssl. */
void ssl_update_cache(SslCacheSsl *ssl, s32 mode) {
    s32 cache_mode;

    if (ssl->session->id_length == 0) {
        return;
    }
    if ((ssl->ctx->cache_mode & mode) && !ssl->hit && SSL_CTX_add_session(ssl->ctx, ssl->session)
        && ssl->ctx->new_session != 0) {
        crypto_add_lock(&ssl->session->references, 1, 0xE, ssl_cache_update_lock_source, 0x71F);
        if (!ssl->ctx->new_session(ssl, ssl->session)) {
            SSL_SESSION_free(ssl->session);
        }
    }
    cache_mode = ssl->ctx->cache_mode;
    /* Bit 7 suppresses the periodic session cache sweep. */
    if (!(cache_mode & 0x80) && (cache_mode & mode) == mode) {
        if ((((mode & 1) ? ssl->ctx->connect_good : ssl->ctx->accept_good) & 0xFF) == 0xFF) {
            ssl_ctx_flush_sessions(ssl->ctx, 1);
        }
    }
}
/* localdecomp:end func_L39_004C47F8 */

/* localdecomp:start func_L39_004C4908 */
typedef struct SslSwitchMethodTable {
    s32 id;
    s32 (*create)(void *);
    void (*clear)(void *);
    void (*destroy)(void *);
} SslSwitchMethodTable;
typedef struct {
    char _p0[8];
    SslSwitchMethodTable *method;
} SslSwitchMethodSsl;

/* ssl_switch_method: Switch ssl to method and recreate state if the version changes. Return the
 * initialization result. */
s32 ssl_switch_method(SslSwitchMethodSsl *ssl, SslSwitchMethodTable *method) {
    s32 ret = 1;

    if (ssl->method != method) {
        if (ssl->method->id == method->id) {
            ssl->method = method;
        } else {
            ssl->method->destroy(ssl);
            ssl->method = method;
            ret = method->create(ssl);
        }
    }
    ssl->method->clear(ssl);
    return ret;
}
/* localdecomp:end func_L39_004C4908 */

/* localdecomp:start func_L39_004C4998 */
/* OpenSSL SSL_get_error (ssl_lib.c) */
typedef struct {
    char _p0[0x104];
    s32 warning_alert;
} SslGetErrorState;
typedef struct {
    s32 version;
    char _p4[0x2C - 0x4];
    s32 shutdown;
    char _p30[0x54 - 0x30];
    SslGetErrorState *ssl3;
} SslGetErrorSsl;

extern unsigned long err_peek_error(void);
extern s32 ssl_want(void *);
extern s32 ssl_get_rbio(void *);
extern s32 ssl_get_wbio(void *);
extern s32 bio_read_flag(void *);
extern s32 bio_write_flag(void *);
extern s32 bio_special_flag(void *);
extern s32 bio_retry_reason(void *);

/* SSL_get_error: Classify result for ssl using the error queue, BIO retry flags and close
 * indication. Return the SSL error code. */
s32 SSL_get_error(SslGetErrorSsl *ssl, s32 result) {
    s32 reason;
    unsigned long error;
    void *bio;

    if (result > 0) {
        return 0;
    }
    error = err_peek_error();
    if (error != 0) {
        if ((s32)((error >> 24) & 0xFF) == 2) {
            return 5;
        } else {
            return 1;
        }
    }
    if (result < 0 && ssl_want(ssl) == 3) {
        bio = (void *)ssl_get_rbio(ssl);
        if (bio_read_flag(bio)) {
            return 2;
        } else if (bio_write_flag(bio)) {
            return 3;
        } else if (bio_special_flag(bio)) {
            reason = bio_retry_reason(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (result < 0 && ssl_want(ssl) == 2) {
        bio = (void *)ssl_get_wbio(ssl);
        if (bio_write_flag(bio)) {
            return 3;
        } else if (bio_read_flag(bio)) {
            return 2;
        } else if (bio_special_flag(bio)) {
            reason = bio_retry_reason(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (result < 0 && ssl_want(ssl) == 4) {
        return 4;
    }
    if (result == 0) {
        if (ssl->version == 2) {
            return 6;
        } else {
            if ((ssl->shutdown & 2) && ssl->ssl3->warning_alert == 0) {
                return 6;
            }
        }
    }
    return 5;
}
/* localdecomp:end func_L39_004C4998 */
