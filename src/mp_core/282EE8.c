#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00282EE8 */
extern s32 D_00241470;
extern void func_00280D98(s32);
extern void func_00282438(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_00282470(void *, f32, f32, s32, char *, s32, unsigned long);

s32 func_00282EE8(s32 x, s32 y, s32 w, s32 h, s32 c, char *text, s32 d) {
    s16 buf[12];
    s32 saved = D_00241470;
    func_00280D98(1);
    func_00282438(buf, y, y + h, x, x + w, x, y, 16, 0);
    func_00282470(buf, 1.0f, 1.0f, c, text, d, 0x80000000UL);
    func_00280D98(saved);
    return buf[7];
}
/* localdecomp:end func_00282EE8 */
