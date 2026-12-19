#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_00187038(f32 *, s32, f32, f32);

/* localdecomp:start func_00186FE0 */
void func_00186FE0(f32 *samples, s32 length)
{
    f32 scale = 2.0f / length;

    func_00187038(samples, length, scale * 0.54f, scale * 0.46f);
}
/* localdecomp:end func_00186FE0 */

extern f32 func_00136AA8(f32);

/* localdecomp:start func_00187038 */
void func_00187038(f32 *samples, s32 length, f32 offset, f32 scale)
{
    f32 *end = samples + (length - 1);
    s32 half = length >> 1;
    f32 a = scale;
    f32 c;
    f32 step = func_00136AA8(6.2831855f / (length - 1));
    f32 b = step * scale;
    f32 weight;
    s32 i;

    step += step;
    weight = offset - a;
    *samples++ *= weight;
    *end-- *= weight;
    weight = offset - b;
    *samples++ *= weight;
    *end-- *= weight;
    /* Advance the cosine recurrence three pairs at a time. */
    for (i = 2; i + 2 < half; i += 3) {
        c = step * b - a;
        weight = offset - c;
        *samples++ *= weight;
        *end-- *= weight;
        a = step * c;
        a -= b;
        weight = offset - a;
        *samples++ *= weight;
        *end-- *= weight;
        b = step * a;
        b -= c;
        weight = offset - b;
        *samples++ *= weight;
        *end-- *= weight;
    }
    if (i < half) {
        c = step * b - a;
        weight = offset - c;
        *samples++ *= weight;
        *end-- *= weight;
        if (++i < half) {
            a = step * c;
            a -= b;
            weight = offset - a;
            *samples++ *= weight;
            *end-- *= weight;
        }
    }
    if (length & 1) {
        *samples *= offset + scale;
    }
}
/* localdecomp:end func_00187038 */

extern void *(*D_00240780)(s32, s32);

/* localdecomp:start func_00187218 */
s32 func_00187218(s32 capacity, SampleRing **out)
{
    SampleRing *ring = D_00240780(1, sizeof(*ring));
    s32 result;

    if (!ring) {
        result = 1;
    } else {
        *out = ring;
        ring->capacity = capacity;
        ring->cursor = 0;
        ring->data = D_00240780(capacity, sizeof(f32));
        result = 0;
    }
    return result;
}
/* localdecomp:end func_00187218 */
