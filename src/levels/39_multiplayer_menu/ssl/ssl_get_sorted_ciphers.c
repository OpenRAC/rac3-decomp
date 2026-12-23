#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C4198 */
typedef struct {
    char _p0[0x14];
    s32 sorted_ciphers;
} SslCtxCipherIndex;
typedef struct {
    char _p0[0x64];
    s32 sorted_ciphers;
    char _p68[0xDC - 0x68];
    SslCtxCipherIndex *ctx;
} SslCipherIndexOwner;

/* ssl_get_sorted_ciphers: Return the cipher index of ssl or its context, or null if neither
 * supplies one. */
s32 ssl_get_sorted_ciphers(SslCipherIndexOwner *ssl) {
    SslCtxCipherIndex *ctx;
    s32 list;

    if (ssl != 0) {
        if (ssl->sorted_ciphers != 0) {
            return ssl->sorted_ciphers;
        }
        ctx = ssl->ctx;
        if (ctx != 0) {
            list = ctx->sorted_ciphers;
            if (list != 0) {
                return list;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004C4198 */
