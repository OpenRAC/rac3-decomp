#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00186EC0(const f32 *, const f32 *, s32);
extern void func_00186F30(u32, const f32 *, u32, f32 *);
/* --- end of declarations from other files --- */

extern f32 D_00240968 __attribute__((section(".data")));

/* localdecomp:start func_00186EC0 */
s32 func_00186EC0(const f32 *in, const f32 *table, s32 count)
{
    f32 minimum = D_00240968;
    s32 i;
    s32 best = 0;
    f32 x;
    f32 distance;

    for (i = 0; i < count; i++) {
        x = *table++ - in[0];
        distance = x * x;
        x = *table++ - in[1];
        distance += x * x;
        if (distance < minimum) {
            minimum = distance;
            best = i;
        }
    }
    return best;
}
/* localdecomp:end func_00186EC0 */

/* localdecomp:start func_00186F30 */
void func_00186F30(u32 index, const f32 *table, u32 count, f32 *out)
{
    if (index >= count) {
        index = 0;
    }
    table += index * 2;
    out[0] = table[0];
    out[1] = table[1];
}
/* localdecomp:end func_00186F30 */

/* localdecomp:start func_00186F58 */
void func_00186F58(const f32 *src, const f32 *weights, f32 *dst, s32 length)
{
    const f32 *tail = src + (length - 1);
    f32 *end = dst + (length - 1);
    s32 n = length >> 1;

    while (n-- > 0) {
        *dst++ = *src++ * *weights;
        *end-- = *tail-- * *weights++;
    }
    if (length & 1) {
        *dst = *src * *weights;
    }
}
/* localdecomp:end func_00186F58 */
