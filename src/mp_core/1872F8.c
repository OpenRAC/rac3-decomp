#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001873E0(void *, s32, s32, f32 *);
/* --- end of declarations from other files --- */

extern s32 func_001874A0(s32, s32, s32);
extern void *func_00184FF8(void *, const void *, s32);

/* localdecomp:start func_001872F8 */
void func_001872F8(SampleRing *ring, s32 delta, s32 count, const f32 *src)
{
    s32 capacity = ring->capacity;
    s32 cursor = ring->cursor;
    f32 *data = ring->data;
    s32 start = func_001874A0(delta, cursor, capacity);
    s32 remain = capacity - start;

    if (remain >= count) {
        func_00184FF8(data + start, src, count * sizeof(f32));
    } else {
        func_00184FF8(data + start, src, remain * sizeof(f32));
        func_00184FF8(data, src + remain, (count - remain) * sizeof(f32));
    }
    ring->cursor = func_001874A0(count, cursor, capacity);
}
/* localdecomp:end func_001872F8 */

/* localdecomp:start func_001873E0 */
void func_001873E0(void *source, s32 center, s32 count, f32 *dst)
{
    SampleRing *ring = source;
    s32 capacity = ring->capacity;
    s32 cursor = ring->cursor;
    f32 *data = ring->data;
    s32 start = func_001874A0(-(center + ((count + 1) >> 1)), cursor, capacity);
    s32 remain = capacity - start;

    if (remain >= count) {
        func_00184FF8(dst, data + start, count * sizeof(f32));
    } else {
        func_00184FF8(dst, data + start, remain * sizeof(f32));
        func_00184FF8(dst + remain, data, (count - remain) * sizeof(f32));
    }
}
/* localdecomp:end func_001873E0 */
