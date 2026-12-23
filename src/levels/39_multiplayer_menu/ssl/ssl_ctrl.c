#include "common.h"

/* localdecomp:start func_L39_004C3E28 */
typedef struct SslCtrlView_004C3E28 SslCtrlView_004C3E28;
typedef struct {
    char _p0[0x30];
    s64 (*ctrl)(SslCtrlView_004C3E28 *, s32, s64, s32);
} SslCtrlView2_004C3E28;
struct SslCtrlView_004C3E28 {
    char _p0[0x8];
    SslCtrlView2_004C3E28 *method;
    char _pC[0x58 - 0xC];
    s32 read_ahead;
    char _p5C[0xE0 - 0x5C];
    s32 quiet_shutdown;
    char _pE4[0xFC - 0xE4];
    s32 references;
    s64 options;
    char _p108[0x110 - 0x108];
    s32 max_write;
    s32 max_read;
    s64 read_limit;
    s64 write_limit;
};

/* SSL_ctrl: Apply a connection command to ssl with value and selector. Return the setting,
 * counter or method result. */
s64 func_L39_004C3E28(SslCtrlView_004C3E28 *ssl, s32 command, s64 value, s32 selector) {
    s64 ret;

    switch (command) {
    case 0x28:
        return ssl->read_ahead;
    case 0x29:
        ret = ssl->read_ahead;
        ssl->read_ahead = value;
        return ret;
    /* Selector 100 applies to both directions, 101 and 102 to one each. */
    case 0x2E:
        ret = 0;
        if (selector == 100 || selector == 101) {
            ssl->read_limit = value;
            ret = 1;
        }
        if (selector == 102 || selector == 100) {
            ssl->write_limit = value;
            ret = 1;
        }
        return ret;
    case 0x2F:
        ret = 0x19000;
        if (selector == 101) {
            if (ssl->read_limit != 0) {
                ret = ssl->read_limit;
            }
        } else if (selector == 102) {
            if (ssl->write_limit != 0) {
                ret = ssl->write_limit;
            }
        } else {
            ret = 0;
        }
        return ret;
    case 0x20:
        return ssl->options |= value;
    case 0x33:
        return ssl->max_write;
    case 0x32:
        ret = ssl->max_write;
        ssl->max_write = value;
        return ret;
    case 0x36:
        return ssl->max_read;
    case 0x35:
        ret = ssl->max_read;
        ssl->max_read = value;
        return ret;
    case 0x34:
        ret = ssl->quiet_shutdown;
        ssl->quiet_shutdown = value;
        return ret;
    case 0x37:
        return ssl->references;
    default:
        return ssl->method->ctrl(ssl, command, value, selector);
    }
}
/* localdecomp:end func_L39_004C3E28 */

/* localdecomp:start func_L39_004C3F68 */
/* OpenSSL's SSL_CTX_ctrl; its sibling SSL_ctrl is func_L39_004C3E28 above */
typedef struct SslCtxCtrlView_004C3F68 SslCtxCtrlView_004C3F68;
typedef struct {
    char _p0[0x34];
    s64 (*ctrl)(SslCtxCtrlView_004C3F68 *, s32, s64, s32);
} SslCtxCtrlView2_004C3F68;
typedef struct {
    char _p0[0x30];
    s64 count;
} SslCtxCtrlView3_004C3F68;
struct SslCtxCtrlView_004C3F68 {
    SslCtxCtrlView2_004C3F68 *method;
    char _p4[0x8 - 0x4];
    s64 options;
    char _p10[0x1C - 0x10];
    SslCtxCtrlView3_004C3F68 *sessions;
    s64 cache_size;
    char _p28[0x30 - 0x28];
    s32 cache_mode;
    char _p34[0x4C - 0x34];
    s32 connects;
    s32 connect_renegotiate;
    s32 connect_good;
    s32 accepts;
    s32 accept_renegotiate;
    s32 accept_good;
    s32 misses;
    s32 hits;
    s32 callback_hits;
    s32 timeouts;
    s32 cache_full;
    s32 references;
    char _p7C[0xA4 - 0x7C];
    s32 read_ahead;
    char _pA8[0xE8 - 0xA8];
    s64 read_limit;
    s64 write_limit;
    char _pF8[0x114 - 0xF8];
    s32 max_write;
    s32 max_read;
};

/* SSL_CTX_ctrl: Handle a context command using value and selector. Return the requested setting,
 * cache statistic or method result. */
s64 func_L39_004C3F68(SslCtxCtrlView_004C3F68 *ctx, s32 command, s64 value, s32 selector) {
    s64 ret;

    switch (command) {
    case 0x28:
        return ctx->read_ahead;
    case 0x29:
        ret = ctx->read_ahead;
        ctx->read_ahead = value;
        return ret;
    case 0x2E:
        ret = 0;
        if (selector == 100 || selector == 101) {
            ctx->read_limit = value;
            ret = 1;
        }
        if (selector == 102 || selector == 100) {
            ctx->write_limit = value;
            ret = 1;
        }
        return ret;
    case 0x2F:
        ret = 0x19000;
        if (selector == 101) {
            if (ctx->read_limit != 0) {
                ret = ctx->read_limit;
            }
        } else if (selector == 102) {
            if (ctx->write_limit != 0) {
                ret = ctx->write_limit;
            }
        } else {
            ret = 0;
        }
        return ret;
    case 0x2A:
        ret = ctx->cache_size;
        ctx->cache_size = value;
        return ret;
    case 0x2B:
        return ctx->cache_size;
    case 0x2C:
        ret = ctx->cache_mode;
        ctx->cache_mode = value;
        return ret;
    case 0x2D:
        return ctx->cache_mode;
    /* Session count comes from the hash table. The following cases expose cache statistics. */
    case 0x14:
        return ctx->sessions->count;
    case 0x15:
        return ctx->connects;
    case 0x16:
        return ctx->connect_good;
    case 0x17:
        return ctx->connect_renegotiate;
    case 0x18:
        return ctx->accepts;
    case 0x19:
        return ctx->accept_good;
    case 0x1A:
        return ctx->accept_renegotiate;
    case 0x1B:
        return ctx->timeouts;
    case 0x1C:
        return ctx->cache_full;
    case 0x1D:
        return ctx->misses;
    case 0x1E:
        return ctx->hits;
    case 0x1F:
        return ctx->callback_hits;
    case 0x20:
        return ctx->options |= value;
    case 0x33:
        return ctx->max_write;
    case 0x32:
        ret = ctx->max_write;
        ctx->max_write = value;
        return ret;
    case 0x36:
        return ctx->max_read;
    case 0x35:
        ret = ctx->max_read;
        ctx->max_read = value;
        return ret;
    case 0x37:
        return ctx->references;
    default:
        return ctx->method->ctrl(ctx, command, value, selector);
    }
}
/* localdecomp:end func_L39_004C3F68 */

LINKER_REMNANT("asm/levels", func_L39_004C4128);

/* localdecomp:start func_L39_004C4130 */
typedef struct { char _p[8]; s64 id; } SslCipherIdCompareView_004C4130;
/* ssl_cipher_id_compare: Compare two cipher pointers by ID. Return -1, zero or 1 for the sort
 * and lookup routines. */
s32 func_L39_004C4130(SslCipherIdCompareView_004C4130 **left, SslCipherIdCompareView_004C4130 **right) {
    s64 difference = (*left)->id - (*right)->id;
    if (difference == 0) return 0;
    return difference > 0 ? 1 : -1;
}
/* localdecomp:end func_L39_004C4130 */

/* localdecomp:start func_L39_004C4168 */
typedef struct {
    char _p0[0x10];
    void *ciphers;
} SslGetCiphersView_004C4168;
typedef struct {
    char _p0[0x60];
    void *ciphers;
    char _p64[0xDC - 0x64];
    SslGetCiphersView_004C4168 *ctx;
} SslGetCiphersView2_004C4168;

/* ssl_get_ciphers: Return the active cipher preferences of ssl, falling back to the context
 * list. */
void *func_L39_004C4168(SslGetCiphersView2_004C4168 *ssl) {
    if (ssl != 0 && ssl->ciphers != 0) {
        return ssl->ciphers;
    }
    return ssl->ctx != 0 ? ssl->ctx->ciphers : 0;
}
/* localdecomp:end func_L39_004C4168 */
