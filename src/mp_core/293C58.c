#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00293C58 */
extern s32 D_00244D40[];
extern f32 func_00280348(void *, void *);
extern s32 func_00293B30(f32 *, void *, f32, f32, f32);
typedef struct { s32 pad; f32 *q; } S_39EB38;
void func_00293C58(S_39EB38 *p, void *a, void *b, void *c) {
    f32 f;
    if (b == 0) b = D_00244D40;
    f = func_00280348(a, b);
    func_00293B30(p->q, c, f, p->q[0], p->q[1]);
}
/* localdecomp:end func_00293C58 */
