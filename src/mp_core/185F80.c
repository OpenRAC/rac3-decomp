#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00186020(const f32 *, s32);
extern s32 func_001860D0(const f32 *, s32, s32);
/* --- end of declarations from other files --- */

/* These objects use the small-data area. Ps2EeAs needs their sizes before first use. */
__asm__(".extern D_00240868, 4");

extern void *(*D_00240780)(s32, s32);
extern void (*D_00240784)(void *);

/* localdecomp:start func_00185F80 */
s32 func_00185F80(PeriodState **out)
{
    *out = D_00240780(1, sizeof(**out));
    if (!*out) {
        return 1;
    }
    (*out)->period = 100.0f;
    (*out)->index = 0;
    return 0;
}
/* localdecomp:end func_00185F80 */

/* localdecomp:start func_00185FE0 */
s32 func_00185FE0(PeriodState **out)
{
    if (*out) {
        D_00240784(*out);
        *out = 0;
    }
    return 0;
}
/* localdecomp:end func_00185FE0 */

/* localdecomp:start func_00186020 */
s32 func_00186020(const f32 *energy, s32 count)
{
    f32 limit;
    f32 sum;
    s32 i;
    s32 last = count - 1;

    limit = 0.0f;
    for (i = last; i >= 0; i--) {
        limit += energy[i];
    }
    limit *= 0.05f;
    sum = 0.0f;
    for (i = last; i >= 0; i--) {
        sum += energy[i];
        if (sum >= limit) {
            break;
        }
    }
    i += 2;
    return i > 75 ? i : 76;
}
/* localdecomp:end func_00186020 */

extern f32 D_00240868;
extern f32 D_0024086C;
extern f32 D_00240870;

/* localdecomp:start func_001860D0 */
s32 func_001860D0(const f32 *values, s32 count, s32 index)
{
    s32 result = 0;
    s32 last = count - 1;

    if (index < last) {
        if (!index || D_00240868 * values[0] <= values[index]) {
            if (D_0024086C * values[index] <= values[last]) {
                result = last;
            } else {
                result = index;
            }
        }
    } else {
        f32 first = values[0];
        if (D_00240870 * first <= values[last]) {
            result = last;
        }
    }
    return result;
}
/* localdecomp:end func_001860D0 */
