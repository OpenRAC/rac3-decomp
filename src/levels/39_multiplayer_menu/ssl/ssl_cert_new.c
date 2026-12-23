#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004C3428 */
s32 mp_memset();
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
void *CRYPTO_malloc(s32);

/* ssl_cert_new: Allocate a zeroed certificate container with its first key slot active and one
 * reference. Return null on failure. */
void *ssl_cert_new(void) {
    void *cert;
    cert = CRYPTO_malloc(0x70);
    if (cert == 0) {
        ERR_put_error(0x14, 0xA3, 0x21, 0, 0);
        return 0;
    }
    mp_memset(cert, 0, 0x70);
    *(void **)((u8 *)cert + 4) = (u8 *)cert + 0x40;
    *(s32 *)((u8 *)cert + 0x6C) = 1;
    return cert;
}
/* localdecomp:end func_L39_004C3428 */

/* localdecomp:start func_L39_004C3498 */
/* OpenSSL ssl_cert_free (ssl_cert.c) */
typedef struct {
    void *x509;
    void *privatekey;
} SslCertKeyPair;
typedef struct {
    char _p0[0x20];
    void *rsa_export;
    void *rsa_1024;
    void *rsa_other;
    void *dh_export;
    void *dh_other;
    char _p34[0x40 - 0x34];
    SslCertKeyPair pkeys[5];
    void *extra_certs;
    s32 references;
} SslCertContainer;

extern char ssl_cert_free_lock_source[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void rsa_free(void *);
extern void dh_free(void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern void sk_pop_free(void *, void (*)(void *));
extern void CRYPTO_free(void *);

/* ssl_cert_free: Drop a reference to container. Free its temporary keys, certificates and
 * private keys on the last release. */
void ssl_cert_free(void *container) {
    SslCertContainer *cert = container;
    s32 refs;

    refs = crypto_add_lock(&cert->references, -1, 0xD, ssl_cert_free_lock_source, 0x4F);
    if (refs > 0) {
        return;
    }
    if (cert->rsa_export != 0) {
        rsa_free(cert->rsa_export);
    }
    if (cert->rsa_1024 != 0) {
        rsa_free(cert->rsa_1024);
    }
    if (cert->rsa_other != 0) {
        rsa_free(cert->rsa_other);
    }
    if (cert->dh_export != 0) {
        dh_free(cert->dh_export);
    }
    if (cert->dh_other != 0) {
        dh_free(cert->dh_other);
    }
    for (refs = 0; refs < 5; refs++) {
        if (cert->pkeys[refs].x509 != 0) {
            ssl_dispatch_cert_free(cert->pkeys[refs].x509);
        }
        if (cert->pkeys[refs].privatekey != 0) {
            ssl_dispatch_key_free(cert->pkeys[refs].privatekey);
        }
    }
    if (cert->extra_certs != 0) {
        sk_pop_free(cert->extra_certs, ssl_dispatch_cert_free);
    }
    CRYPTO_free(cert);
}
/* localdecomp:end func_L39_004C3498 */

/* localdecomp:start func_L39_004C35C8 */
/* ssl_set_peer_cert_type: Store the negotiated certificate type in type_slot and return 1. */
s32 ssl_set_peer_cert_type(s32 *type_slot, s32 cert_type) {
    *type_slot = cert_type;
    return 1;
}
/* localdecomp:end func_L39_004C35C8 */

/* localdecomp:start func_L39_004C35D8 */
typedef struct SslPeerCertChain {
    s32 count;
} SslPeerCertChain;

typedef struct SslVerifySettings {
    u8 pad0[0x18];
    s32 cert_store;
    u8 pad1c[0x74];
    s32 verify_cb;
    s32 verify_arg;
    s32 app_verify;
    s32 app_arg;
} SslVerifySettings;

typedef struct SslVerifyConnection {
    u8 pad0[0xDC];
    SslVerifySettings *ctx;
    u8 padE0[8];
    long verify_result;
} SslVerifyConnection;

extern s32 ssl_dispatch_custom_verify(void *, void *, s32, s32, void *);
extern s32 ssl_dispatch_chain_verify(void *, void *, s32, s32, s32, void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void err_clear_error(void);

/* ssl_verify_peer_chain: Check chain using the application verifier or certificate store of ssl.
 * Save the verification status and return the verifier result. */
s32 ssl_verify_peer_chain(SslVerifyConnection *ssl, SslPeerCertChain *chain) {
    SslVerifySettings *ctx;
    s32 result;

    if (chain == 0 || chain->count == 0) {
        return 0;
    }
    ctx = ssl->ctx;
    if (ctx->app_verify != 0) {
        result = ssl_dispatch_custom_verify(ssl, chain, ctx->app_verify, ctx->app_arg, &ssl->verify_result);
    } else {
        result = ssl_dispatch_chain_verify(ssl, chain, ctx->cert_store, ctx->verify_cb, ctx->verify_arg, &ssl->verify_result);
    }
    if (ssl->verify_result == 0x32) {
        ERR_put_error(0x14, 0xD0, 0xC2, 0, 0);
    }
    if (result != 0) {
        err_clear_error();
    }
    return result;
}
/* localdecomp:end func_L39_004C35D8 */
