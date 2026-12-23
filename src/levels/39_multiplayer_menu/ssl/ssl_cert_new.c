#include "common.h"

/* localdecomp:start func_L39_004C3428 */
s32 func_0011D534();
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
void *func_L39_004BEED8(s32);

/* ssl_cert_new: Allocate a zeroed certificate container with its first key slot active and one
 * reference. Return null on failure. */
void *func_L39_004C3428(void) {
    void *cert;
    cert = func_L39_004BEED8(0x70);
    if (cert == 0) {
        func_L39_004BC6C8(0x14, 0xA3, 0x21, 0, 0);
        return 0;
    }
    func_0011D534(cert, 0, 0x70);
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
} CertKeyPair_004C3498;
typedef struct {
    char _p0[0x20];
    void *rsa_export;
    void *rsa_1024;
    void *rsa_other;
    void *dh_export;
    void *dh_other;
    char _p34[0x40 - 0x34];
    CertKeyPair_004C3498 pkeys[5];
    void *extra_certs;
    s32 references;
} CertStore_004C3498;

extern char D_L39_00475A40[];
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004EA410(void *);
extern void func_L39_004DD250(void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BC420(void *);
extern void func_L39_004CC510(void *, void (*)(void *));
extern void func_L39_004BEF28(void *);

/* ssl_cert_free: Drop a reference to container. Free its temporary keys, certificates and
 * private keys on the last release. */
void func_L39_004C3498(void *container) {
    CertStore_004C3498 *cert = container;
    s32 refs;

    refs = func_L39_004BECF0(&cert->references, -1, 0xD, D_L39_00475A40, 0x4F);
    if (refs > 0) {
        return;
    }
    if (cert->rsa_export != 0) {
        func_L39_004EA410(cert->rsa_export);
    }
    if (cert->rsa_1024 != 0) {
        func_L39_004EA410(cert->rsa_1024);
    }
    if (cert->rsa_other != 0) {
        func_L39_004EA410(cert->rsa_other);
    }
    if (cert->dh_export != 0) {
        func_L39_004DD250(cert->dh_export);
    }
    if (cert->dh_other != 0) {
        func_L39_004DD250(cert->dh_other);
    }
    for (refs = 0; refs < 5; refs++) {
        if (cert->pkeys[refs].x509 != 0) {
            func_L39_004BBBA0(cert->pkeys[refs].x509);
        }
        if (cert->pkeys[refs].privatekey != 0) {
            func_L39_004BC420(cert->pkeys[refs].privatekey);
        }
    }
    if (cert->extra_certs != 0) {
        func_L39_004CC510(cert->extra_certs, func_L39_004BBBA0);
    }
    func_L39_004BEF28(cert);
}
/* localdecomp:end func_L39_004C3498 */

/* localdecomp:start func_L39_004C35C8 */
/* ssl_set_peer_cert_type: Store the negotiated certificate type in type_slot and return 1. */
s32 func_L39_004C35C8(s32 *type_slot, s32 cert_type) {
    *type_slot = cert_type;
    return 1;
}
/* localdecomp:end func_L39_004C35C8 */

/* localdecomp:start func_L39_004C35D8 */
typedef struct SslVerifyPeerChainView_004C35D8 {
    s32 count;
} SslVerifyPeerChainView_004C35D8;

typedef struct SslVerifyPeerChainView2_004C35D8 {
    u8 pad0[0x18];
    s32 cert_store;
    u8 pad1c[0x74];
    s32 verify_cb;
    s32 verify_arg;
    s32 app_verify;
    s32 app_arg;
} SslVerifyPeerChainView2_004C35D8;

typedef struct SslVerifyPeerChainView3_004C35D8 {
    u8 pad0[0xDC];
    SslVerifyPeerChainView2_004C35D8 *ctx;
    u8 padE0[8];
    long verify_result;
} SslVerifyPeerChainView3_004C35D8;

extern s32 func_L39_004BC348(void *, void *, s32, s32, void *);
extern s32 func_L39_004BC390(void *, void *, s32, s32, s32, void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004DE0C8(void);

/* ssl_verify_peer_chain: Check chain using the application verifier or certificate store of ssl.
 * Save the verification status and return the verifier result. */
s32 func_L39_004C35D8(SslVerifyPeerChainView3_004C35D8 *ssl, SslVerifyPeerChainView_004C35D8 *chain) {
    SslVerifyPeerChainView2_004C35D8 *ctx;
    s32 result;

    if (chain == 0 || chain->count == 0) {
        return 0;
    }
    ctx = ssl->ctx;
    if (ctx->app_verify != 0) {
        result = func_L39_004BC348(ssl, chain, ctx->app_verify, ctx->app_arg, &ssl->verify_result);
    } else {
        result = func_L39_004BC390(ssl, chain, ctx->cert_store, ctx->verify_cb, ctx->verify_arg, &ssl->verify_result);
    }
    if (ssl->verify_result == 0x32) {
        func_L39_004BC6C8(0x14, 0xD0, 0xC2, 0, 0);
    }
    if (result != 0) {
        func_L39_004DE0C8();
    }
    return result;
}
/* localdecomp:end func_L39_004C35D8 */
