#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/ssl23_get_client_method.h"

/* localdecomp:start func_L39_004BEF58 */
/* OpenSSL's ssl23 get-method by version: SSL2_VERSION, SSL3_VERSION, TLS1_VERSION */
extern void *SSLv2_client_method(void);
extern void *SSLv3_client_method(void);
extern void *TLSv1_client_method(void);

/* Select the client method for SSLv2, SSLv3 or TLS 1.0 by version. Return null if unsupported. */
void *ssl23_get_client_method(s32 version) {
    if (version == 2) {
        return SSLv2_client_method();
    } else if (version == 0x300) {
        return SSLv3_client_method();
    } else if (version == 0x301) {
        return TLSv1_client_method();
    } else {
        return 0;
    }
}
/* localdecomp:end func_L39_004BEF58 */

/* localdecomp:start func_L39_004BEFB8 */
typedef struct Ssl23ClientMethod {
    s32 version;
    void *unk_04[4];
    s32 (*ssl_connect)();
    void *unk_18[13];
    void *(*get_ssl_method)();
    void *unk_50[3];
} Ssl23ClientMethod;

extern s32 ssl23_client_first_call __attribute__((section(".data")));
extern Ssl23ClientMethod ssl23_client_methods;
extern Ssl23ClientMethod *ssl23_base_method(void);
extern s32 ssl23_connect();
extern void *ssl23_get_client_method();

/* OpenSSL's SSLv23_client_method */
/* Initialize the negotiating client method once and return its address. */
Ssl23ClientMethod *SSLv23_client_method(void) {
    if (ssl23_client_first_call) {
        ssl23_client_first_call = 0;
        ssl23_client_methods = *ssl23_base_method();
        ssl23_client_methods.ssl_connect = ssl23_connect;
        ssl23_client_methods.get_ssl_method = ssl23_get_client_method;
    }
    return &ssl23_client_methods;
}
/* localdecomp:end func_L39_004BEFB8 */

/* localdecomp:start func_L39_004BF110 */
typedef struct Ssl23ConnectContext {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x7C - 0x50];
    void (*info_callback)();
} Ssl23ConnectContext;

typedef struct Ssl23ConnectConnection {
    u8 pad0[0x4];
    s32 type;
    u8 pad8[0x10 - 0x8];
    void *wbio;
    u8 pad14[0x1C - 0x14];
    s32 in_handshake;
    u8 pad20[0x24 - 0x20];
    s32 server;
    u8 pad28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    u8 pad34[0x3C - 0x34];
    void *init_buf;
    s32 init_num;
    u8 pad44[0xB0 - 0x44];
    void *session;
    u8 padB4[0xC0 - 0xB4];
    void (*info_callback)();
    u8 padC4[0xDC - 0xC4];
    Ssl23ConnectContext *ctx;
    s32 debug;
} Ssl23ConnectConnection;

extern s32 crypto_get_random_method(void);
extern void crypto_random_reseed(s32, s32);
extern void err_clear_error(void);
extern s32 *libc_context_slot(void);
extern s32 SSL_state(Ssl23ConnectConnection *);
extern void controller_retire_unflagged(Ssl23ConnectConnection *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *buf_mem_new(void);
extern s32 buf_mem_grow(void *, s32);
extern s32 ssl3_setup_buffers(Ssl23ConnectConnection *);
extern s32 ssl3_init_finished_hashes(Ssl23ConnectConnection *);
extern s32 ssl23_client_hello(Ssl23ConnectConnection *);
extern s32 ssl23_get_server_hello(Ssl23ConnectConnection *);
extern s32 bio_ctrl(void *, s32, s32, s32);

/* OpenSSL's ssl23_connect */
/*
 * Drive the version negotiation on ssl through both hello messages. Return the selected handshake
 * result or an I/O status.
 */
s32 ssl23_connect(Ssl23ConnectConnection *ssl) {
    void *buf;
    void (*cb)() = 0;
    s32 ret = -1;
    s32 new_state, state;

    crypto_random_reseed(crypto_get_random_method(), 2);
    err_clear_error();
    *libc_context_slot() = 0;

    if (ssl->info_callback != 0) {
        cb = ssl->info_callback;
    } else if (ssl->ctx->info_callback != 0) {
        cb = ssl->ctx->info_callback;
    }

    if (!(SSL_state(ssl) & 0x3000) || (SSL_state(ssl) & 0x4000)) {
        controller_retire_unflagged(ssl);
    }
    ssl->in_handshake++;

    for (;;) {
        state = ssl->state;

        switch (ssl->state) {
        case 0x4000:
        case 0x1000:
        case 0x5000:
        case 0x1003:
            if (ssl->session != 0) {
                ERR_put_error(0x14, 0x75, 0xDD, 0, 0);
                ret = -1;
                goto end;
            }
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
            if (!ssl3_init_finished_hashes(ssl)) {
                ret = -1;
                goto end;
            }
            ssl->state = 0x1210;
            ssl->ctx->sess_connect++;
            ssl->init_num = 0;
            break;

        /* Build or resume the compatible client hello. */
        case 0x1210:
        case 0x1211:
            ssl->shutdown = 0;
            ret = ssl23_client_hello(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1220;
            ssl->init_num = 0;
            break;

        /* The reply selects the protocol-specific state machine. */
        case 0x1220:
        case 0x1221:
            ret = ssl23_get_server_hello(ssl);
            if (ret >= 0) {
                cb = 0;
            }
            goto end;

        default:
            ERR_put_error(0x14, 0x75, 0xFF, 0, 0);
            ret = -1;
            goto end;
        }

        if (ssl->debug) {
            bio_ctrl(ssl->wbio, 0xB, 0, 0);
        }

        if (cb != 0 && ssl->state != state) {
            new_state = ssl->state;
            ssl->state = state;
            cb(ssl, 0x1001, 1);
            ssl->state = new_state;
        }
    }
end:
    ssl->in_handshake--;
    if (cb != 0) {
        cb(ssl, 0x1002, ret);
    }
    return ret;
}
/* localdecomp:end func_L39_004BF110 */
