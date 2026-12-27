#include "common.h"
#include "names/levels/level_39.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_004F5050 */
typedef struct HmacKeyInput {
    /* 0x00 */ void *key;
    /* 0x04 */ s32 n;
} HmacKeyInput;
extern void *lib_malloc(void *n);
extern void mem_copy_checked(void *dst, const void *src, u32 n);

/*
 * Allocates three buffers of the key length and fills two of them with buf_a copy of the key (the
 * third stays empty). It looks like the ipad and opad working copies of an HMAC key plus buf_a
 * scratch buffer. Parameters: p receives the three buffers and the length, q is the key (pointer
 * and length). Returns 0, or 0x10 when an allocation fails.
 */
s32 hmac_key_buffers_init(HmacKeyBuffers *bufs, s32 unused, HmacKeyInput *in_key) {
    s32 n = in_key->n;
    bufs->count = n;
    if ((bufs->buf_a = lib_malloc((void *)n)) == 0) {
        return 0x10;
    }
    if ((bufs->buf_b = lib_malloc((void *)n)) == 0) {
        return 0x10;
    }
    if ((bufs->buf_c = lib_malloc((void *)n)) == 0) {
        return 0x10;
    }
    mem_copy_checked(bufs->buf_a, in_key->key, n);
    mem_copy_checked(bufs->buf_b, in_key->key, n);
    return 0;
}
/* localdecomp:end func_L39_004F5050 */
