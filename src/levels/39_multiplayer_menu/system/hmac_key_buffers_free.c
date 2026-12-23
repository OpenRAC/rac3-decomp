#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F55A0 */
typedef struct HmacKeyBuffers { void *buf_a; void *buf_b; void *buf_c; s32 n; } HmacKeyBuffers;
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

/* hmac_key_buffers_free: Wipes and frees the three key buffers made by hmac_key_buffers_init (third, first, then second). A null pointer is ignored. Returns 0. */
s32 hmac_key_buffers_free(HmacKeyBuffers *bufs) {
    if (bufs == 0) {
        return 0;
    }
    if (bufs->buf_c != 0) {
        mem_set_checked(bufs->buf_c, 0, bufs->n);
        lib_free(bufs->buf_c);
    }
    if (bufs->buf_a != 0) {
        mem_set_checked(bufs->buf_a, 0, bufs->n);
        lib_free(bufs->buf_a);
    }
    if (bufs->buf_b == 0) {
        return 0;
    }
    mem_set_checked(bufs->buf_b, 0, bufs->n);
    lib_free(bufs->buf_b);
    return 0;
}
/* localdecomp:end func_L39_004F55A0 */

/* localdecomp:start func_L39_004F5630 */
typedef struct HmacKeyDest { void *buf; s32 pad[2]; u32 n; } HmacKeyDest;
typedef struct HmacKeySource { void *buf; u32 n; } HmacKeySource;
extern void mem_copy_checked(void *dst, const void *src, u32 n);

/* buffer_copy_checked: Copies b into a when both have the same length, otherwise returns 6.
 * Parameters: a (destination buffer and its length at +0xC), b (source pointer and length). Returns 0 or 6. */
s32 buffer_copy_checked(HmacKeyDest *a, HmacKeySource *b) {
    if (a->n != b->n) {
        return 6;
    }
    mem_copy_checked(a->buf, b->buf, a->n);
    return 0;
}
/* localdecomp:end func_L39_004F5630 */
