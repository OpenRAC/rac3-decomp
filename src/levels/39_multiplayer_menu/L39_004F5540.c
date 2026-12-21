#include "common.h"

/* declared by functions of L39_004F5050.c, which this file was cut from */
extern void func_L39_004F7510(void *dst, const void *src, u32 n);

/* localdecomp:start func_L39_004F5540 */
typedef struct S_004F5540 { void *src; void *dst; s32 pad; u32 n; } S_004F5540;
extern void func_L39_004F7510(void *dst, const void *src, u32 n);

/* copy_buffer: Copies p->n bytes from p->src to p->dst (func_L39_004F7510) and returns 0. */
s32 func_L39_004F5540(S_004F5540 *copy) {
    func_L39_004F7510(copy->dst, copy->src, copy->n);
    return 0;
}
/* localdecomp:end func_L39_004F5540 */

/* localdecomp:start func_L39_004F5570 */
typedef struct S_004F5570 { u8 pad[0xC]; s32 count; } S_004F5570;
/* get_value_or_error_0xB: Stores the word at +0xC of a in *out and returns 0xB when it is zero, otherwise 0. */
s32 func_L39_004F5570(S_004F5570 *rec, s32 *out) {
    s32 count = rec->count;
    *out = count;
    return count == 0 ? 0xB : 0;
}
/* localdecomp:end func_L39_004F5570 */
