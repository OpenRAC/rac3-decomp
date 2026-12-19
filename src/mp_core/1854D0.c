#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern f32 D_001BE560[];

/* localdecomp:start func_001854D0 */
s32 func_001854D0(f32 value)
{
    s32 i;
    s32 best = 0;
    f32 delta;
    f32 error = value - D_001BE560[0];

    error *= error;

    for (i = 1; i < 64; i++) {
        delta = value - D_001BE560[i];
        if (delta * delta < error) {
            error = delta * delta;
            best = i;
        }
    }
    return best;
}
/* localdecomp:end func_001854D0 */

extern f32 D_00240810[8];
/* The loop uses a separate, absolute relocation at the second entry. */
extern f32 D_00240814[] __attribute__((section(".sdata")));

/* localdecomp:start func_00185530 */
s32 func_00185530(f32 previous, f32 first, f32 second)
{
    s32 i;
    s32 select = 0;
    s32 best = 0;
    f32 delta;
    f32 error = second - D_00240810[0];

    error *= error;

    for (i = 1; i < 8; i++) {
        delta = second - D_00240814[i - 1];
        if (delta * delta < error) {
            error = delta * delta;
            best = i;
        }
    }
    if ((D_00240810[best] - first) * (D_00240810[best] - first) <
        (previous - first) * (previous - first)) {
        select = 1;
    }
    return best + select * 8;
}
/* localdecomp:end func_00185530 */

extern f32 func_00186EA8(f32 *, s32, s32);

/* localdecomp:start func_001855C0 */
void func_001855C0(s32 code, f32 previous, f32 *first, f32 *second)
{
    s32 select = code & 8;
    f32 value = func_00186EA8(D_00240810, 8, code - select);

    *second = value;
    if (!select) {
        *first = previous;
    } else {
        *first = value;
    }
}
/* localdecomp:end func_001855C0 */


extern s32 func_00185530(f32, f32, f32);
extern void func_001855C0(s32, f32, f32 *, f32 *);
extern s32 func_00189098(f32);
extern f32 func_00189148(s32);
extern s32 func_001854D0(f32);
extern void func_00186738(f32 *, s32 *, s32, f32);

/* localdecomp:start func_00185628 */
void func_00185628(s32 *codes, QuantizerState *state, f32 *data)
{
    f32 *current = data + 2;

    codes[1] = func_00185530(state->previous, data[1], current[1]);
    func_001855C0(codes[1], state->previous, &data[1], &current[1]);
    codes[2] = func_00189098(current[0]);
    current[0] = func_00189148(codes[2]);
    codes[0] = func_001854D0(data[4]);
    func_00186738(&current[3], &codes[3], 12, current[1]);
    state->previous = current[1];
    state->gain = current[0];
}
/* localdecomp:end func_00185628 */
