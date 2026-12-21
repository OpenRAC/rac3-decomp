#include "common.h"

/* localdecomp:start func_L39_004C4B30 */
typedef struct SslDoHandshakeView_004C4B30 SslDoHandshakeView_004C4B30;
typedef struct {
    char _p0[0x2C];
    s32 (*check_renegotiate)(SslDoHandshakeView_004C4B30 *);
} SslDoHandshakeView2_004C4B30;
struct SslDoHandshakeView_004C4B30 {
    char _p0[0x8];
    SslDoHandshakeView2_004C4B30 *method;
    char _pC[0x20 - 0xC];
    s32 (*handshake)(SslDoHandshakeView_004C4B30 *);
};

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004C4EE0(SslDoHandshakeView_004C4B30 *);

/* ssl_do_handshake: Check for renegotiation on ssl and run its handshake if needed. Return 1
 * when ready or the handshake status. */
s32 func_L39_004C4B30(SslDoHandshakeView_004C4B30 *ssl) {
    s32 ret = 1;

    if (ssl->handshake == 0) {
        func_L39_004BC6C8(0x14, 0xB4, 0x90, 0, 0);
        return -1;
    }
    ssl->method->check_renegotiate(ssl);
    if ((func_L39_004C4EE0(ssl) & 0x3000) || (func_L39_004C4EE0(ssl) & 0x4000)) {
        ret = ssl->handshake(ssl);
    }
    return ret;
}
/* localdecomp:end func_L39_004C4B30 */

/* localdecomp:start func_L39_004C4BD0 */
typedef struct SslSetConnectStateView_004C4BD0 {
    char _p0[0x20];
    void (*handshake)(void);
    s32 server;
    s32 _p28;
    s32 shutdown;
    s32 state;
} SslSetConnectStateView_004C4BD0;

extern void func_L39_004C3CC0(void);
extern s32 func_L39_004C36A8(SslSetConnectStateView_004C4BD0 *, s32);

/* ssl_set_connect_state: Reset ssl for an outgoing client handshake. */
void func_L39_004C4BD0(SslSetConnectStateView_004C4BD0 *ssl) {
    ssl->state = 0x5000;
    ssl->handshake = func_L39_004C3CC0;
    ssl->server = 0;
    ssl->shutdown = 0;
    func_L39_004C36A8(ssl, 0);
}
/* localdecomp:end func_L39_004C4BD0 */

/* localdecomp:start func_L39_004C4BF8 */
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_undefined_function: Report an unsupported SSL operation and return zero. */
s32 func_L39_004C4BF8() {
    func_L39_004BC6C8(0x14, 0xC6, 0x22, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C4BF8 */

/* localdecomp:start func_L39_004C4C28 */
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_unimplemented_method: Queue the method error at the second SSL fallback entry and return
 * zero. */
s32 func_L39_004C4C28(void) {
    func_L39_004BC6C8(0x14, 0xA1, 0x22, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C4C28 */

/* localdecomp:start func_L39_004C4C58 */
extern char D_L39_00475C20[];
extern char D_L39_00475C28[];
extern char D_L39_00475C30[];
extern char D_L39_00475C38[];

/* ssl_version_string: Return the protocol label for ssl or the unknown-version string. */
char *func_L39_004C4C58(s32 *ssl) {
    s32 version = *ssl;

    if (version == 0x301) {
        return D_L39_00475C20;
    }
    if (version == 0x300) {
        return D_L39_00475C28;
    }
    if (version == 2) {
        return D_L39_00475C30;
    }
    return D_L39_00475C38;
}
/* localdecomp:end func_L39_004C4C58 */

/* localdecomp:start func_L39_004C4CA8 */
typedef struct SslClearCipherContextsView_004C4CA8 SslClearCipherContextsView_004C4CA8;
struct SslClearCipherContextsView_004C4CA8 {
    SslClearCipherContextsView_004C4CA8 *digest_size;
    SslClearCipherContextsView_004C4CA8 *digest;
    SslClearCipherContextsView_004C4CA8 *cipher;
};
typedef struct {
    char _p0[0x68];
    SslClearCipherContextsView_004C4CA8 read;
    SslClearCipherContextsView_004C4CA8 write;
    void (*free_digest)(void *);
} SslClearCipherContextsView2_004C4CA8;

extern void func_L39_004DE828(void *);

/* ssl_clear_cipher_contexts: Release the read and write cipher and digest contexts of ssl. */
void func_L39_004C4CA8(SslClearCipherContextsView2_004C4CA8 *ssl) {
    SslClearCipherContextsView_004C4CA8 *directions[2];
    s32 i;

    directions[0] = &ssl->read;
    directions[1] = &ssl->write;
    for (i = 0; i < 2; i++) {
        if (directions[i]->cipher != 0) {
            func_L39_004DE828(directions[i]->cipher);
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
} SslInitBufferingView_004C4D48;

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004D9ED8(void);
extern void *func_L39_004DA968(s32);
extern void *func_L39_004DAFC0(void *);
extern void *func_L39_004DAF40(void *, void *);
extern s32 func_L39_004DAE48(void *, s32, s32, s32);
extern s32 func_L39_004DAE28(void *, s32, s32, s32);

/* ssl_init_buffering: Prepare the write buffer BIO for ssl and push it when attach is set.
 * Return 1 on success or zero. */
s32 func_L39_004C4D48(SslInitBufferingView_004C4D48 *ssl, s32 attach) {
    void *buffer;

    if (ssl->buffer_bio == 0) {
        buffer = func_L39_004DA968((s32)func_L39_004D9ED8());
        if (buffer == 0) {
            return 0;
        }
        ssl->buffer_bio = buffer;
    } else {
        buffer = ssl->buffer_bio;
        if (buffer == ssl->write_bio) {
            ssl->write_bio = func_L39_004DAFC0(buffer);
        }
    }
    func_L39_004DAE48(buffer, 1, 0, 0);
    if (func_L39_004DAE28(buffer, 0x75, 0x800, 1) == 0 && func_L39_004DAE28(buffer, 0x75, 1, 0) == 0) {
        func_L39_004BC6C8(0x14, 0xB8, 0x807, 0, 0);
        return 0;
    }
    if (attach != 0) {
        if (ssl->write_bio != buffer) {
            ssl->write_bio = func_L39_004DAF40(buffer, ssl->write_bio);
        }
    } else if (ssl->write_bio == buffer) {
        ssl->write_bio = func_L39_004DAFC0(buffer);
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

extern void *func_L39_004DAFC0(void *);
extern void func_L39_004DAAB0(void *);

/* ssl_free_buffering: Detach and free the buffering BIO of connection while retaining its
 * underlying transport. */
void func_L39_004C4E68(void *connection) {
    SslFreeBufferingView_004C4E68 *ssl = connection;
    void *buffer;

    if (ssl->buffer_bio != 0) {
        if (ssl->buffer_bio == ssl->write_bio) {
            buffer = func_L39_004DAFC0(ssl->buffer_bio);
            if (buffer != 0) {
                ssl->write_bio = buffer;
            }
        }
        func_L39_004DAAB0(ssl->buffer_bio);
        ssl->buffer_bio = 0;
    }
}
/* localdecomp:end func_L39_004C4E68 */
