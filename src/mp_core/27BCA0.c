#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027BCA0 */
extern s32 func_0019D510(void);
s32 func_0027BCA0(s32 a) {
    return func_0019D510() % a;
}
/* localdecomp:end func_0027BCA0 */

/* localdecomp:start func_0027BCD0 */
extern s32 func_0019D510(void);
s32 func_0027BCD0(s32 lo, s32 hi) {
    return func_0019D510() % (hi - lo + 1) + lo;
}
/* localdecomp:end func_0027BCD0 */

/* localdecomp:start func_0027BD18 */
extern s32 func_0019D510(void);
f32 func_0027BD18(f32 a, f32 b) {
    return a + (f32)func_0019D510() * (b - a) * (1.0f / 32768.0f);
}
/* localdecomp:end func_0027BD18 */
