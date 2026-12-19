#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0029B250 */
f32 func_0029B250(s32 a, s32 b, s32 c) {
    f32 v[4];
    func_0029B1C8(a, v, b, c);
    return v[2];
}
/* localdecomp:end func_0029B250 */
