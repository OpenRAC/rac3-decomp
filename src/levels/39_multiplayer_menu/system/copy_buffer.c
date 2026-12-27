#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F5050.c, which this file was cut from */
extern void mem_copy_checked(void *dst, const void *src, u32 n);

/* localdecomp:start func_L39_004F5540 */
typedef struct CopyBufferRequest {
    /* 0x00 */ void *src;
    /* 0x04 */ void *dst;
    /* 0x08 */ s32 pad;
    /* 0x0C */ u32 count;
} CopyBufferRequest;

/* Copies p->n bytes from p->src to p->dst (`mem_copy_checked`) and returns 0. */
s32 copy_buffer(CopyBufferRequest *copy) {
    mem_copy_checked(copy->dst, copy->src, copy->count);
    return 0;
}
/* localdecomp:end func_L39_004F5540 */

/* localdecomp:start func_L39_004F5570 */
typedef struct S_004F5570 {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ s32 count;
} S_004F5570;
/* Stores the word of a in *out and returns 0xB when it is zero, otherwise 0. */
s32 get_value_or_error_0xB(S_004F5570 *rec, s32 *out) {
    s32 count = rec->count;
    *out = count;
    return count == 0 ? 0xB : 0;
}
/* localdecomp:end func_L39_004F5570 */
