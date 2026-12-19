#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_001842A0(f32 *, f32 *, s32);

/* localdecomp:start func_00184780 */
void func_00184780(f32 *src, s32 count, s32 power, f32 *real, f32 *imag) {
    s32 i;
    f32 *rp;
    f32 *ip;
    s32 quarter = count >> 2;
    s32 half = count >> 1;
    s32 size = (s32)(1U << power);

    rp = real + (256 - quarter);
    ip = imag + (256 - quarter);
    for (i = 0; i < quarter; i++) {
        *rp++ = *src++;
        *ip++ = *src++;
    }
    rp = real;
    ip = imag;
    for (i = 0; i < ((count - quarter * 2) >> 1); i++) {
        *rp++ = *src++;
        *ip++ = *src++;
    }
    if (count != half * 2) {
        *rp++ = *src;
        *ip++ = 0.0f;
        i++;
    }
    for (; i < 256 - quarter; i++) {
        *rp++ = 0.0f;
        *ip++ = 0.0f;
    }
    func_001842A0(real, imag, size / 2);
}
/* localdecomp:end func_00184780 */
