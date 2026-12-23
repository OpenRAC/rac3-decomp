#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C1EE0 */
/* OpenSSL 0.9.6 ssl2_put_cipher_by_char (s2_lib.c) */
typedef struct {
    s32 valid;
    const char *name;
    long id;
} SslCipher;

/* ssl2_put_cipher_by_char: Encode cipher into three bytes at out. Return 3 or zero for a
 * non-SSLv2 ID. */
s32 ssl2_put_cipher_by_char(SslCipher *cipher, u8 *out) {
    long id;

    if (out != 0) {
        id = cipher->id;
        if ((id & 0xff000000) != 0x02000000) return 0;
        out[0] = ((u8)(id >> 16L)) & 0xFF;
        out[1] = ((u8)(id >> 8L)) & 0xFF;
        out[2] = ((u8)(id)) & 0xFF;
    }
    return 3;
}
/* localdecomp:end func_L39_004C1EE0 */

/* localdecomp:start func_L39_004C1F30 */
/* ssl2_shutdown: Mark both shutdown directions complete on ssl and return 1. */
s32 ssl2_shutdown(s32 *ssl) {
    ssl[11] = 3;
    return 1;
}
/* localdecomp:end func_L39_004C1F30 */
