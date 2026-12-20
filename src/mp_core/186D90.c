#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00186D90(const f32 *in, const f32 *table, s32 index, f32 *out);
extern s32 func_00186E58(const s32 *list, s32 length, s32 value);
extern void func_00186DE0(const f32 *in, const f32 *table, s32 index, f32 *out);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00186D90 */
void func_00186D90(const f32 *in, const f32 *table, s32 index, f32 *out)
{
    const f32 *pair = table + index * 2;

    out[0] = pair[0] * in[0] + pair[1] * in[1];
    out[1] = -pair[1] * in[0] + pair[0] * in[1];
}
/* localdecomp:end func_00186D90 */

/* localdecomp:start func_00186DE0 */
void func_00186DE0(const f32 *in, const f32 *table, s32 index, f32 *out)
{
    const f32 *pair = table + index * 2;
    f32 scale = pair[0] * pair[0] + pair[1] * pair[1];

    scale = 1.0f / scale;

    out[0] = scale * (in[0] * pair[0] - in[1] * pair[1]);
    out[1] = scale * (in[1] * pair[0] + in[0] * pair[1]);
}
/* localdecomp:end func_00186DE0 */

/* localdecomp:start func_00186E58 */
s32 func_00186E58(const s32 *list, s32 length, s32 value)
{
    s32 i;
    s32 found = 0;

    for (i = 0; i < length; i++) {
        if (list[i] == value) {
            found = 1;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_00186E58 */
