#include "common.h"

/* localdecomp:start func_L39_004F55A0 */
typedef struct S_004F55A0 { void *buf_a; void *buf_b; void *buf_c; s32 n; } S_004F55A0;
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);

/* hmac_key_buffers_free: Wipes and frees the three key buffers made by hmac_key_buffers_init (third, first, then second). A null pointer is ignored. Returns 0. */
s32 func_L39_004F55A0(S_004F55A0 *bufs) {
    if (bufs == 0) {
        return 0;
    }
    if (bufs->buf_c != 0) {
        func_L39_004F74E8(bufs->buf_c, 0, bufs->n);
        func_L39_004F7620(bufs->buf_c);
    }
    if (bufs->buf_a != 0) {
        func_L39_004F74E8(bufs->buf_a, 0, bufs->n);
        func_L39_004F7620(bufs->buf_a);
    }
    if (bufs->buf_b == 0) {
        return 0;
    }
    func_L39_004F74E8(bufs->buf_b, 0, bufs->n);
    func_L39_004F7620(bufs->buf_b);
    return 0;
}
/* localdecomp:end func_L39_004F55A0 */

/* localdecomp:start func_L39_004F5630 */
typedef struct S_004F5630 { void *buf; s32 pad[2]; u32 n; } S_004F5630;
typedef struct S2_004F5630 { void *buf; u32 n; } S2_004F5630;
extern void func_L39_004F7510(void *dst, const void *src, u32 n);

/* buffer_copy_checked: Copies b into a when both have the same length, otherwise returns 6.
 * Parameters: a (destination buffer and its length at +0xC), b (source pointer and length). Returns 0 or 6. */
s32 func_L39_004F5630(S_004F5630 *a, S2_004F5630 *b) {
    if (a->n != b->n) {
        return 6;
    }
    func_L39_004F7510(a->buf, b->buf, a->n);
    return 0;
}
/* localdecomp:end func_L39_004F5630 */
