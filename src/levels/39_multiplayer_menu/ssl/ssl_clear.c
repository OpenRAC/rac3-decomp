#include "common.h"

/* localdecomp:start func_L39_004C36A8 */
/* OpenSSL's SSL_clear (ssl/ssl_lib.c), with an extra "keep the method" argument */
typedef struct SslClearView_004C36A8 {
    s32 version;
    char _p4[0x8 - 0x4];
    void (*ssl_clear)(void *);
} SslClearView_004C36A8;
typedef struct SslClearView2_004C36A8 {
    SslClearView_004C36A8 *method;
    char _p4[0xA4 - 0x4];
    s32 read_ahead;
} SslClearView2_004C36A8;
typedef struct SSL_004C36A8 {
    s32 version;
    s32 type;
    SslClearView_004C36A8 *method;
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
    SslClearView2_004C36A8 *ctx;
    char _pE0[0x108 - 0xE0];
    s32 first_packet;
    s32 client_version;
} SSL_004C36A8;

struct SslConnection_004C37E0;
struct SslFreeView_004C39F8;
struct SslAcceptView_004C3C60;
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004CBDC0(struct SslFreeView_004C39F8 *);
extern void func_L39_004CBB38(void *);
extern void func_L39_004DB168(void *);
extern void func_L39_004C4CA8(struct SslFreeView_004C39F8 *);
extern s32 func_L39_004C3C60(struct SslAcceptView_004C3C60 *);
extern s32 func_L39_004C4908(void *, SslClearView_004C36A8 *);

/* SSL_clear: Reset connection for another handshake. A nonzero keep preserves the method. Return
 * 1 on success or zero. */
s32 func_L39_004C36A8(struct SslConnection_004C37E0 *connection, s32 keep) {
    SSL_004C36A8 *ssl = (SSL_004C36A8 *)connection;

    if (ssl->method == 0) {
        func_L39_004BC6C8(0x14, 0xA5, 0xBC, 0, 0);
        return 0;
    }
    if (((s32 (*)(void *))func_L39_004CBDC0)(ssl)) {
        func_L39_004CBB38(ssl->session);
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
        func_L39_004DB168(ssl->init_buf);
        ssl->init_buf = 0;
    }
    func_L39_004C4CA8((struct SslFreeView_004C39F8 *)ssl);
    ssl->first_packet = 0;
    if (!keep && (ssl->session == 0 || ssl->handshake_func == (void *)func_L39_004C3C60)) {
        if (!func_L39_004C4908(ssl, ssl->ctx->method)) {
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
} SessionIdContext_004C37E0;
typedef struct SslConnection_004C37E0 SslConnection_004C37E0;
typedef struct {
    char _p0[0x4];
    s32 (*create)(SslConnection_004C37E0 *);
} SslMethod_004C37E0;
typedef struct {
    char _p0[0x10];
    void *accept;
} Certificate_004C37E0;
typedef struct {
    Certificate_004C37E0 *method;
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
    SessionIdContext_004C37E0 session_id_context;
} SslContext_004C37E0;
typedef struct {
    char _p0[0x114];
    s32 max_write;
    s32 max_read;
} BufferLimits_004C37E0;
struct SslConnection_004C37E0 {
    char _p0[0x8];
    SslMethod_004C37E0 *method;
    char _pC[0x24 - 0xC];
    s32 server;
    char _p28[0x84 - 0x28];
    char *cert;
    s32 chain;
    s32 session_id_context_len;
    SessionIdContext_004C37E0 session_id_context;
    char _pB0[0xB4 - 0xB0];
    s32 verify_mode;
    s32 verify_depth;
    s32 verify_callback;
    char _pC0[0xDC - 0xC0];
    BufferLimits_004C37E0 *ctx;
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

extern char D_L39_00475A58[];
extern s32 *func_L39_004CBF60(void);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern void func_0011D534(void *, s32, s32);
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void *func_L39_004DE940(void);
extern void func_L39_004DE9B8(void *);
extern void func_L39_004C46A8(SslContext_004C37E0 *);
extern s32 func_L39_004C4BF8();
extern s32 func_L39_004C36A8(SslConnection_004C37E0 *, s32);
extern void func_L39_004DEF48(s32, SslConnection_004C37E0 *, void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_new: Create a connection from context with shared certificates and private method state.
 * Return the connection or null. */
SslConnection_004C37E0 *func_L39_004C37E0(SslContext_004C37E0 *context) {
    SslConnection_004C37E0 *ssl;
    s32 ex_class;
    BufferLimits_004C37E0 *defaults;
    void *digest;

    ex_class = *func_L39_004CBF60();
    if (context == 0) {
        func_L39_004BC6C8(0x14, 0xBA, 0xC3, 0, 0);
        return 0;
    }
    if (context->method == 0) {
        func_L39_004BC6C8(0x14, 0xBA, 0xE4, 0, 0);
        return 0;
    }
    ssl = func_L39_004BEED8(sizeof(SslConnection_004C37E0));
    if (ssl != 0) {
        func_0011D534(ssl, 0, sizeof(SslConnection_004C37E0));
        /* The connection shares the context certificate until it installs its own. */
        if (context->cert != 0) {
            func_L39_004BECF0(context->cert + 0x6C, 1, 0xD, D_L39_00475A58, 0x121);
            ssl->cert = context->cert;
        } else {
            ssl->cert = 0;
        }
        ssl->session_id_context_len = context->session_id_context_len;
        ssl->session_id_context = context->session_id_context;
        ssl->verify_mode = context->verify_mode;
        ssl->verify_depth = context->verify_depth;
        ssl->verify_callback = context->verify_callback;
        func_L39_004BECF0(context->references, 1, 0xC, D_L39_00475A58, 0x12C);
        ssl->ctx = (BufferLimits_004C37E0 *)context;
        ssl->verify_result = 0;
        ssl->method = (SslMethod_004C37E0 *)context->method;
        digest = func_L39_004DE940();
        ssl->digest = digest;
        if (digest == 0 || ssl->method->create(ssl) == 0) {
            if (ssl->digest != 0) {
                func_L39_004DE9B8(ssl->digest);
            }
            func_L39_004C46A8(context);
            func_L39_004BEF28(ssl);
            func_L39_004BC6C8(0x14, 0xBA, 0x21, 0, 0);
            return 0;
        }
        ssl->references = 1;
        ssl->server = context->method->accept != func_L39_004C4BF8;
        ssl->options = context->options;
        defaults = ssl->ctx;
        ssl->max_read = defaults->max_read;
        ssl->max_write = defaults->max_write;
        ssl->chain = 0;
        func_L39_004C36A8(ssl, 1);
        func_L39_004DEF48(ex_class, ssl, ssl->extra_data);
        return ssl;
    }
    func_L39_004BC6C8(0x14, 0xBA, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C37E0 */

/* localdecomp:start func_L39_004C39F8 */
typedef struct SslFreeView_004C39F8 SslFreeView_004C39F8;
typedef struct {
    char _p0[0xC];
    void (*destroy)(SslFreeView_004C39F8 *);
} SslFreeView2_004C39F8;
struct SslFreeView_004C39F8 {
    char _p0[0x8];
    SslFreeView2_004C39F8 *method;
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

extern char D_L39_00475A70[];
extern void func_L39_004DEE70(s32, void *, void *);
extern void *func_L39_004DAFC0(void *);
extern void func_L39_004DAAB0(void *);
extern void func_L39_004DB040(void *);
extern void func_L39_004DB168(void *);
extern void func_L39_004CC538(void *);
extern void func_L39_004CBDC0(SslFreeView_004C39F8 *);
extern void func_L39_004CBB38(void *);
extern void func_L39_004C4CA8(SslFreeView_004C39F8 *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BBE28(void *);
extern void func_L39_004CC510(void *, void (*)(void *));
extern void func_L39_004C3498(void *);

/* ssl_free: Drop the reference to ssl. Release its BIOs, session, certificates and method state
 * on the last reference. */
void func_L39_004C39F8(SslFreeView_004C39F8 *ssl) {
    s32 ex_class;

    ex_class = *func_L39_004CBF60();
    if (func_L39_004BECF0(&ssl->references, -1, 0xF, D_L39_00475A70, 0x160) > 0) {
        return;
    }
    func_L39_004DEE70(ex_class, ssl, ssl->extra_data);
    if (ssl->buffer_bio != 0) {
        if (ssl->buffer_bio == ssl->write_bio) {
            ssl->write_bio = func_L39_004DAFC0(ssl->write_bio);
        }
        func_L39_004DAAB0(ssl->buffer_bio);
        ssl->buffer_bio = 0;
    }
    if (ssl->read_bio != 0) {
        func_L39_004DB040(ssl->read_bio);
    }
    if (ssl->write_bio != 0 && ssl->write_bio != ssl->read_bio) {
        func_L39_004DB040(ssl->write_bio);
    }
    if (ssl->init_buf != 0) {
        func_L39_004DB168(ssl->init_buf);
    }
    if (ssl->ciphers != 0) {
        func_L39_004CC538(ssl->ciphers);
    }
    if (ssl->sorted_ciphers != 0) {
        func_L39_004CC538(ssl->sorted_ciphers);
    }
    if (ssl->session != 0) {
        func_L39_004CBDC0(ssl);
        func_L39_004CBB38(ssl->session);
    }
    func_L39_004C4CA8(ssl);
    if (ssl->chain != 0) {
        func_L39_004CC510(ssl->chain, func_L39_004BBBA0);
    }
    if (ssl->cert != 0) {
        func_L39_004C3498(ssl->cert);
    }
    if (ssl->digest != 0) {
        func_L39_004DE9B8(ssl->digest);
    }
    if (ssl->ctx != 0) {
        func_L39_004C46A8(ssl->ctx);
    }
    if (ssl->ca_names != 0) {
        func_L39_004CC510(ssl->ca_names, func_L39_004BBE28);
    }
    if (ssl->method != 0) {
        ssl->method->destroy(ssl);
    }
    func_L39_004BEF28(ssl);
}
/* localdecomp:end func_L39_004C39F8 */

/* localdecomp:start func_L39_004C3BB8 */
/* OpenSSL's SSL_set_bio (ssl/ssl_lib.c) */
typedef struct SslSetBioView_004C3BB8 {
    char _p0[0x24];
    struct SslSetBioView_004C3BB8 *next_bio;
} SslSetBioView_004C3BB8;

typedef struct {
    char _p0[0xC];
    SslSetBioView_004C3BB8 *rbio;
    SslSetBioView_004C3BB8 *wbio;
    SslSetBioView_004C3BB8 *bbio;
} SslSetBioView2_004C3BB8;

/* SSL_set_bio: Replace the read and write BIOs of ssl with rbio and wbio. Release displaced BIOs
 * only once. */
void func_L39_004C3BB8(SslSetBioView2_004C3BB8 *ssl, SslSetBioView_004C3BB8 *rbio, SslSetBioView_004C3BB8 *wbio) {
    if (ssl->bbio != 0) {
        if (ssl->wbio == ssl->bbio) {
            ssl->wbio = ssl->wbio->next_bio;
            ssl->bbio->next_bio = 0;
        }
    }
    if (ssl->rbio != 0 && ssl->rbio != rbio) {
        func_L39_004DB040(ssl->rbio);
    }
    if (ssl->wbio != 0 && ssl->wbio != wbio && ssl->rbio != ssl->wbio) {
        func_L39_004DB040(ssl->wbio);
    }
    ssl->rbio = rbio;
    ssl->wbio = wbio;
}
/* localdecomp:end func_L39_004C3BB8 */

/* localdecomp:start func_L39_004C3C60 */
/* OpenSSL ssl_lib.c's SSL_accept shape: reset with func_L39_004C36A8(s, 0) unless a handshake is under way, then call the method's entry */
typedef struct SslAcceptView_004C3C60 SslAcceptView_004C3C60;
typedef struct {
    char _p0[0x10];
    s32 (*ssl_accept)(SslAcceptView_004C3C60 *);
} SslAcceptView2_004C3C60;
struct SslAcceptView_004C3C60 {
    char _p0[0x8];
    SslAcceptView2_004C3C60 *method;
};

extern s32 func_L39_004C4EE0(void *);

/* SSL_accept: Prepare ssl for the server role and return the method's accept result. */
s32 func_L39_004C3C60(SslAcceptView_004C3C60 *ssl) {
    if (!(func_L39_004C4EE0(ssl) & 0x3000) || (func_L39_004C4EE0(ssl) & 0x4000)) {
        func_L39_004C36A8((SslConnection_004C37E0 *)ssl, 0);
    }
    return ssl->method->ssl_accept(ssl);
}
/* localdecomp:end func_L39_004C3C60 */

/* localdecomp:start func_L39_004C3CC0 */
/* OpenSSL ssl_lib.c's SSL_connect shape: reset with func_L39_004C36A8(s, 0) unless a handshake is under way, then call the method's entry */
typedef struct SslConnectView_004C3CC0 SslConnectView_004C3CC0;
typedef struct {
    char _p0[0x14];
    s32 (*ssl_connect)(SslConnectView_004C3CC0 *);
} SslConnectView2_004C3CC0;
struct SslConnectView_004C3CC0 {
    char _p0[0x8];
    SslConnectView2_004C3CC0 *method;
};

extern s32 func_L39_004C4EE0(void *);

/* SSL_connect: Prepare ssl for the client role and return the method's connect result. */
s32 func_L39_004C3CC0(SslConnectView_004C3CC0 *ssl) {
    if (!(func_L39_004C4EE0(ssl) & 0x3000) || (func_L39_004C4EE0(ssl) & 0x4000)) {
        func_L39_004C36A8((SslConnection_004C37E0 *)ssl, 0);
    }
    return ssl->method->ssl_connect(ssl);
}
/* localdecomp:end func_L39_004C3CC0 */
