#include "common.h"

/* localdecomp:start func_L39_004C4270 */
typedef struct {
    char _p0[0x38];
    void *(*decode)(u8 *);
    s32 (*encode)(void *, void *);
} SslDecodeCipherListView_004C4270;
typedef struct {
    char _p0[8];
    SslDecodeCipherListView_004C4270 *method;
} SslDecodeCipherListView2_004C4270;
extern void func_L39_004BC6C8(s32, s32, s32, void *, s32);
extern void *func_L39_004CC228(void *);
extern void func_L39_004CC440(void *);
extern s32 func_L39_004CC3E0(void *, void *);
extern void func_L39_004CC538(void *);

/* ssl_decode_cipher_list: Decode len bytes at cursor using the ssl method. Reuse the output list
 * if supplied. Return the list or null. */
void *func_L39_004C4270(SslDecodeCipherListView2_004C4270 *ssl, u8 *cursor, s32 len, void **output) {
    s32 width, offset;
    void *list;
    void *cipher;

    width = ssl->method->encode(0, 0);
    if (len % width != 0) {
        func_L39_004BC6C8(0x14, 0xA2, 0x97, 0, 0);
        return 0;
    }
    if (output == 0 || *output == 0) {
        list = func_L39_004CC228(0);
    } else {
        list = *output;
        func_L39_004CC440(list);
    }
    for (offset = 0; offset < len; offset += width) {
        cipher = ssl->method->decode(cursor);
        cursor += width;
        if (cipher != 0 && func_L39_004CC3E0(list, cipher) == 0) {
            func_L39_004BC6C8(0x14, 0xA2, 0x21, 0, 0);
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
    func_L39_004CC538(list);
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
} SslMethod_004C43D8;
typedef struct {
    SslMethod_004C43D8 *method;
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
} SslContext_004C43D8;
typedef struct {
    char _p0[0x8];
    s32 ctx_class;
} CryptoGlobals_004C43D8;

extern char D_L39_004EC800[];
extern char D_L39_004EC830[];
extern char D_L39_00475B80[];
extern char D_L39_00475BB0[];
extern char D_L39_00475BC0[];
extern char D_L39_00475BD0[];
extern char D_L39_00475BE0[];
extern CryptoGlobals_004C43D8 *func_L39_004CBF60(void);
extern void func_L39_004BC6C8(s32, s32, s32, void *, s32);
extern void *func_L39_004CC228(void *);
extern void *func_L39_004BEED8(s32);
extern void * func_0011D534(void *, s32, s32);
extern s32 func_L39_004C3428(void);
extern s32 func_L39_004BCA88(void *, void *);
extern s32 func_L39_004BC090(void);
extern s32 func_L39_004EC768(void);
extern void func_L39_004CA5D0(SslMethod_004C43D8 *, s32 **, s32 *, char *);
extern s32 func_L01_00353880(char *);
extern s32 func_L39_004C4F30(s32);
extern void func_L39_004DEF48(s32, SslContext_004C43D8 *, void *);
extern void func_L39_004C46A8(SslContext_004C43D8 *);

/* ssl_ctx_new: Create an SSL context for method with a session cache, verification store and
 * default ciphers. Return null on failure. */
SslContext_004C43D8 *func_L39_004C43D8(SslMethod_004C43D8 *method) {
    SslContext_004C43D8 *ctx;
    s32 ex_class;

    ex_class = func_L39_004CBF60()->ctx_class;
    if (method == 0) {
        func_L39_004BC6C8(0x14, 0xA8, 0xC4, 0, 0);
        return 0;
    }
    ctx = func_L39_004BEED8(sizeof(SslContext_004C43D8));
    if (ctx == 0) {
        goto fail;
    }
    func_0011D534(ctx, 0, sizeof(SslContext_004C43D8));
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
    func_0011D534(ctx->stats, 0, sizeof(ctx->stats));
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
    if ((ctx->cert = func_L39_004C3428()) == 0) {
        goto fail;
    }
    ctx->password_callback = 0;
    ctx->password_arg = 0;
    if ((ctx->sessions = func_L39_004BCA88(D_L39_004EC800, D_L39_004EC830)) == 0) {
        goto fail;
    }
    if ((ctx->cert_store = func_L39_004BC090()) != 0) {
        if (func_L39_004EC768() < 0) {
            func_L39_004BC6C8(0x14, 0xA8, 0x10D, 0, 0);
            goto fail;
        }
    }
    func_L39_004CA5D0(ctx->method, &ctx->ciphers, &ctx->sorted_ciphers, D_L39_00475B80);
    if (ctx->ciphers == 0 || *ctx->ciphers <= 0) {
        func_L39_004BC6C8(0x14, 0xA8, 0xA1, 0, 0);
        goto cleanup;
    }
    if ((ctx->cert_digest = func_L01_00353880(D_L39_00475BB0)) == 0) {
        func_L39_004BC6C8(0x14, 0xA8, 0xF1, 0, 0);
        goto cleanup;
    }
    if ((ctx->md5 = func_L01_00353880(D_L39_00475BC0)) == 0) {
        func_L39_004BC6C8(0x14, 0xA8, 0xF2, 0, 0);
        goto cleanup;
    }
    if ((ctx->sha1 = func_L01_00353880(D_L39_00475BD0)) == 0) {
        func_L39_004BC6C8(0x14, 0xA8, 0xF3, 0, 0);
        goto cleanup;
    }
    if (func_L39_004C4F30(2)) {
        if ((ctx->extra_digest = func_L01_00353880(D_L39_00475BE0)) == 0) {
            func_L39_004BC6C8(0x14, 0xA8, 0x44E, 0, 0);
            goto cleanup;
        }
    } else {
        ctx->extra_digest = 0;
    }
    if ((ctx->ca_names = func_L39_004CC228(0)) == 0) {
        goto fail;
    }
    func_L39_004DEF48(ex_class, ctx, ctx->extra_data);
    ctx->max_read = 0x1000;
    ctx->max_write = 0x4000;
    ctx->extra_certs = 0;
    return ctx;
fail:
    func_L39_004BC6C8(0x14, 0xA8, 0x21, 0, 0);
cleanup:
    if (ctx != 0) {
        func_L39_004C46A8(ctx);
    }
    return 0;
}
/* localdecomp:end func_L39_004C43D8 */

/* localdecomp:start func_L39_004C46A8 */
/* OpenSSL SSL_CTX_free (ssl_lib.c); the ex_data method comes from SSL-C's global context */
extern char D_L39_00475BF0[];
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004DEE70(s32, void *, void *);
extern void func_L39_004CBCF0();
extern void func_L39_004BCBB0(void *);
extern void func_L39_004BC0D8(void *);
extern void func_L39_004CC538(void *);
extern void func_L39_004C3498(void *);
extern void func_L39_004CC510(void *, void *);
extern void func_L39_004BBE28();
extern void func_L39_004BBBA0();
extern void func_L39_004BEF28(void *);

/* SSL_CTX_free: Release ctx and free its cache, certificates and auxiliary lists when the
 * reference count reaches zero. */
void func_L39_004C46A8(SslContext_004C43D8 *ctx) {
    s32 references;
    s32 ex_class;

    ex_class = func_L39_004CBF60()->ctx_class;
    if (ctx == 0) {
        return;
    }
    references = func_L39_004BECF0(&ctx->references, -1, 0xC, D_L39_00475BF0, 0x5D5);
    if (references > 0) {
        return;
    }
    func_L39_004DEE70(ex_class, ctx, ctx->extra_data);
    if (ctx->sessions != 0) {
        func_L39_004CBCF0(ctx, 0);
        func_L39_004BCBB0((void *)ctx->sessions);
    }
    if (ctx->cert_store != 0) {
        func_L39_004BC0D8((void *)ctx->cert_store);
    }
    if (ctx->ciphers != 0) {
        func_L39_004CC538(ctx->ciphers);
    }
    if (ctx->sorted_ciphers != 0) {
        func_L39_004CC538((void *)ctx->sorted_ciphers);
    }
    if (ctx->cert != 0) {
        func_L39_004C3498((void *)ctx->cert);
    }
    if (ctx->ca_names != 0) {
        func_L39_004CC510(ctx->ca_names, func_L39_004BBE28);
    }
    if (ctx->extra_certs != 0) {
        func_L39_004CC510((void *)ctx->extra_certs, func_L39_004BBBA0);
    }
    func_L39_004BEF28(ctx);
}
/* localdecomp:end func_L39_004C46A8 */

/* localdecomp:start func_L39_004C47C0 */
typedef struct SslCtxSetCertVerifierView_004C47C0 {
    char _p0[0x98];
    s32 app_verify;
    s32 app_arg;
} SslCtxSetCertVerifierView_004C47C0;

/* ssl_ctx_set_cert_verifier: Install the application chain verification callback and argument on
 * ctx. */
void func_L39_004C47C0(SslCtxSetCertVerifierView_004C47C0 *ctx, s32 callback, s32 argument) {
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
} SslCtxSetVerifyView_004C47D0;

extern void func_L39_004BC120(void *, s32);

/* ssl_ctx_set_verify: Set verification mode and callback on ctx and forward the callback to its
 * certificate store. */
void func_L39_004C47D0(SslCtxSetVerifyView_004C47D0 *ctx, s32 mode, s32 callback) {
    ctx->verify_mode = mode;
    ctx->verify_callback = callback;
    if (ctx->cert_store != 0) {
        func_L39_004BC120(ctx->cert_store, callback);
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
} SslUpdateCacheView_004C47F8;
typedef struct {
    char _p0[0x44];
    s32 id_length;
    char _p48[0x98 - 0x48];
    s32 references;
} Sess_004C47F8;
typedef struct {
    char _p0[0x5C];
    s32 hit;
    char _p60[0xB0 - 0x60];
    Sess_004C47F8 *session;
    char _pB4[0xDC - 0xB4];
    SslUpdateCacheView_004C47F8 *ctx;
} SslUpdateCacheView2_004C47F8;

extern char D_L39_00475C08[];
extern s32 func_L39_004CB8D0(SslUpdateCacheView_004C47F8 *, Sess_004C47F8 *);
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004CBB38();
extern void func_L39_004CBCF0(SslUpdateCacheView_004C47F8 *, s32);

/* ssl_update_cache: Cache a newly negotiated session for mode, notify its owner and periodically
 * flush the cache of ssl. */
void func_L39_004C47F8(SslUpdateCacheView2_004C47F8 *ssl, s32 mode) {
    s32 cache_mode;

    if (ssl->session->id_length == 0) {
        return;
    }
    if ((ssl->ctx->cache_mode & mode) && !ssl->hit && func_L39_004CB8D0(ssl->ctx, ssl->session)
        && ssl->ctx->new_session != 0) {
        func_L39_004BECF0(&ssl->session->references, 1, 0xE, D_L39_00475C08, 0x71F);
        if (!ssl->ctx->new_session(ssl, ssl->session)) {
            func_L39_004CBB38(ssl->session);
        }
    }
    cache_mode = ssl->ctx->cache_mode;
    /* Bit 7 suppresses the periodic session cache sweep. */
    if (!(cache_mode & 0x80) && (cache_mode & mode) == mode) {
        if ((((mode & 1) ? ssl->ctx->connect_good : ssl->ctx->accept_good) & 0xFF) == 0xFF) {
            func_L39_004CBCF0(ssl->ctx, 1);
        }
    }
}
/* localdecomp:end func_L39_004C47F8 */

/* localdecomp:start func_L39_004C4908 */
typedef struct SslSwitchMethodView_004C4908 {
    s32 id;
    s32 (*create)(void *);
    void (*clear)(void *);
    void (*destroy)(void *);
} SslSwitchMethodView_004C4908;
typedef struct {
    char _p0[8];
    SslSwitchMethodView_004C4908 *method;
} SslSwitchMethodView2_004C4908;

/* ssl_switch_method: Switch ssl to method and recreate state if the version changes. Return the
 * initialization result. */
s32 func_L39_004C4908(SslSwitchMethodView2_004C4908 *ssl, SslSwitchMethodView_004C4908 *method) {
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
} SslGetErrorView_004C4998;
typedef struct {
    s32 version;
    char _p4[0x2C - 0x4];
    s32 shutdown;
    char _p30[0x54 - 0x30];
    SslGetErrorView_004C4998 *ssl3;
} SslGetErrorView2_004C4998;

extern unsigned long func_L39_004DE120(void);
extern s32 func_L39_004C4EF0(void *);
extern s32 func_L39_004EC7B8(void *);
extern s32 func_L39_004EC7C0(void *);
extern s32 func_L39_004BB450(void *);
extern s32 func_L39_004BB460(void *);
extern s32 func_L39_004BB470(void *);
extern s32 func_L39_004DB038(void *);

/* SSL_get_error: Classify result for ssl using the error queue, BIO retry flags and close
 * indication. Return the SSL error code. */
s32 func_L39_004C4998(SslGetErrorView2_004C4998 *ssl, s32 result) {
    s32 reason;
    unsigned long error;
    void *bio;

    if (result > 0) {
        return 0;
    }
    error = func_L39_004DE120();
    if (error != 0) {
        if ((s32)((error >> 24) & 0xFF) == 2) {
            return 5;
        } else {
            return 1;
        }
    }
    if (result < 0 && func_L39_004C4EF0(ssl) == 3) {
        bio = (void *)func_L39_004EC7B8(ssl);
        if (func_L39_004BB450(bio)) {
            return 2;
        } else if (func_L39_004BB460(bio)) {
            return 3;
        } else if (func_L39_004BB470(bio)) {
            reason = func_L39_004DB038(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (result < 0 && func_L39_004C4EF0(ssl) == 2) {
        bio = (void *)func_L39_004EC7C0(ssl);
        if (func_L39_004BB460(bio)) {
            return 3;
        } else if (func_L39_004BB450(bio)) {
            return 2;
        } else if (func_L39_004BB470(bio)) {
            reason = func_L39_004DB038(bio);
            if (reason == 2) {
                return 7;
            } else {
                return 5;
            }
        }
    }
    if (result < 0 && func_L39_004C4EF0(ssl) == 4) {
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
