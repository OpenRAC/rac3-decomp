#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00283090 */
extern s32 D_00241470;
extern void func_00280D98(s32);
extern void func_00281240(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
void func_00283090(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 save;
    save = D_00241470;
    func_00280D98(1);
    func_00281240(c, d, e, 2, 0, 0x80000000, (f32)a, (f32)b, 1.0f, 1.0f, 0.0f, 0.0f);
    func_00280D98(save);
}
/* localdecomp:end func_00283090 */
