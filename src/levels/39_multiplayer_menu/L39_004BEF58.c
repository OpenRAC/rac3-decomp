#include "common.h"

/* localdecomp:start func_L39_004BEF58 */
/* OpenSSL's ssl23 get-method by version: SSL2_VERSION, SSL3_VERSION, TLS1_VERSION */
extern void *func_L39_004BFF90(void);
extern void *func_L39_004C6250(void);
extern void *func_L39_004CC5B8(void);

/* ssl23_get_client_method: Select the client method for SSLv2, SSLv3 or TLS 1.0 by version.
 * Return null if unsupported. */
void *func_L39_004BEF58(s32 version) {
    if (version == 2) {
        return func_L39_004BFF90();
    } else if (version == 0x300) {
        return func_L39_004C6250();
    } else if (version == 0x301) {
        return func_L39_004CC5B8();
    } else {
        return 0;
    }
}
/* localdecomp:end func_L39_004BEF58 */

/* localdecomp:start func_L39_004BEFB8 */
typedef struct Sslv23ClientMethodView_004BEFB8 {
    s32 version;
    void *f04[4];
    s32 (*ssl_connect)();
    void *f18[13];
    void *(*get_ssl_method)();
    void *f50[3];
} Sslv23ClientMethodView_004BEFB8;

extern s32 D_L39_004648B0 __attribute__((section(".data")));
extern Sslv23ClientMethodView_004BEFB8 D_L39_00443630;
extern Sslv23ClientMethodView_004BEFB8 *func_L39_004BFB18(void);
extern s32 func_L39_004BF110();
extern void *func_L39_004BEF58();

/* OpenSSL's SSLv23_client_method */
/* SSLv23_client_method: Initialize the negotiating client method once and return its address. */
Sslv23ClientMethodView_004BEFB8 *func_L39_004BEFB8(void) {
    if (D_L39_004648B0) {
        D_L39_004648B0 = 0;
        D_L39_00443630 = *func_L39_004BFB18();
        D_L39_00443630.ssl_connect = func_L39_004BF110;
        D_L39_00443630.get_ssl_method = func_L39_004BEF58;
    }
    return &D_L39_00443630;
}
/* localdecomp:end func_L39_004BEFB8 */

/* localdecomp:start func_L39_004BF110 */
typedef struct Ssl23ConnectView_004BF110 {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x7C - 0x50];
    void (*info_callback)();
} Ssl23ConnectView_004BF110;

typedef struct Ssl23ConnectView2_004BF110 {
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
    Ssl23ConnectView_004BF110 *ctx;
    s32 debug;
} Ssl23ConnectView2_004BF110;

extern s32 func_L39_004E5090(void);
extern void func_L39_004E5058(s32, s32);
extern void func_L39_004DE0C8(void);
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C4EE0(Ssl23ConnectView2_004BF110 *);
extern void func_L39_004C3688(Ssl23ConnectView2_004BF110 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004DB110(void);
extern s32 func_L39_004DB1C0(void *, s32);
extern s32 func_L39_004C21E0(Ssl23ConnectView2_004BF110 *);
extern s32 func_L39_004C23A0(Ssl23ConnectView2_004BF110 *);
extern s32 func_L39_004BF3A0(Ssl23ConnectView2_004BF110 *);
extern s32 func_L39_004BF630(Ssl23ConnectView2_004BF110 *);
extern s32 func_L39_004DAE48(void *, s32, s32, s32);

/* OpenSSL's ssl23_connect */
/* ssl23_connect: Drive the version negotiation on ssl through both hello messages. Return the
 * selected handshake result or an I/O status. */
s32 func_L39_004BF110(Ssl23ConnectView2_004BF110 *ssl) {
    void *buf;
    void (*cb)() = 0;
    s32 ret = -1;
    s32 new_state, state;

    func_L39_004E5058(func_L39_004E5090(), 2);
    func_L39_004DE0C8();
    *func_0011A6E0() = 0;

    if (ssl->info_callback != 0) {
        cb = ssl->info_callback;
    } else if (ssl->ctx->info_callback != 0) {
        cb = ssl->ctx->info_callback;
    }

    if (!(func_L39_004C4EE0(ssl) & 0x3000) || (func_L39_004C4EE0(ssl) & 0x4000)) {
        func_L39_004C3688(ssl);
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
                func_L39_004BC6C8(0x14, 0x75, 0xDD, 0, 0);
                ret = -1;
                goto end;
            }
            ssl->server = 0;
            if (cb != 0) {
                cb(ssl, 0x10, 1);
            }
            ssl->type = 0x1000;
            if (ssl->init_buf == 0) {
                if ((buf = func_L39_004DB110()) == 0) {
                    ret = -1;
                    goto end;
                }
                if (!func_L39_004DB1C0(buf, 0x800)) {
                    ret = -1;
                    goto end;
                }
                ssl->init_buf = buf;
            }
            if (!func_L39_004C21E0(ssl)) {
                ret = -1;
                goto end;
            }
            if (!func_L39_004C23A0(ssl)) {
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
            ret = func_L39_004BF3A0(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->state = 0x1220;
            ssl->init_num = 0;
            break;

        /* The reply selects the protocol-specific state machine. */
        case 0x1220:
        case 0x1221:
            ret = func_L39_004BF630(ssl);
            if (ret >= 0) {
                cb = 0;
            }
            goto end;

        default:
            func_L39_004BC6C8(0x14, 0x75, 0xFF, 0, 0);
            ret = -1;
            goto end;
        }

        if (ssl->debug) {
            func_L39_004DAE48(ssl->wbio, 0xB, 0, 0);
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
