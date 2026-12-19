#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0018D120(s32, f32 *, f32 *, f32, f32);
extern void func_0018D218(s32, s32, s32, f32 *, f32 *, s32);
extern void func_0018D318(s32, f32 *);
/* --- end of declarations from other files --- */

extern f32 func_00184C60(f32);

/* localdecomp:start func_0018D120 */
void func_0018D120(s32 count, f32 *phases, f32 *levels, f32 step, f32 period)
{
    s32 start = (s32)(period * 0.1875f);
    f32 phase = step;
    f32 offset = 0.318309873f;
    s32 i;

    for (i = 0; i < count; i++) {
        phases[i] += phase;
        phase += step;
        if (i >= start) {
            offset += 0.0159154944f;
        }
        if (!(i & 1)) {
            phases[i] += offset;
        }
        levels[i] = func_00184C60(levels[i]);
    }
}
/* localdecomp:end func_0018D120 */

/* localdecomp:start func_0018D218 */
void func_0018D218(s32 outputCount, s32 count, s32 factor, f32 *phases, f32 *levels, s32 split)
{
    s32 out = outputCount - 1;
    s32 i;

    count--;
    for (; count >= split; count--) {
        for (i = 0; i < factor; i++, out--) {
            levels[out] = levels[count];
            phases[out] = phases[count];
        }
    }
    for (; count >= 0; count--) {
        levels[out] = levels[count];
        phases[out] = phases[count];
        out--;
        for (i = 1; i < factor; i++, out--) {
            levels[out] = 0.0f;
            phases[out] = 0.0f;
        }
    }
}
/* localdecomp:end func_0018D218 */

/* localdecomp:start func_0018D318 */
void func_0018D318(s32 count, f32 *levels)
{
    f32 factor = 1.0f;
    f32 sum = 0.0f;
    s32 i;

    for (i = 0; i < count; i++) {
        sum += levels[i];
    }
    if (sum > 32767.0f) {
        factor = 32767.0f / sum;
    }
    while (count-- > 0) {
        *levels++ *= factor;
    }
}
/* localdecomp:end func_0018D318 */
