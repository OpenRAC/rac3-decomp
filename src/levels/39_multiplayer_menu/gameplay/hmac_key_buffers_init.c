#include "common.h"

/* localdecomp:start func_L39_004F5050 */
typedef struct S_004F5050 { void *buf_a; void *buf_b; void *buf_c; s32 n; } S_004F5050;
typedef struct S2_004F5050 { void *key; s32 n; } S2_004F5050;
extern void *func_L39_004F7590(void *n);
extern void func_L39_004F7510(void *dst, const void *src, u32 n);

/* hmac_key_buffers_init: Allocates three buffers of the key length and fills two of them with buf_a copy of the key (the third stays empty). It looks like the ipad and opad working copies of an HMAC key plus buf_a scratch buffer.
 * Parameters: p receives the three buffers and the length, q is the key (pointer and length). Returns 0, or 0x10 when an allocation fails. */
s32 func_L39_004F5050(S_004F5050 *bufs, s32 unused, S2_004F5050 *in_key) {
    s32 n = in_key->n;
    bufs->n = n;
    if ((bufs->buf_a = func_L39_004F7590((void *)n)) == 0) {
        return 0x10;
    }
    if ((bufs->buf_b = func_L39_004F7590((void *)n)) == 0) {
        return 0x10;
    }
    if ((bufs->buf_c = func_L39_004F7590((void *)n)) == 0) {
        return 0x10;
    }
    func_L39_004F7510(bufs->buf_a, in_key->key, n);
    func_L39_004F7510(bufs->buf_b, in_key->key, n);
    return 0;
}
/* localdecomp:end func_L39_004F5050 */
